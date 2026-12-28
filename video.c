/**
 * @file video.c
 * @brief Cross-platform compatibility layer that implements or emulates the
 * classic 80x50 and 80x25 text modes.
 * @copyright Developed by A.L. Voskov.
 *
 * Distributed under The Unlicense license.
 */
#include "video.h"
#include "runtime.h"
#include "fonts.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define _POSIX_C_SOURCE 200809L
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

#ifdef TP_USE_SDL
#include "textmode/textmode.h"
#elif defined(__WATCOMC__)
#include <i86.h>
#include <dos.h>
#include <conio.h>
#endif

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

static unsigned char cur_attr = 0x07;
static unsigned char sound_enabled = 1;
static int current_x = 1;
static int current_y = 1;

void set_sound_enabled(int enabled)
{
    sound_enabled = enabled;
}

int get_sound_enabled()
{
    return sound_enabled;
}

void video_delay(unsigned long ms)
{
    const unsigned long long tic = tp_timer_ms();
    video_refresh();
    do {
        tp_delay(32);
        video_refresh();
    } while (tp_timer_ms() < tic + ms + 1);
}


#ifdef TP_USE_SDL
/* ===== Beginning of SDL2 part ===== */

static int pending_scancode = 0;
static int queued_key = -1;
static VideoOptions current_vopts = {
    .title = "TETRIS++",
    .mode = MODE_CO80,
    .full_screen = true,
    .scale = 2
};

/**
 * @brief Returns the key code (or 0 + scancode for arrows) or -1 if it
 * should be ignored.
 */
static int translate_sdl_key(SDL_Keysym keysym, int *scancode_out)
{
    *scancode_out = 0;
    SDL_Keycode sym = keysym.sym;

    switch (sym) {
        case SDLK_LEFT:
            *scancode_out = 0x4B;
            return 0;
        case SDLK_RIGHT:
            *scancode_out = 0x4D;
            return 0;
        case SDLK_UP:
            *scancode_out = 0x48;
            return 0;
        case SDLK_DOWN:
            *scancode_out = 0x50;
            return 0;

        case SDLK_KP_0: return '0';
        case SDLK_KP_1: return '1';
        case SDLK_KP_2: return '2';
        case SDLK_KP_3: return '3';
        case SDLK_KP_4: return '4';
        case SDLK_KP_5: return '5';
        case SDLK_KP_6: return '6';
        case SDLK_KP_7: return '7';
        case SDLK_KP_8: return '8';
        case SDLK_KP_9: return '9';
        case SDLK_KP_PLUS: return '+';
        case SDLK_KP_MINUS: return '-';
        case SDLK_KP_ENTER:
        case SDLK_RETURN:
            return 0x0D;
        case SDLK_ESCAPE:
            return 0x1B;
        case SDLK_TAB:
        case SDLK_KP_TAB:
            return 0x09;
        case SDLK_BACKSPACE:
            return 0x08;
        case SDLK_SPACE:
            return ' ';

        default: {
            /* Обычные печатные ASCII-символы */
            if (sym >= 0x20 && sym <= 0x7E) {
                int ch = (int)sym;
                /* Учитываем Shift и CapsLock для латинских букв при вводе имени */
                if (ch >= 'a' && ch <= 'z') {
                    bool shift = (keysym.mod & KMOD_SHIFT) != 0;
                    bool caps  = (keysym.mod & KMOD_CAPS) != 0;
                    if (shift ^ caps) {
                        ch = ch - 'a' + 'A';
                    }
                } else if (keysym.mod & KMOD_SHIFT) {
                    /* Полезные символы с Shift для имени игрока и '+' */
                    if (ch == '=') return '+';
                    if (ch == '-') return '_';
                    if (ch == '1') return '!';
                }
                return ch;
            }
            return -1;
        }
    }
}


