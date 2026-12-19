# lego-marvel-super-heroes-tweaks

> **Made with AI.** All the technical work in this repository was done by Claude, Anthropic's AI assistant: the
> reverse engineering, the code and the documentation. We worked on the live game together: I tested every step and
> decided how it had to turn out, and the result is what I was after. I did not review the code in detail; I am a
> programmer, but not a specialist in low-level/x86 or game modding. That is why I left everything needed to check,
> rebuild or improve the work here, in case someone with that experience wants to review it or take it further. See
> [docs/RESEARCH.md](docs/RESEARCH.md).

**English** · [Español](README.es.md)

**lego-marvel-super-heroes-tweaks** is a mod for **LEGO Marvel Super Heroes** (PC, Steam version, `LEGOMARVEL.exe`).
For now it removes the **hitches when moving from one area of the open city** (New York) **to another**.

This is where the mod starts: more improvements will follow.

## What it fixes

### Stuttering

> [!NOTE]
> **The hitches have nothing to do with the frame rate itself**, but with how the game works inside: its frame limiter
> lowers its target while something loads. That is what the mod fixes. The drop is to 60 fps, and sometimes to 30:
> above that it happens at any rate, be it 75, 200 or 400, and the higher the rate, the more you notice it.
>
> Tested between 60 and 120 fps. At higher rates it should work just the same, as long as the game supports them: we
> know of no documented limit, and if some very high rate causes problems, that will depend on the game and not on
> this fix.

#### Hitches when changing areas in the city

Every time you cross from one area of the city to another, the game loads the new area in the background. The problem
is in the game's own frame limiter: **while something is loading, it caps the game at 60 fps, and sometimes at 30**.
So if you play above that, at every crossing the game drops to 60 or 30 for a few seconds and then climbs back up.
That feels like a hitch, and the higher your frame rate, the more you notice it.

lego-marvel-super-heroes-tweaks makes the limiter keep its target while loading. Loading works just the same; the game
simply no longer slows down meanwhile.

Tested in the city at 120 fps: crossing between areas is completely smooth.

## Coming later

- Check and fix whatever breaks on wide screens.
- A **camera field-of-view (FOV)** setting. On very wide screens the game can feel zoomed in; the FOV setting
  pulls the camera back a little so you see more around you.

## Store versions

It has only been tested with the **Steam** version. Versions from other stores have not been tested.

Even so, the mod **does not use fixed positions in the executable**: at start-up it looks for the code it has to fix
by its shape (its byte "fingerprint") and patches it wherever it is. If the fingerprint is not found, it changes
nothing and the log says so. So it should work with any other version (another store, another update) as long as the
code it fixes is the same.

If it does not, the code is open: the addresses and how each one was found are in
[docs/RESEARCH.md](docs/RESEARCH.md), so it can be adapted, by hand or with the help of an AI.

## Installation

