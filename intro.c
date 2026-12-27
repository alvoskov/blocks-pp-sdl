#include "intro.h"
#include "video.h"
#include "runtime.h"
#include <string.h>

#define LO ch_block_low
#define UP ch_block_up
#define BL ch_block_left
#define BR ch_block_right
#define XX ch_block
#define sp ch_space

/* =========================================================================
 * Original 15x80 ASCII/CP437 banner from seg_e (data_72 .. data_75)
 * ========================================================================= */
static const unsigned char intro_banner[15][80] = {
    {
        LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO,
        LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO,
        LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO,
        LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO,
        LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO,
    },
    {
        XX, BR, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP,
        UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP,
        UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP,
        UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP,
        UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, BL, XX
    },
    {
        XX, BR, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, BL, XX
    },
    {
        XX, BR, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, BL, XX
    },
    {
        XX, BR, sp, sp, XX, XX, XX, XX, XX, XX, XX, XX, sp, sp, sp, XX,
        XX, XX, XX, XX, XX, sp, sp, sp, XX, XX, XX, XX, XX, XX, XX, XX,
        sp, sp, sp, XX, XX, XX, XX, XX, LO, sp, sp, sp, sp, UP, XX, XX,
        UP, sp, sp, sp, sp, LO, XX, XX, XX, XX, LO, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, BL, XX
    },
    {
        XX, BR, sp, sp, UP, sp, sp, XX, XX, sp, sp, UP, sp, sp, sp, XX,
        XX, sp, sp, sp, UP, sp, sp, sp, UP, sp, sp, XX, XX, sp, sp, UP,
        sp, sp, sp, XX, XX, sp, sp, UP, XX, XX, sp, sp, sp, sp, XX, XX,
        sp, sp, sp, sp, XX, XX, UP, sp, sp, UP, XX, XX, sp, sp, sp, sp,
        sp, sp, sp, sp, XX, XX, sp, sp, sp, sp, sp, sp, sp, sp, BL, XX
    },
    {
        XX, BR, sp, sp, sp, sp, sp, XX, XX, sp, sp, sp, sp, sp, sp, XX,
        XX, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, XX, XX, sp, sp, sp,
        sp, sp, sp, XX, XX, sp, sp, LO, XX, XX, sp, sp, sp, sp, XX, XX,
        sp, sp, sp, sp, UP, XX, XX, LO, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, XX, XX, sp, sp, sp, sp, sp, sp, sp, sp, BL, XX
    },
    {
        XX, BR, sp, sp, sp, sp, sp, XX, XX, sp, sp, sp, sp, sp, sp, XX,
        XX, LO, LO, XX, sp, sp, sp, sp, sp, sp, sp, XX, XX, sp, sp, sp,
        sp, sp, sp, XX, XX, XX, XX, XX, UP, sp, sp, sp, sp, sp, XX, XX,
        sp, sp, sp, sp, sp, sp, UP, XX, XX, LO, sp, sp, sp, sp, sp, sp,
        XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, sp, sp, sp, sp, BL, XX
    },
    {
        XX, BR, sp, sp, sp, sp, sp, XX, XX, sp, sp, sp, sp, sp, sp, XX,
        XX, sp, sp, UP, sp, sp, sp, sp, sp, sp, sp, XX, XX, sp, sp, sp,
        sp, sp, sp, XX, XX, sp, UP, XX, XX, LO, sp, sp, sp, sp, XX, XX,
        sp, sp, sp, sp, sp, sp, sp, sp, UP, XX, XX, LO, sp, sp, sp, sp,
        sp, sp, sp, sp, XX, XX, sp, sp, sp, sp, sp, sp, sp, sp, BL, XX
    },
    {
        XX, BR, sp, sp, sp, sp, sp, XX, XX, sp, sp, sp, sp, sp, sp, XX,
        XX, sp, sp, sp, sp, LO, sp, sp, sp, sp, sp, XX, XX, sp, sp, sp,
        sp, sp, sp, XX, XX, sp, sp, UP, XX, XX, sp, sp, sp, sp, XX, XX,
        sp, sp, sp, sp, XX, XX, LO, sp, sp, LO, XX, XX, sp, sp, sp, sp,
        sp, sp, sp, sp, XX, XX, sp, sp, sp, LO, XX, LO, sp, sp, BL, XX
    },
    {
        XX, BR, sp, sp, sp, sp, LO, XX, XX, LO, sp, sp, sp, sp, sp, XX,
        XX, XX, XX, XX, XX, XX, sp, sp, sp, sp, LO, XX, XX, LO, sp, sp,
        sp, sp, LO, XX, XX, LO, sp, sp, XX, XX, LO, sp, sp, LO, XX, XX,
        LO, sp, sp, sp, sp, UP, XX, XX, XX, XX, UP, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, UP, sp, sp, sp, BL, XX
    },
    {
        XX, BR, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, BL, XX
    },
    {
        XX, BR, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp,
        sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, sp, BL, XX
    },
    {
        XX, BR, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO,
        LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO,
        LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO,
        LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO,
        LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, LO, BL, XX
    },
    {
        UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP,
        UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP,
        UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP,
        UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP,
        UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP, UP
    }
};