int tp_anykeypressed(void)
{
    if (queued_key >= 0 || pending_scancode != 0) {
        return 1;
    }

    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) {
            queued_key = 0x1B;
            return 1;
        }
        if (ev.type == SDL_WINDOWEVENT) {
            if (ev.window.event == SDL_WINDOWEVENT_EXPOSED ||
                ev.window.event == SDL_WINDOWEVENT_RESIZED) {
                //refresh();
            }
            continue;
        }
        if (ev.type == SDL_KEYDOWN) {
            if (ev.key.repeat && (ev.key.keysym.sym == SDLK_SPACE ||
                                  ev.key.keysym.sym == SDLK_DOWN ||
                                  ev.key.keysym.sym == SDLK_KP_2 ||
                                  ev.key.keysym.sym == SDLK_RETURN)) {
                continue;
            }
            int sc = 0;
            const int code = translate_sdl_key(ev.key.keysym, &sc);
            if (code >= 0) {
                // Begin with queued_key (0 for arrows), then pending_scancode (0x4B etc.)
                queued_key = code;
                pending_scancode = sc;
                return 1;
            }
        }
        if (ev.type == SDL_WINDOWEVENT) {
            if (ev.window.event == SDL_WINDOWEVENT_EXPOSED ||
                ev.window.event == SDL_WINDOWEVENT_RESIZED ||
                ev.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                DOS_OnWindowResized();
            }
            continue;
        }
    }
    return 0;
}


int tp_readkey(void)
{
    // Return the first byte STRICTLY FROM THE BEGINNING (queued_key == 0),
    // scancode should be returned only in subsequent calls
    if (queued_key >= 0) {
        int k = queued_key;
        queued_key = -1;
        return k;
    }
    if (pending_scancode != 0) {
        int sc = pending_scancode;
        pending_scancode = 0;
        return sc;
    }

    //refresh();

#ifdef __EMSCRIPTEN__
    while (1) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_WINDOWEVENT) {
                if (ev.window.event == SDL_WINDOWEVENT_EXPOSED ||
                    ev.window.event == SDL_WINDOWEVENT_RESIZED ||
                    ev.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                    //refresh();
                }
                continue;
            }
            if (ev.type == SDL_KEYDOWN) {
                int sc = 0;
                int code = translate_sdl_key(ev.key.keysym, &sc);
                if (code >= 0) {
                    pending_scancode = sc;
                    return code;
                }
            }
            if (ev.type == SDL_WINDOWEVENT) {
                if (ev.window.event == SDL_WINDOWEVENT_EXPOSED ||
                    ev.window.event == SDL_WINDOWEVENT_RESIZED ||
                    ev.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                    DOS_OnWindowResized();
                }
                continue;
            }
        }
        emscripten_sleep(10);
    }
#else
    SDL_Event ev;
    while (SDL_WaitEvent(&ev)) {
        if (ev.type == SDL_QUIT) {
            return 0x1B;
        }
        if (ev.type == SDL_WINDOWEVENT) {
            if (ev.window.event == SDL_WINDOWEVENT_EXPOSED ||
                ev.window.event == SDL_WINDOWEVENT_RESIZED) {
                //refresh();
            }
            continue;
        }
        if (ev.type == SDL_KEYDOWN) {
            int sc = 0;
            int code = translate_sdl_key(ev.key.keysym, &sc);
            if (code >= 0) {
                pending_scancode = sc;
                return code;
            }
        }
        if (ev.type == SDL_WINDOWEVENT) {
            if (ev.window.event == SDL_WINDOWEVENT_EXPOSED ||
                ev.window.event == SDL_WINDOWEVENT_RESIZED ||
                ev.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                DOS_OnWindowResized();
            }
            continue;
        }
    }
#endif
    return 0x1B;
}

static void video_initscreen()
{
    if (current_vopts.mode == MODE_CO80) {
        DOS_InitScreen(current_vopts.title, 80, 25, DOS_MODE80, 8);
    } else {
        DOS_InitScreen(current_vopts.title, 40, 25, DOS_MODE40, 8);
    }
    if (current_vopts.full_screen) {
        DOS_SetFullscreen(true);
    } else {
        DOS_SetFullscreen(false);
        const int scale_mul = (current_vopts.mode == MODE_CO40) ? 2 : 1;
        DOS_SetScreenScale(current_vopts.scale * scale_mul);
    }
}

