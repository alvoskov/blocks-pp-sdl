/**
 * @file intro.c
 * @brief BLOCKS++ (new_game.exe) engine remake in C99: game intro
 * and high scores table.
 * @copyright The code was written by A.L. Voskov by means of reconstruction
 * of game logic from the disassembled new_game.exe.
 *
 * Distributed under The Unlicense license.
 *
 * The original game was developed by Radoslav Getov in 1988.
 */
#include "intro.h"
#include "video.h"
#include "runtime.h"
#include <stdio.h>
#include <string.h>

#define SCORE_FILE      "blockspp.res"
#define MAX_SCORES      15

typedef struct {
    unsigned char len; ///< Compatibility with Pascal string[15]
    char name[15];
    uint16_t score;
} HighScore;


#ifndef ORIGINAL_INTRO

/**
 * @details Symbols legend:
 *
 * - `.` - space (ASCII 0x20)
 * - `#` - block (UNICODE 0x2588, CP437 0xDB)
 * - `v` - lower half block (UNICODE 0x2584, CP437 0xDC)
 * - `^` - upper half block (UNICODE 0x2580, CP437 0xDF)
 * - `<` - left half block  (UNICODE 0x258C, CP437 0xDD)
 * - `>` - right half block (UNICODE 0x2590, CP437 0xDE)
 */
static unsigned char intro_banner[15][81] = {
    {"vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv"},
    {"#>^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^<#"},
    {"#>............................................................................<#"},
    {"#>............................................................................<#"},
    {"#>..#####v....^##^......v####v.....v###v....##...v##...v####v.................<#"},
    {"#>..##..^##....##......##^..^##...##^.^##...##..v##^..##^..^##......##........<#"},
    {"#>..##..v#^....##......##....##...##........##.v##^...^##v..........##........<#"},
    {"#>..#####v.....##......##....##...##........#####^.....^##v.....##########....<#"},
    {"#>..##..^##....##......##....##...##........##.^##v......^##v.......##........<#"},
    {"#>..##..v##....##...v..##v..v##...##v.v##...##..^##v..##v..v##......##...v#v..<#"},
    {"#>..#####^....v######...^####^.....^###^....##v..v##...^####^.............^...<#"},
    {"#>............................................................................<#"},
    {"#>............................................................................<#"},
    {"#>vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv<#"},
    {"^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"""}
};

#else

/**
 * @brief An original banner taken from `new_game.exe`, it is disabled by default
 * to avoid any confusion with TETRIS(R) brand. Saved only for historical/reference
 * purposes.
 */
static unsigned char intro_banner[15][81] = {
    {"vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv"},
    {"#>^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^<#"},
    {"#>............................................................................<#"},
    {"#>............................................................................<#"},
    {"#>..########...######...########...#####v....^##^....v####v...................<#"},
    {"#>..^..##..^...##...^...^..##..^...##..^##....##....##^..^##........##........<#"},
    {"#>.....##......##..........##......##..v##....##....^##v............##........<#"},
    {"#>.....##......##vv#.......##......#####^.....##......^##v......##########....<#"},
    {"#>.....##......##..^.......##......##.^##v....##........^##v........##........<#"},
    {"#>.....##......##....v.....##......##..^##....##....##v..v##........##...v#v..<#"},
    {"#>....v##v.....#######....v##v....v##v..##v..v##v....^####^...............^...<#"},
    {"#>............................................................................<#"},
    {"#>............................................................................<#"},
    {"#>vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv<#"},
    {"^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"}
};
#endif


/* CP866 string "Работать надо!" from seg_a (data_44e) */
static const unsigned char rabotat_nado[15] = {
    0x90, 0xA0, 0xA1, 0xAE, 0xE2, 0xA0, 0xE2, 0xEC, 0x20,
    0xAD, 0xA0, 0xA4, 0xAE, 0x21, 0x00
};


static inline unsigned char sym_to_glyph(unsigned char sym)
{
    switch (sym) {
    case '#': return ch_block;
    case 'v': return ch_block_low;
    case '^': return ch_block_up;
    case '<': return ch_block_left;
    case '>': return ch_block_right;
    case '.': default: return ' ';
    }
}


