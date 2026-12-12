# LegoMarvelSuperHeroesTweaks: build with the i686 MinGW-w64 toolchain (Arch/CachyOS: pacman -S mingw-w64-gcc)
CC      = i686-w64-mingw32-gcc
CFLAGS  = -O2 -Wall -Wextra
LDFLAGS = -shared -s -static-libgcc
VERSION = 0.1

all: LegoMarvelSuperHeroesTweaks.asi

LegoMarvelSuperHeroesTweaks.asi: src/legomarvelsuperheroestweaks.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

dist: LegoMarvelSuperHeroesTweaks.asi
	@mkdir -p dist
	python3 -c "import zipfile; z=zipfile.ZipFile('dist/LegoMarvelSuperHeroesTweaks-$(VERSION).zip','w',zipfile.ZIP_DEFLATED); [z.write(f) for f in ('LegoMarvelSuperHeroesTweaks.asi','LegoMarvelSuperHeroesTweaks.ini','README.md','README.es.md','LICENSE')]; z.close()"

clean:
	rm -rf LegoMarvelSuperHeroesTweaks.asi dist

.PHONY: all dist clean
