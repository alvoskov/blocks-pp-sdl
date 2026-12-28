# BLOCKS++

BLOCKS++ is a remastered version of the "brick game" by Radoslav Getov released
in 1988 for earlier 16-bit IBM PC compatible computers with 8088 processors
running DOS and equipped with CGA monitors. The original executable was compiled
from Turbo Pascal sources and was named `new_game.exe` and had TETRIS++ title.
The remastered version uses a little bit different intro, level selection and
high scores screens to avoid confusion with TETRIS(R) brand/trademark.

The original game (`new_game.exe` for DOS) contains an unique undocumented
feature: if it is launched with any command line argument(s) then it uses MIK
encoding instead of CP866 that allows to correctly show pseudographical symbols
on old Bulgarian computers such as Pravetz-16.

The source code can be divided into four parts:

- video.c, video.h, runtime.c, runtime.h: harness/interfaces written by
  A.L. Voskov, distributed under The Unlicense license.
- fonts.c, fonts.h: based on fonts from kbd.
- intro.c, intro.h, pieces.c, pieces.h, blockspp.c are C99 modules that
  reproduce the logic of the original `new_game.exe` (by Radoslav Getov).
  They were written by A.L. Voskov, but are heavily based on the disassembled
  game (LLM-assisted reconstruction of the game logic in C99 programming
  language). They are distributed under The Unlicense license.
- textcode folder: textcode library source code, written by Thomas Foster,
  modified by A.L. Voskov, distributed under MIT license.

Note: if you are the author/copyright holder and want to discuss the legal
issues (e.g. you consider this program as derivative work and disagree
with the license) - feel free to contact Alexey L. Voskov using e.g. github
issues, https://github.com/alvoskov/blocks-pp-sdl

BLOCKS++ was made purely for educational/recreational purposes and for
preservation of rare retro DOS games.

## Used libraries

The BLOCKS++ doesn't rely on existing consoles/terminals and emulates them by
means of virtual console based on SDL2. To emulate the console it uses
[textmode](https://github.com/teefoss/textmode) library and 8x8 and 8x16
monospaced CP866 cyrillic fonts from [kbd](https://github.com/legionus/kbd/tree/master/src).

The textmode library was modified during remastering.

## Game controls

Controls implemented in the BLOCKS++, i.e. remastered version:

- Left:            Num7 / Home or Num4 / Left
- Rotate CCW:      Num8 / Up or Num5
- Right:           Num9 / PgUp or Num6 / Right
- Rotate CW:       Rotate CW (Num0 / Ins)
- Hard Drop:       Space
- Level +:         Num3 / PgDn
- Level -:         Level - (Num2 / Down)
- Toggle sound:    Num1 / End
- Quit:            ESC
- Pause:           's'/'S'


Controls used in the original `new_game.exe`:

- Left:            Num7 / Home
- Rotate CCW:      Num8 / Up
- Right:           Num9 / PgUp
- Rotate CW:       Rotate CW (Num0 / Ins)
- Hard Drop:       Space
- Level +:         Num6 / Right
- Level -:         Level - (Num2 / Down)
- Toggle sound(?): Num1 / End
- Quit:            ESC
- Pause:           's'/'S'


## Emscripten

```bash
cd ~
git clone https://github.com/emscripten-core/emsdk
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
emcc -O2 fonts.c intro.c pieces.c runtime.c tetrispp.c video.c textmode/color.c textmode/console.c textmode/font.c textmode/screen.c textmode/sound.c textmode/text.c -sUSE_SDL=2 -sASYNCIFY -sASYNCIFY_STACK_SIZE=65536 -sALLOW_MEMORY_GROWTH=1 --shell-file shell.html -o tetrispp.html
python3 -m http.server 8000
```
