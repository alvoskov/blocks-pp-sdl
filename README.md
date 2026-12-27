# TETRIS++ remastered

TETRIS++ is a remastered version of TETRIS++ by Radoslav Getov released in 1988
for earlier 16-bit IBM PC compatible computers with 8088 processors running DOS
and equipped with CGA monitors. The original executable was compiled from Turbo
Pascal sources and was named `new_game.exe`.

## Used libraries

The remastered version of TETRIS++ doesn't rely on existing consoles/terminals
and emulates them by means of virtual console based on SDL2. To emulate the
console it uses [textmode](https://github.com/teefoss/textmode) library and
8x8 and 8x16 monospaced CP866 cyrillic fonts from [kbd](https://github.com/legionus/kbd/tree/master/src).

The textmode library was modified during remastering.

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
