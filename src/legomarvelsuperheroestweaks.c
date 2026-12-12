/*
 * LegoMarvelSuperHeroesTweaks: fixes for LEGO Marvel Super Heroes (Steam, LEGOMARVEL.exe).
 *
 * Stutter fix. The game's frame limiter aims at the chosen frame rate (uncapped by default), but while the streamer is
 * busy loading it switches the target to 60 fps, or 30 fps when a flag is set. In the open city (New York) the game
 * loads the next area every time you cross into it, so above 60 fps it falls to 60 or 30 at every crossing, which
 * feels like a hitch. The jump that skips that branch is made unconditional (jne -> jmp, EB), so loading no longer
 * changes the target.
 *
 * The code is found by its shape (byte pattern plus checks on the 60.0 and 30.0 constants it reads), not a fixed
 * address, so other builds (GOG...) work if the code is the same. Exactly one match is required.
 */
#include <windows.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define VERSION "0.1"

static FILE *g_log;
static char g_ini[MAX_PATH + 48];
static int g_fix_stutter = 1;

static void Log(const char *fmt, ...)
{
    va_list ap;

    if (!g_log)
        return;
    va_start(ap, fmt);
    vfprintf(g_log, fmt, ap);
    va_end(ap);
    fputc('\n', g_log);
    fflush(g_log);
}

static int Write(uintptr_t addr, const void *bytes, size_t len)
{
    DWORD old;

    if (!VirtualProtect((void *)addr, len, PAGE_EXECUTE_READWRITE, &old))
        return 0;
    memcpy((void *)addr, bytes, len);
    VirtualProtect((void *)addr, len, old, &old);
    FlushInstructionCache(GetCurrentProcess(), (void *)addr, len);
    return 1;
}

/* Byte patterns: -1 = any byte. */
typedef struct {
    const char *name;
    const short *sig;
    size_t len;
    size_t patch;          /* offset of the conditional jump that becomes jmp (EB) */
    int (*check)(const unsigned char *p);
} Patch;

/* Frame limiter (0x5AB032 in the Steam exe). */
static const short k_limiter[] = {
    0x8b, 0x0d, -1, -1, -1, -1,          /* mov ecx, [streamer]                       */
    0xe8, -1, -1, -1, -1,                /* call idle()  (= [ecx+0x74] == 0)          */
    0x84, 0xc0,                          /* test al, al                               */
    0x75, 0x22,                          /* jne <keep the normal target>  -> EB       */
    0xd9, 0x05, -1, -1, -1, -1,          /* fld [60.0]                                */
    0xd9, 0x5c, 0x24, 0x08,              /* fstp [esp+8]                              */
    0x38, 0x1d, -1, -1, -1, -1,          /* cmp [slow], bl                            */
    0x74, 0x0a,                          /* je                                        */
    0xd9, 0x05, -1, -1, -1, -1,          /* fld [30.0]                                */
};

static int Readable(const void *p, size_t n)
{
    MEMORY_BASIC_INFORMATION mi;
    if (!VirtualQuery(p, &mi, sizeof mi) || mi.State != MEM_COMMIT || (mi.Protect & (PAGE_NOACCESS | PAGE_GUARD)))
        return 0;
    return (const char *)p + n <= (const char *)mi.BaseAddress + mi.RegionSize;
}

static int FloatAt(const unsigned char *ref, float lo, float hi)
{
    const float *f = *(const float *const *)ref;
    return Readable(f, sizeof *f) && *f >= lo && *f <= hi;
}

static int CheckLimiter(const unsigned char *p)
{
    return FloatAt(p + 17, 59.9f, 60.1f) && FloatAt(p + 35, 29.9f, 30.1f);
}

static const Patch k_patches[] = {
    { "frame limiter", k_limiter, sizeof k_limiter / sizeof k_limiter[0], 13, CheckLimiter },
};
#define NPATCH (sizeof k_patches / sizeof k_patches[0])