void video_init(const VideoOptions *opts)
{
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    DOS_InitSound();
    atexit(SDL_Quit);
    DOS_SetFont16(font_8x16);
    DOS_SetFont8(font_8x8);
    current_vopts = *opts;
    current_vopts.title = (opts->title != NULL) ? opts->title : "Default";
    video_initscreen();
}

void video_close(void)
{
}

void video_refresh(void)
{
    DOS_DrawScreen();
}

void play_tone(unsigned short freq, unsigned short ms)
{
    if (!sound_enabled) return;
    DOS_AddSound(freq, ms);
}

#if 0
void video_set_mode(VideoMode mode)
{
    if (mode != current_vopts.mode) {
        current_vopts.mode = mode;
        DOS_FreeScreen();
        video_initscreen();
        video_gotoxy(1, 1);
    } else {
        DOS_ClearScreen();
        DOS_GotoXY(1, 1);
    }
}
#endif

void video_set_mode(VideoMode mode)
{
    if (mode != current_vopts.mode) {
        current_vopts.mode = mode;
        // Older variant instead of new API
        // DOS_FreeScreen();
        // video_initscreen();
        if (mode == MODE_CO80) {
            DOS_ChangeMode(80, 25, DOS_MODE80);
        } else {
            DOS_ChangeMode(40, 25, DOS_MODE40);
        }
        video_gotoxy(1, 1);
    } else {
        DOS_ClearScreen();
        DOS_GotoXY(1, 1);
    }
}


void video_hide_cursor(void)
{
    DOS_SetCursorType(DOS_CURSOR_NONE);
}

void video_show_cursor(void)
{
    DOS_SetCursorType(DOS_CURSOR_FULL);
}

void video_gotoxy(int x, int y)
{
    current_x = x;
    current_y = y;
    DOS_GotoXY(x - 1, y - 1);
}

void video_clrscr(void)
{
    DOS_ClearScreen();
    DOS_GotoXY(1, 1);
}

void video_textcolor(unsigned char color)
{
    if (color & 0xF0) {
        color = (color & 0x0F) | 0x80;
    }
    cur_attr = (cur_attr & 0x70) | color;
}

void video_textattr(unsigned char attr)
{
    cur_attr = attr;
}

void video_textbackground(unsigned char color)
{
    cur_attr = (cur_attr & 0x8F) | ((color & 0x07) << 4);
}

void video_put_cell(int x, int y, unsigned char ch, unsigned char attr)
{
    video_gotoxy(x, y);
    DOS_SetForeground(attr & 0xF);
    DOS_SetBackground((attr >> 4) & 0x7);
    DOS_SetBlink(attr & 0x80);
    DOS_PrintChar(ch);
}


void video_print_at(int x, int y, const char *str)
{
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        video_put_cell(x + i, y, (unsigned char)str[i], cur_attr);
    }
    video_gotoxy(x + i, y);
}

void clear_key_buffer(void)
{
    while (tp_anykeypressed()) {
        (void) tp_readkey();
    }
}


unsigned int read_key_nonblock(KeyCode *code)
{
    if (tp_anykeypressed()) {
        code->ascii = tp_readkey();
        if (code->ascii == 0) {
            code->scancode = tp_readkey();
        } else {
            code->scancode = 0;
        }
        return 1;
    } else {
        return 0;
    }
}

char *tp_get_string(char *out, size_t buf_size)
{
    size_t pos = 0;
    memset(out, 0, buf_size);
    while (1) {
        KeyCode code;
        if (read_key_nonblock(&code) && code.ascii != 0 && code.ascii != 0xE0) {
            const unsigned char ch = code.ascii;
            if (ch == 0x0D) { // Enter - the input is confirmed
                return out;
            } else if (ch == 0x08) { // Backspace
                const int final_x = current_x - 1;
                if (pos > 0) {
                    out[pos--] = 0;
                    video_gotoxy(final_x, current_y);
                    DOS_PrintChar(' ');
                    video_gotoxy(final_x, current_y);
                }
            } else if (ch >= 32 && ch < 127) {
                // Just ordinary typed symbol (no more than 7 symbols)
                if (pos < buf_size - 1) {
                    out[pos++] = (char)ch;
                    DOS_PrintChar(ch);
                    current_x++;
                }
            }
        } else {
            tp_delay(10);
        }
        video_refresh();
    }
    return out;
}


