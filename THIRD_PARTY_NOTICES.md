# Third-party notices

Preserve upstream copyright and license notices when redistributing this project. This summary does not replace the license files in the source tree or dependencies.

## Project license: N-Rage Input Next

The combined plugin is licensed under the GNU General Public License, version 2 or (at your option) any later version (`GPL-2.0-or-later`). The root `LICENSE` states the project-level choice and includes the full GPL version 2 text; the inherited `nrage/LICENSE` is preserved unchanged. Windows binary packages include the full inherited text as `GPL-2.0.txt`. See [the licensing rationale](docs/LICENSING_REVIEW.md).

## Inherited N-Rage Input source

- Upstream: [Luna-Project64/nrage-input](https://github.com/Luna-Project64/nrage-input)
- The source import was committed in this repository as [`b84d14c42875a3db1632ed34b6299bcac0e1826c`](https://github.com/TheCraZyDuDee/N-Rage-Input-Next/commit/b84d14c42875a3db1632ed34b6299bcac0e1826c). The 11 inherited file blobs match [upstream commit `7b660cafd3e73814071c25128f2f5c0ae2f99c69`](https://github.com/Luna-Project64/nrage-input/commit/7b660cafd3e73814071c25128f2f5c0ae2f99c69) exactly.
- Inherited source-file headers specify GPL version 2 or (at the recipient's option) any later version. Preserve file-level notices.

## SDL3

- Upstream: [libsdl-org/SDL](https://github.com/libsdl-org/SDL)
- Submodule: `nrage/SDL`
- Pinned revision: `a962f40bbba175e9716557a25d5d7965f134a3d3`
- License: zlib, in the submodule's `LICENSE.txt`.

Windows loads `SDL3.dll` dynamically. The Linux plugin links to the SDL3 shared library supplied by Luna. Both packages include the SDL license as `SDL3-LICENSE.txt`.

## Luna-Project64 Linux

- The [dows SDK](https://github.com/aglab2/dows) supplies the compatibility libraries and resource compiler for Linux builds. Luna provides the runtime libraries.
- `linux/LunaWinEscapeApi.h` comes from [Luna-Project64](https://github.com/Luna-Project64/Luna-Project64/blob/eb56c91d98a615802a323ac04d63851e83e92061/Source/Project64-core/Plugins/LunaWinEscapeApi.h).

## SDL_GameControllerDB

- Upstream: [mdqinc/SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB)
- Submodule: `nrage/SDL_GameControllerDB`
- Pinned revision: `01de5cf46ff3679b5378ec7dae365791e632b76a`
- License: zlib, in the submodule's `LICENSE`. Preserve this notice if redistributing the database or its contents.

The current Windows packages do not bundle the database itself.

## Octomino SDL Input

- Upstream: [Luna-Project64/octomino-sdl-input](https://github.com/Luna-Project64/octomino-sdl-input)
- Its `src/sdl_input.c` source notice identifies MPL-2.0. The project was consulted as a reference.
- A preliminary manual comparison with `nrage/SDLGamepadBackend.cpp` and `.h` did not identify an obvious verbatim block in the portions reviewed. This is not proof of independent authorship; see [the licensing rationale](docs/LICENSING_REVIEW.md) for scope and caveats.

## Binary package notices

The packaging workflow is configured to include `LICENSE.txt`, the full GPL text as `GPL-2.0.txt`, this document as `THIRD_PARTY_NOTICES.md`, and SDL3's notice as `SDL3-LICENSE.txt` in each package. A successful CI run should be checked to verify these files are present in the resulting artifacts.

License notices do not replace any applicable source-code distribution requirements for GPL-covered binaries.