/* CP866 string "Работать надо!" from seg_a (data_44e) */
static const unsigned char rabotat_nado[15] = {
    0x90, 0xA0, 0xA1, 0xAE, 0xE2, 0xA0, 0xE2, 0xEC, 0x20,
    0xAD, 0xA0, 0xA4, 0xAE, 0x21, 0x00
};



void show_high_scores_title(int x, int y)
{
    unsigned char line[] = "|   TETRIS++   HIGH   SCORES    |";
    size_t len = strlen((char *) line);
    line[0] = XX; line[len - 1] = XX;
    video_textcolor(0x0B);
    video_print_at(x, y + 1, (char *) line);
    for (size_t i = 1; i < len - 1; i++) { line[i] = UP; }
    video_print_at(x, y, (char *) line);
    for (size_t i = 1; i < len - 1; i++) { line[i] = LO; }
    video_print_at(x, y + 2, (char *) line);
}

/**
 * @brief Shows the static part of the intro screen: a frame around the logo,
 * author name and "You have to work!" string.
 */
static void show_static_intro_screen(void)
{
    video_set_mode(MODE_CO80);
    video_hide_cursor();
    video_textattr(0x07);
    video_clrscr();

    // Rows 19..21: red box around "A Game by Radoslav Getov" (yellow text)
    video_textattr(0x4E);
    video_print_at(25, 19, "                              ");
    video_print_at(25, 20, "   A Game by Radoslav Getov   ");
    video_print_at(25, 21, "                              ");

    // Row 25: "Работать надо!" ("You have to work!") in CP866 (attr 0x07)
    video_textattr(0x07);
    video_print_at(33, 25, (const char *)rabotat_nado);

    // Outer border of the 80x15 logo box (color 0x0B)
    for (int x = 1; x <= 80; x++) {
        video_put_cell(x, 1,  intro_banner[0][x - 1],  0x0B);
        video_put_cell(x, 15, intro_banner[14][x - 1], 0x0B);
    }
    for (int y = 1; y <= 15; y++) {
        video_put_cell(1,  y, intro_banner[y - 1][0],  0x0B);
        video_put_cell(80, y, intro_banner[y - 1][79], 0x0B);
    }

    // Inner border of the 80x15 logo box (color 0x0D)
    for (int x = 2; x <= 79; x++) {
        video_put_cell(x, 2,  intro_banner[1][x - 1],  0x0D);
        video_put_cell(x, 14, intro_banner[13][x - 1], 0x0D);
    }
    for (int y = 2; y <= 14; y++) {
        video_put_cell(2,  y, intro_banner[y - 1][1],  0x0D);
        video_put_cell(79, y, intro_banner[y - 1][78], 0x0D);
    }
    video_refresh();
}

/* =========================================================================
 * Exact intro animation (sub_33) + separate level selection screen (loc_103)
 * ========================================================================= */
void show_intro_screen(void)
{
    int iter = 0;
    int sweep_col;
    KeyCode key;

    show_static_intro_screen();

    // High-speed twinkling loop
    sweep_col = tp_random(76) + 3;
    clear_key_buffer();

    while (!read_key_nonblock(&key)) {
        if ((iter % 37) == 0) {
            if (sweep_col < 78) {
                sweep_col++;
            } else {
                sweep_col = 3;
            }
        }

        const int rx = (int)(((long)tp_random(5) * 17L + sweep_col) % 75L) + 3;
        const int ry = (int)tp_random(11) + 3;
        const unsigned char ch = intro_banner[ry - 1][rx - 1];
        int active = 1;

        if (ch == ' ') {
            active = 0;
        } else if (ch == XX) {
            const unsigned char half_ch = (tp_random(1000) & 1) ? LO : UP;
            const unsigned char fg = (unsigned char)(tp_random(6) + 9);
            const unsigned char bg = (unsigned char)(tp_random(6) + 1);
            const unsigned char attr = (unsigned char)((bg << 4) | fg);
            video_put_cell(rx, ry, half_ch, attr);
        } else if (ch == UP || ch == LO) {
            unsigned char fg;
            do {
                fg = (unsigned char)(tp_random(15) + 1);
            } while (fg == 7 || fg == 8);
            video_put_cell(rx, ry, ch, fg);
        }

        if (active) {
            if (iter > 4000) {
                tp_delay(50);
            } else {
                tp_delay(5);
            }
            video_refresh();
        }
        iter++;
        if (iter > 4000) {
            iter %= 5000;
        }
    }

    clear_key_buffer();
}

#undef LO
#undef UP
#undef BL
#undef BR
#undef XX
#undef sp