/* Exactly one match of each pattern is required. */
static uintptr_t Find(const Patch *pt)
{
    const unsigned char *base = (const unsigned char *)GetModuleHandleA(NULL);
    const IMAGE_NT_HEADERS *nt = (const IMAGE_NT_HEADERS *)(base + ((const IMAGE_DOS_HEADER *)base)->e_lfanew);
    const IMAGE_SECTION_HEADER *sec = IMAGE_FIRST_SECTION(nt);
    uintptr_t found = 0;
    int count = 0;

    for (int s = 0; s < nt->FileHeader.NumberOfSections; s++, sec++) {
        const unsigned char *p, *end;
        if (!(sec->Characteristics & IMAGE_SCN_MEM_EXECUTE) || memcmp(sec->Name, ".text", 5))
            continue;
        p = base + sec->VirtualAddress;
        end = p + sec->Misc.VirtualSize - 0x90;
        for (; p < end; p++) {
            size_t i;
            if (p[0] != (unsigned char)pt->sig[0] || p[1] != (unsigned char)pt->sig[1])
                continue;
            for (i = 0; i < pt->len && (pt->sig[i] < 0 || p[i] == (unsigned char)pt->sig[i]); i++)
                ;
            if (i < pt->len || !pt->check(p))
                continue;
            found = (uintptr_t)p;
            count++;
        }
    }
    return count == 1 ? found : 0;
}

static DWORD WINAPI StutterFixThread(void *arg)
{
    static const unsigned char jmp = 0xeb;
    uintptr_t at[NPATCH] = { 0 };
    size_t left = NPATCH;
    (void)arg;
    /* the Steam exe's code is decrypted (SteamStub) after the DLLs are loaded: look again for up to 60 s */
    for (int i = 0; i < 600 && left; i++) {
        for (size_t k = 0; k < NPATCH; k++)
            if (!at[k] && (at[k] = Find(&k_patches[k])) != 0)
                left--;
        if (left)
            Sleep(100);
    }
    for (size_t k = 0; k < NPATCH; k++) {
        if (!at[k])
            Log("Stutter fix, %s: NOT installed (code not found: different game version?)", k_patches[k].name);
        else if (Write(at[k] + k_patches[k].patch, &jmp, 1))
            Log("Stutter fix, %s: on (found at 0x%08lX)", k_patches[k].name, (unsigned long)at[k]);
        else
            Log("Stutter fix, %s: NOT installed (VirtualProtect failed)", k_patches[k].name);
    }
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE inst, DWORD reason, LPVOID reserved)
{
    char path[MAX_PATH], *slash, buf[32];
    (void)reserved;

    if (reason != DLL_PROCESS_ATTACH)
        return TRUE;
    DisableThreadLibraryCalls(inst);
    GetModuleFileNameA(inst, path, MAX_PATH);
    slash = strrchr(path, '\\');
    if (slash)
        *slash = '\0';
    snprintf(g_ini, sizeof g_ini, "%s\\LegoMarvelSuperHeroesTweaks.ini", path);
    {
        char logp[MAX_PATH + 48];
        snprintf(logp, sizeof logp, "%s\\LegoMarvelSuperHeroesTweaks.log", path);
        g_log = fopen(logp, "w");
    }
    Log("LegoMarvelSuperHeroesTweaks %s", VERSION);
    GetPrivateProfileStringA("LegoMarvelSuperHeroesTweaks", "FixStutter", "on", buf, sizeof buf, g_ini);
    g_fix_stutter = !(buf[0] == '0' || !_strnicmp(buf, "off", 3) || !_strnicmp(buf, "no", 2) ||
                      !_strnicmp(buf, "false", 5));
    if (g_fix_stutter)
        CloseHandle(CreateThread(NULL, 0, StutterFixThread, NULL, 0, NULL));
    else
        Log("Stutter fix: off (FixStutter = off)");
    return TRUE;
}
