# lego-marvel-super-heroes-tweaks

> **Hecho con IA.** Todo lo técnico de este repositorio lo hizo Claude, el asistente de IA de Anthropic: la
> ingeniería inversa, el código y la documentación. Trabajamos juntos sobre el juego en vivo: yo probé cada paso y
> decidí cómo tenía que quedar, y el resultado es el que buscaba. No revisé el código en detalle; soy programador,
> pero no especialista en bajo nivel/x86 ni en modding de juegos. Por eso dejé aquí todo lo necesario para comprobar,
> recompilar o mejorar el trabajo, por si alguien con esa experiencia quiere revisarlo o llevarlo más lejos. Ver
> [docs/RESEARCH.md](docs/RESEARCH.md) (en inglés).

[English](README.md) · **Español**

**lego-marvel-super-heroes-tweaks** es un mod para **LEGO Marvel Super Heroes** (PC, versión de Steam,
`LEGOMARVEL.exe`). Por ahora quita los **tirones al pasar de una zona a otra en la ciudad abierta** (Nueva York).

Es el comienzo del mod: más adelante se sumarán otras mejoras.

## Qué corrige

### Tirones (stuttering)

> [!NOTE]
> **Los tirones no tienen que ver con la tasa de FPS en sí**, sino con cómo trabaja el juego por dentro: su limitador
> de FPS baja el objetivo mientras se carga algo. Eso es lo que corrige el mod. La caída es a 60 FPS, y a veces a 30:
> por encima de eso ocurre a cualquier tasa, sea 75, 200 o 400, y mientras más alta, más se nota.
>
> Probado entre 60 y 120 FPS. A tasas mayores debería funcionar igual, siempre que el juego las soporte: no conocemos
> un límite documentado, y si alguna tasa muy alta da problemas, dependerá del juego y no de esta corrección.

#### Tirones al cambiar de zona en la ciudad

Cada vez que cruzas de una zona de la ciudad a otra, el juego carga la zona nueva en segundo plano. El problema está
en el limitador de FPS del propio juego: **mientras se está cargando algo, limita el juego a 60 FPS, y a veces a 30**.
Así que, si juegas por encima de eso, en cada cruce el juego cae a 60 o a 30 durante unos segundos y luego vuelve a
subir. Eso se siente como un tirón, y mientras más alta sea tu tasa de FPS, más se nota.

lego-marvel-super-heroes-tweaks hace que el limitador ya no cambie su objetivo durante las cargas. La carga sigue
igual; solo que el juego ya no se frena mientras tanto.

Probado en la ciudad a 120 FPS: los cruces entre zonas son completamente fluidos.

## Próximamente

- Revisar y corregir lo que falle en pantallas panorámicas.
- Un ajuste del **campo de visión (FOV)** de la cámara. En pantallas muy panorámicas el juego puede sentirse como
  con zoom; el ajuste de FOV aleja un poco la cámara para que veas más a tu alrededor.

## Versiones de las tiendas

Solo está probado con la versión de **Steam**. Las versiones de otras tiendas no se han probado.

Aun así, el mod **no usa posiciones fijas del ejecutable**: al arrancar busca el código que tiene que corregir por su
forma (su "huella" de bytes) y lo parchea esté donde esté. Si la huella no aparece, no toca nada y el registro lo
indica. Por eso debería funcionar con cualquier otra versión (de otra tienda o de otra actualización), siempre que el
código que corrige sea el mismo.

Si no es así, el código está abierto: las direcciones y cómo se encontró cada una están en
[docs/RESEARCH.md](docs/RESEARCH.md) (en inglés), así que se puede adaptar, a mano o con ayuda de una IA.

## Instalación

Por ahora no hay releases para descargar: hay que compilarlo (ver
[Compilar desde el código fuente](#compilar-desde-el-código-fuente)). Más adelante se publicarán releases listas para
usar.

Requisitos:
- La versión de **Steam** de LEGO Marvel Super Heroes.
- Un cargador de ASI: [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), compilación Win32,
  renombrado a **`dinput8.dll`** (el juego carga DirectInput 8).

Pasos:
1. Copia `dinput8.dll`, `LegoMarvelSuperHeroesTweaks.asi` y `LegoMarvelSuperHeroesTweaks.ini` a la carpeta del
   juego, junto a `LEGOMARVEL.exe`.
2. **Linux / Steam Deck (Proton):** Wine solo usa un `dinput8.dll` propio si se lo indicas. Añade esto a las
   opciones de lanzamiento del juego en Steam:
   ```
   WINEDLLOVERRIDES="dinput8=n,b" %command%
   ```
3. Inicia el juego. Junto al `.asi` aparece `LegoMarvelSuperHeroesTweaks.log`, por ejemplo:
   ```
   LegoMarvelSuperHeroesTweaks 0.1
   Stutter fix, frame limiter: on (found at 0x005AB032)
   ```

Para desinstalarlo, borra `LegoMarvelSuperHeroesTweaks.asi`.

## Configuración (`LegoMarvelSuperHeroesTweaks.ini`)

```ini
[LegoMarvelSuperHeroesTweaks]
FixStutter = on
```

| Clave | Significado |
|---|---|
| `FixStutter` | `on` (por defecto): sin tirones al cambiar de zona en la ciudad, porque el juego ya no cae a 60 o 30 FPS mientras carga. `off`: como el juego original. |

## Compilar desde el código fuente

En Arch / CachyOS:

```sh
sudo pacman -S mingw-w64-gcc
make          # genera LegoMarvelSuperHeroesTweaks.asi
```

En otros sistemas sirve cualquier toolchain MinGW-w64 de 32 bits (`i686-w64-mingw32-gcc`).

## Cómo funciona (versión corta)

- Los `.asi` son DLL de Windows normales con otra extensión. El juego carga el cargador de ASI (`dinput8.dll`) como
  si fuera DirectInput, y el cargador carga todos los `.asi` de la carpeta.
- El ejecutable de Steam está protegido con SteamStub, que descifra el código al arrancar. El mod busca la huella
  durante hasta 60 segundos, hasta que el código está descifrado.
- En el limitador, el salto que se salta la regla de carga pasa a ser incondicional (un byte, `75` → `EB`). En el
  exe de Steam está en `0x5AB03F`.

La historia completa está en [docs/RESEARCH.md](docs/RESEARCH.md) (en inglés).

## Errores y colaboración

Si encuentras un error, algo que no funciona bien o un problema nuevo del juego, por ejemplo a tasas de FPS altas, abre
un [issue](https://github.com/MathiusSolis/lego-marvel-super-heroes-tweaks/issues) en este repositorio. Ayuda mucho que indiques:
- en qué nivel y en qué momento ocurre;
- a cuántos FPS juegas, y si es en Windows o Linux;
- si también pasa sin el mod;
- el archivo de registro del mod (`LegoMarvelSuperHeroesTweaks.log`).

Si quieres corregirlo tú, las pull requests son bienvenidas. La idea es reunir las mejoras aquí, para que les sirvan a
todos.

## Relacionado

El mismo tipo de correcciones para otros juegos LEGO:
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

## Créditos

- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), de ThirteenAG.
- Herramientas: Linux `perf`, GNU binutils / MinGW-w64.

## Licencia

GPL-3.0-only, ver [LICENSE](LICENSE). LEGO, Marvel y el juego pertenecen a sus respectivos dueños. Este
repositorio no contiene archivos del juego.