static void decode_intro_banner(void)
{
    for (int y = 0; y < 15; y++) {
        for (int x = 0; x < 80; x++) {
            intro_banner[y][x] = sym_to_glyph(intro_banner[y][x]);
        }
    }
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

/**
 * @brief Show the intro screen with the animated logo and static elements.
 */
void show_intro_screen(void)
{
    int iter = 0;
    int sweep_col;
    KeyCode key;

    decode_intro_banner();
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
        } else if (ch == ch_block) {
            const unsigned char half_ch = (tp_random(1000) & 1) ? ch_block_low : ch_block_up;
            const unsigned char fg = (unsigned char)(tp_random(6) + 9);
            const unsigned char bg = (unsigned char)(tp_random(6) + 1);
            const unsigned char attr = (unsigned char)((bg << 4) | fg);
            video_put_cell(rx, ry, half_ch, attr);
        } else if (ch == ch_block_up || ch == ch_block_low) {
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


////////////////////////////////////////////
///// High scores table implementation /////
////////////////////////////////////////////

static void show_high_scores_title(int x, int y)
{
    unsigned char line[] = "|   " GAME_TITLE "   HIGH   SCORES    |";
    size_t len = strlen((char *) line);
    line[0] = ch_block; line[len - 1] = ch_block;
    video_textcolor(0x0B);
    video_print_at(x, y + 1, (char *) line);
    for (size_t i = 1; i < len - 1; i++) { line[i] = ch_block_up; }
    video_print_at(x, y, (char *) line);
    for (size_t i = 1; i < len - 1; i++) { line[i] = ch_block_low; }
    video_print_at(x, y + 2, (char *) line);
}


static void show_high_scores_table(const HighScore *table, unsigned short final_score, int count, int pos)
{
    video_hide_cursor();
    video_textbackground(0);
    video_clrscr();
    show_high_scores_title(2, 1);

    for (int i = 0; i < count; i++) {
        char line[64];
        char disp_name[16];
        unsigned char color = (i == 0) ? 0x0E : 0x0F;
        if (i == pos) color |= 0x80;

        memcpy(disp_name, table[i].name, 15);
        disp_name[15] = '\0';

        video_textcolor(color);
        sprintf(line, "%2d     %-15s %6d", i + 1, disp_name, table[i].score);
        video_print_at(3, 5 + i, line);
    }

    {
        char line[64];
        video_textcolor(0x0D);
        video_print_at(7, 6 + count, "Your score : ");
        sprintf(line, "%u", final_score);
        video_textcolor(0x8D);
        video_print_at(7 + 13, 6 + count, line);
    }

    video_textcolor(0x09);
    video_print_at(7, 8 + count, "Press 'ESC' to exit or");
    video_print_at(5, 9 + count, "any key for another game : ");
    video_show_cursor();
}

/**
 * @brief Load high scores entry from file. It intentionally reads
 * field separately to be independent on the structure field alignment
 * on different compilers and endianness of CPUs.
 */
static int load_high_scores_entry(FILE *f, HighScore *table, size_t idx)
{
    size_t count = 0;
    uint8_t score_lo = 0, score_hi = 0;
    count += fread(&table[idx].len, sizeof(unsigned char), 1, f);
    count += fread(&table[idx].name, sizeof(char), 15, f);
    count += fread(&score_lo, sizeof(uint8_t), 1, f);
    count += fread(&score_hi, sizeof(uint8_t), 1, f);
    table[idx].score = (uint16_t) (((uint16_t) score_hi << 8) | score_lo);
    int is_ok = (count == 1 + 15 + 2);
    if (is_ok) {
        for (int i = table[idx].len; i < 15; i++) {
            table[idx].name[i] = ' ';
        }
    }
    return is_ok;
}


static int load_high_scores_table(HighScore *table)
{
    int count = 0;
    FILE *f = fopen(SCORE_FILE, "rb");
    memset(table, 0, sizeof(HighScore) * (MAX_SCORES + 1));
    if (f != NULL) {
        for (size_t i = 0; i < MAX_SCORES; i++) {
            if (load_high_scores_entry(f, table, i)) {
                count++;
            } else {
                break;
            }
        }
        fclose(f);
    }
    return count;
}


static void save_high_scores_entry(FILE *f, const HighScore *table, size_t idx)
{
    const uint8_t score_hi = (uint8_t) ((table[idx].score >> 8) & 0xFFU);
    const uint8_t score_lo = (uint8_t)  (table[idx].score & 0xFFU);
    fwrite(&table[idx].len, sizeof(unsigned char), 1, f);
    fwrite(&table[idx].name, sizeof(char), 15, f);
    fwrite(&score_lo, sizeof(uint8_t), 1, f);
    fwrite(&score_hi, sizeof(uint8_t), 1, f);
}


static void save_high_scores_table(const HighScore *table, int count)
{
    FILE *f = fopen(SCORE_FILE, "wb");
    if (f != NULL) {
        for (int i = 0; i < count; i++) {
            save_high_scores_entry(f, table, i);
        }
        fclose(f);
    }
}

/**
 * @brief Implementation of high scores table: load, show, add, save.
 */
void handle_high_scores(unsigned short final_score)
{
    HighScore table[MAX_SCORES + 1];
    int i, pos = -1;
    char name_buf[32];
    char clean_name[16];
    int count = load_high_scores_table(table);

    if (count < MAX_SCORES || final_score > (unsigned short)table[count - 1].score) {
        video_textcolor(0x0A);
        video_print_at(1, 25, "Enter your name : ");
        video_show_cursor();
        video_gotoxy(19, 25);
        video_refresh();

        if (tp_get_string(name_buf, sizeof(name_buf)) != NULL) {
            char *p = name_buf;
            name_buf[strcspn(name_buf, "\r\n")] = '\0';
            while (*p == ' ') p++;

            if (*p != '\0') {
                memset(clean_name, ' ', 15);
                clean_name[15] = '\0';
                for (i = 0; i < 15 && p[i] != '\0'; i++) {
                    clean_name[i] = p[i];
                }

                for (i = 0; i < count; i++) {
                    if (strncmp(table[i].name, clean_name, 15) == 0) {
                        if ((short)final_score > table[i].score) {
                            memmove(&table[i], &table[i + 1], (count - i - 1) * sizeof(HighScore));
                            count--;
                        } else {
                            goto show_table;
                        }
                        break;
                    }
                }

                pos = count;
                while (pos > 0 && table[pos - 1].score < (short)final_score) {
                    if (pos < MAX_SCORES) table[pos] = table[pos - 1];
                    pos--;
                }
                if (pos < MAX_SCORES) {
                    table[pos].len = 15;
                    memcpy(table[pos].name, clean_name, 15);
                    table[pos].score = (short)final_score;
                    if (count < MAX_SCORES) count++;
                }
                save_high_scores_table(table, count);
            }
        }
        clear_key_buffer();
    }

show_table:
    show_high_scores_table(table, final_score, count, pos);
}
