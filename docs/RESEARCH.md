# Reverse-engineering notes

All addresses are for the **Steam** `LEGOMARVEL.exe` (32-bit, PE time stamp `0x539979BC`, image base `0x400000`, no
ASLR). There are no symbols. The code is in `src/legomarvelsuperheroestweaks.c`.

Work was done on Linux (CachyOS, Proton, DXVK) with the game running at 120 fps, and the change was checked in game by
a human player.

## Getting the code

The exe is SteamStub-encrypted. `tools/dump_text.py PID EXE OUT` copies the decrypted `.text`/`.rdata`/`.data` of the
running game into a copy of the exe, which can then be disassembled (`objdump -d -M intel`).

## The hitch and the fix

Symptom: hitches in the open city (New York) whenever the player crosses from one area to another. The same symptom in
The LEGO Movie Videogame, LEGO Jurassic World and LEGO Marvel's Avengers came from the engine's frame limiter, which
caps the game while the streamer is loading (see the `docs/RESEARCH.md` of
[lego-movie-tweaks](https://github.com/MathiusSolis/lego-movie-tweaks) for how it was measured). The dumped code was
searched for the same limiter, and it is there unchanged from The LEGO Movie Videogame:

```
5AB032  mov  ecx, [streamer]
5AB038  call idle                 ; returns ([ecx+0x74] == 0)
5AB03D  test al, al
5AB03F  jne  <keep the target>    ; idle: keep the target                <- EB
5AB041  fld  [60.0]
5AB047  fstp [esp+8]
5AB04B  cmp  [slow], bl
5AB051  je   ...
5AB053  fld  [30.0]
```

So while something loads, the target becomes 60 fps (30 when the flag is set). Making the jump unconditional (`75` →
`EB`) keeps the normal target while loading. Live test (one byte through `/proc/PID/mem`): crossing areas of the city
became completely smooth.

Pattern used by the mod, from `0x5AB032`:

```
8B 0D ?? ?? ?? ??   mov  ecx, [streamer]
E8 ?? ?? ?? ??      call idle
84 C0               test al, al
75 22               jne  <keep target>             <- EB
D9 05 <60.0f>       fld  [60.0]
D9 5C 24 08         fstp [esp+8]
38 1D ?? ?? ?? ??   cmp  [slow], bl
74 0A               je
D9 05 <30.0f>       fld  [30.0]
```

with both constants checked (60.0 and 30.0). Exactly one match is required. The mod scans every 100 ms for up to 60 s,
because the code is only there once SteamStub has decrypted it.

`tools/frame_diag.c` is the frame-time diagnostic used for the other 32-bit games (it needs an ASI loader); it was not
needed here.
