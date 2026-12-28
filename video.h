/**
 * @file video.h
 * @brief Cross-platform compatibility layer that implements or emulates the
 * classic 80x50 and 80x25 text modes.
 * @copyright Developed by A.L. Voskov.
 *
 * Distributed under The Unlicense license.
 */
#ifndef VIDEO_H_
#define VIDEO_H_
#include <stddef.h>
#include <stdbool.h>

typedef enum {
    MODE_CO80,
    MODE_CO40
} VideoMode;


typedef struct {
    const char *title;
    VideoMode mode;
    bool full_screen;
    int scale;
} VideoOptions;


typedef struct {
    unsigned char ascii;
    unsigned char scancode;
} KeyCode;


static inline unsigned int KeyCode_to_uint(KeyCode obj)
{
    if (obj.ascii == 0) {
        return (obj.scancode << 8) | obj.ascii;
    } else {
        return obj.ascii;
    }
}

enum {
    TP_KEY_HOME  = 0x4700,
    TP_KEY_UP    = 0x4800,
    TP_KEY_PGUP  = 0x4900,
    TP_KEY_LEFT  = 0x4B00,
    TP_KEY_NUM5  = 0x4C00,
    TP_KEY_RIGHT = 0x4D00,
    TP_KEY_END   = 0x4F00,
    TP_KEY_DOWN  = 0x5000,
    TP_KEY_PGDN  = 0x5100,
    TP_KEY_INS   = 0x5200,
    TP_KEY_ESC   = 0x1B,
    TP_KEY_SPACE = 0x20
};

enum {
    ch_space       = 0x20,
    ch_corner_bl   = 0xC8,
    ch_corner_br   = 0xBC,
    ch_vert        = 0xBA,
    ch_horiz       = 0xCD,
    ch_shade_med   = 0xB1,
    ch_shade_lt    = 0xB0,
    ch_block       = 0xDB,
    ch_block_low   = 0xDC,
    ch_block_left  = 0xDD,
    ch_block_right = 0xDE,
    ch_block_up    = 0xDF
};

/* MIK character set for Pravets-16 */
/*
ch_corner_bl = 0xC8;
ch_corner_br = 0xD8;
ch_vert      = 0xC7;
ch_horiz     = 0xCD;
ch_block     = 0xDB;
ch_shade_med = 0xD1;
ch_shade_lt  = 0xD0;
*/



void set_sound_enabled(int enabled);
int get_sound_enabled();

void video_init(const VideoOptions *opts);
void video_close(void);
void video_refresh(void);
void video_set_mode(VideoMode mode);
void video_hide_cursor(void);
void video_show_cursor(void);
void video_gotoxy(int x, int y);
void video_clrscr(void);
void video_textcolor(unsigned char color);
void video_textattr(unsigned char attr);
void video_textbackground(unsigned char color);
void video_put_cell(int x, int y, unsigned char ch, unsigned char attr);
void video_print_at(int x, int y, const char *str);
void video_delay(unsigned long ms);
void play_tone(unsigned short freq, unsigned short ms);
void clear_key_buffer(void);
unsigned int read_key_nonblock(KeyCode *code);
char *tp_get_string(char *out, size_t buf_size);

#endif