There are no releases to download yet, so for now you have to build it from source (see
[Building from source](#building-from-source)). Ready-to-use releases are planned.

Requirements:
- The **Steam** version of LEGO Marvel Super Heroes.
- An ASI loader: [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), Win32 build, renamed to
  **`dinput8.dll`** (the game loads DirectInput 8).

Steps:
1. Copy `dinput8.dll`, `LegoMarvelSuperHeroesTweaks.asi` and `LegoMarvelSuperHeroesTweaks.ini` into the game
   folder, next to `LEGOMARVEL.exe`.
2. **Linux / Steam Deck (Proton):** Wine only uses a native `dinput8.dll` if you tell it to. Add this to the game's
   launch options in Steam:
   ```
   WINEDLLOVERRIDES="dinput8=n,b" %command%
   ```
3. Start the game. `LegoMarvelSuperHeroesTweaks.log` appears next to the `.asi`, for example:
   ```
   LegoMarvelSuperHeroesTweaks 0.1
   Stutter fix, frame limiter: on (found at 0x005AB032)
   ```

To uninstall, delete `LegoMarvelSuperHeroesTweaks.asi`.

## Settings (`LegoMarvelSuperHeroesTweaks.ini`)

```ini
[LegoMarvelSuperHeroesTweaks]
FixStutter = on
```

| Key | Meaning |
|---|---|
| `FixStutter` | `on` (default): no hitches when changing areas in the city, because the game no longer drops to 60 or 30 fps while it loads. `off`: as the original game. |

## Building from source

On Arch / CachyOS:

```sh
sudo pacman -S mingw-w64-gcc
make          # builds LegoMarvelSuperHeroesTweaks.asi
```

Any i686 MinGW-w64 toolchain (`i686-w64-mingw32-gcc`) works on other systems.

## How it works (short version)

- `.asi` files are ordinary Windows DLLs with another extension. The game loads the ASI loader (`dinput8.dll`) as if
  it were DirectInput, and the loader loads every `.asi` in the folder.
- The Steam executable is protected by SteamStub, which decrypts the code at start-up. The mod looks for the
  fingerprint for up to 60 seconds, until the code is decrypted.
- In the limiter, the jump that skips the loading rule is made unconditional (one byte, `75` → `EB`). In the Steam
  exe it is at `0x5AB03F`.

The full story is in [docs/RESEARCH.md](docs/RESEARCH.md).

## Bugs and contributing

If you find a bug, something that does not work well or a new problem in the game, for example at high frame rates, open
an [issue](https://github.com/MathiusSolis/lego-marvel-super-heroes-tweaks/issues) in this repository. It helps a lot to say:
- in which level it happens, and when;
- your frame rate, and whether you play on Windows or Linux;
- whether it also happens without the mod;
- the mod's log file (`LegoMarvelSuperHeroesTweaks.log`).

If you want to fix it yourself, pull requests are welcome. The idea is to gather the improvements here, so that they
are useful to everyone.

## Related

The same kind of fixes for other LEGO games:
- LEGO Star Wars (2005): [lsw-tweaks](https://github.com/MathiusSolis/lsw-tweaks).
- LEGO Star Wars II: [trilogy-tweaks](https://github.com/MathiusSolis/trilogy-tweaks).
- LEGO Star Wars: The Complete Saga: [complete-tweaks](https://github.com/MathiusSolis/complete-tweaks).
- LEGO Pirates of the Caribbean: [pirates-tweaks](https://github.com/MathiusSolis/pirates-tweaks).
- LEGO Indiana Jones: The Original Adventures: [indy-tweaks](https://github.com/MathiusSolis/indy-tweaks).
- LEGO Indiana Jones 2: The Adventure Continues: [indy-adventures-tweaks](https://github.com/MathiusSolis/indy-adventures-tweaks).
- LEGO Batman 2: DC Super Heroes: [lego-batman2-tweaks](https://github.com/MathiusSolis/lego-batman2-tweaks).
- The LEGO Movie Videogame: [lego-movie-tweaks](https://github.com/MathiusSolis/lego-movie-tweaks).
- LEGO Jurassic World: [lego-jurassic-world-tweaks](https://github.com/MathiusSolis/lego-jurassic-world-tweaks).
- LEGO Marvel's Avengers: [lego-marvel-avengers-tweaks](https://github.com/MathiusSolis/lego-marvel-avengers-tweaks).
- LEGO Harry Potter: Years 5-7: [lego-harry-potter-years-5-7-tweaks](https://github.com/MathiusSolis/lego-harry-potter-years-5-7-tweaks).
- LEGO Harry Potter Collection: [lego-harry-potter-collection-tweaks](https://github.com/MathiusSolis/lego-harry-potter-collection-tweaks).

## Credits

- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) by ThirteenAG.
- Tools: Linux `perf`, GNU binutils / MinGW-w64.

## License

GPL-3.0-only, see [LICENSE](LICENSE). LEGO, Marvel and the game belong to their respective owners. This
repository contains no game files.