/* ===== Ending of SDL2 part ===== */
#else
/* ===== Beginning of DOS / Open Watcom part ===== */
void video_refresh(void)
{
}

void play_tone(unsigned short freq, unsigned short ms)
{
    if (!sound_enabled) return;
    sound(freq);
    tp_delay(ms);
    nosound();
}

static int video_get_cols(void)
{
    unsigned char far *bios_cols = (unsigned char far *)MK_FP(0x0040, 0x004A);
    return (*bios_cols == 40) ? 40 : 80;
}

void video_set_mode(VideoMode mode)
{
    union REGS r;
    r.h.ah = 0x00;
    r.h.al = (mode == MODE_CO80) ? 3 : 1;
    int86(0x10, &r, &r);
}

void video_hide_cursor(void)
{
    union REGS r;
    r.h.ah = 0x01;
    r.x.cx = 0x2000;
    int86(0x10, &r, &r);
}

void video_show_cursor(void)
{
    union REGS r;
    r.h.ah = 0x01;
    r.x.cx = 0x0607;
    int86(0x10, &r, &r);
}

void video_gotoxy(int x, int y)
{
    union REGS r;
    r.h.ah = 0x02;
    r.h.bh = 0;
    r.h.dl = (unsigned char)(x - 1);
    r.h.dh = (unsigned char)(y - 1);
    current_x = x;
    current_y = y;
    int86(0x10, &r, &r);
}

void video_clrscr(void)
{
    union REGS r;
    int cols = video_get_cols();
    r.x.ax = 0x0600;
    r.h.bh = cur_attr;
    r.x.cx = 0x0000;
    r.h.dh = 24;
    r.h.dl = (unsigned char)(cols - 1);
    int86(0x10, &r, &r);
    video_gotoxy(1, 1);
}

void video_textcolor(unsigned char color)
{
    if (color & 0xF0) {
        color = (color & 0x0F) | 0x80;
    }
    cur_attr = (cur_attr & 0x70) | color;
}

void video_textattr(unsigned char attr)
{
    cur_attr = attr;
}

void video_textbackground(unsigned char color)
{
    cur_attr = (cur_attr & 0x8F) | ((color & 0x07) << 4);
}

void video_put_cell(int x, int y, unsigned char ch, unsigned char attr)
{
    unsigned char far *bios_mode = (unsigned char far *)MK_FP(0x0040, 0x0049);
    int cols = video_get_cols();
    unsigned short seg = (*bios_mode == 7) ? 0xB000 : 0xB800;
    unsigned short far *vram = (unsigned short far *)MK_FP(seg, 0);

    if (x >= 1 && x <= cols && y >= 1 && y <= 25) {
        vram[(y - 1) * cols + (x - 1)] = ((unsigned short)attr << 8) | ch;
    }
}

void video_print_at(int x, int y, const char *str)
{
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        video_put_cell(x + i, y, (unsigned char)str[i], cur_attr);
    }
    video_gotoxy(x + i, y);
}

void clear_key_buffer(void)
{
    union REGPACK r;
    for (;;) {
        memset(&r, 0, sizeof(r));
        r.h.ah = 0x01;
        intr(0x16, &r);
        if (r.w.flags & INTR_ZF) break;
        r.h.ah = 0x00;
        intr(0x16, &r);
    }
}


unsigned int read_key_nonblock(KeyCode *code)
{
    if (kbhit()) {
        code->ascii = getch();
        if (code->ascii == 0) {
            code->scancode = getch();
        } else {
            code->scancode = 0;
        }
        return 1;
    } else {
        return 0;
    }
}

void video_init(const VideoOptions *opts)
{
}

void video_close(void)
{
}

char *tp_get_string(char *out, size_t buf_size)
{
    return fgets(out, buf_size, stdin);
}

/* ===== Ending of DOS / Open Watcom part ===== */
#endif

