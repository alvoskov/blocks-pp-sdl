/**
 * @brief BLOCKS++ (new_game.exe) engine remake in C99: engine core.
 * @details Implementation of game engine core.
 * @copyright The code was written by A.L. Voskov by means of reconstruction
 * of game logic from the disassembled new_game.exe.
 *
 * Distributed under The Unlicense license.
 *
 * The original game was developed by Radoslav Getov in 1988.
 */
#include "runtime.h"
#include "video.h"
#include "intro.h"
#include "pieces.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
#ifdef _WIN32
#include <SDL2/SDL.h>
#endif

#define FIELD_W         10
#define FIELD_H         22
#define BUF_W           14
#define BUF_H           24

typedef struct {
    unsigned char ch;
    unsigned char attr;
} Cell;

typedef enum {
    CMD_UNKNOWN      = 0,
    CMD_LEFT         = 1, ///< Left (Num7 / Home)
    CMD_RIGHT        = 2, ///< Right (Num9 / PgUp)
    CMD_ROTATE_CW    = 3, ///< Rotate CW (Num8 / Up)
    CMD_ROTATE_CCW   = 4, ///< Rotate CCW (Num0 / Ins)
    CMD_HARD_DROP    = 5, ///< Hard Drop (Space)
    CMD_LEVEL_INC    = 6, ///< Level + (Num6 / Right)
    CMD_LEVEL_DEC    = 7, ///< Level - (Num2 / Down)
    CMD_TOGGLE_SOUND = 8, ///< Toggle Sound (Num1 / End)
    CMD_QUIT         = 9, ///< Quit (Esc)
    CMD_PAUSE        = 10 ///< Pause (S / s)
} Command;

/////////////////////////////
///// Global game state /////
/////////////////////////////

static Cell field_base[BUF_H][BUF_W];   ///< Empty playfield with borders
static Cell field_static[BUF_H][BUF_W]; ///< Locked blocks
static Cell field_screen[BUF_H][BUF_W]; ///< Current frame with active piece

static PiecesState pieces_state;
static PieceDef cur_piece;  ///< Active piece
static PieceDef next_piece; ///< Next piece

static signed char cur_x = 5;
static signed char cur_y = 21;
static unsigned char piece_landed = 0;
static unsigned char game_level = 5;
static unsigned short lines_cleared = 0;
static unsigned short pieces_spawned = 0;
static unsigned short game_score = 0;
static unsigned short drop_delay_ms = 200;

#define TO_UCHAR(x) ((unsigned char)(unsigned int) x))


static void init_pieces(void)
{
    for (int i = 0; i < NUM_PIECES; i++) {
        pieces_state.stat_count[i] = 0;
    }

    pieces_state.piece_bag_size = 0;
    for (int i = 0; i < NUM_PIECES; i++) {
        for (int j = 0; j < pieces[i].weight; j++) {
            pieces_state.piece_bag[pieces_state.piece_bag_size++] = (unsigned char)i;
        }
    }
}

/////////////////////////////////////////////
///// Playfield rendering and collision /////
/////////////////////////////////////////////

static int is_cell_empty(unsigned char attr)
{
    return (attr == 0x00 || attr == 0x08);
}

static void init_playfield(void)
{
    for (int y = 0; y < BUF_H - 1; y++) {
        for (int x = 0; x < BUF_W - 2; x++) {
            field_base[y][x].ch = ch_vert;
            field_base[y][x].attr = 0x3F;
        }
    }

    for (int x = 0; x < BUF_W - 2; x++) {
        field_base[0][x].ch = ch_horiz;
        field_base[0][x].attr = 0x3F;
        field_base[BUF_H - 1][x].ch = ' ';
        field_base[BUF_H - 1][x].attr = 0x00;
    }
    field_base[0][0].ch = ch_corner_bl;
    field_base[0][BUF_W - 3].ch = ch_corner_br;

    for (int y = 1; y < BUF_H - 1; y++) {
        for (int x = 1; x < BUF_W - 3; x++) {
            field_base[y][x].ch = ch_shade_lt;
            field_base[y][x].attr = (x & 1) ? 0x00 : 0x08;
        }
    }

    memcpy(field_static, field_base, sizeof(field_base));
    memcpy(field_screen, field_base, sizeof(field_base));
}

static void draw_full_playfield(void)
{
    for (int y = 0; y < BUF_H; y++) {
        for (int x = 0; x <= BUF_W - 2; x++) {
            video_put_cell(x + 17, 24 - y,
                           field_screen[y][x].ch,
                           field_screen[y][x].attr);
        }
    }
    video_refresh();
}

static void stamp_piece_to_screen(void)
{
    for (int i = 0; i < cur_piece.num_blocks; i++) {
        const int px = cur_x + cur_piece.blocks[i].dx;
        const int py = cur_y + cur_piece.blocks[i].dy;
        if (px >= 0 && px < BUF_W && py >= 0 && py < BUF_H) {
            field_screen[py][px].ch = cur_piece.ch;
            field_screen[py][px].attr = cur_piece.attr;
        }
    }
    video_refresh();
}

static void redraw_piece_area(void)
{
    const int r = cur_piece.num_blocks;
    const int y_min = (cur_y - r < 1) ? 1 : cur_y - r;
    const int y_max = (cur_y + r > 22) ? 22 : cur_y + r;
    const int x_min = (cur_x - r < 1) ? 1 : cur_x - r;
    const int x_max = (cur_x + r > 10) ? 10 : cur_x + r;
    int x, y;

    for (y = y_min; y <= y_max; y++) {
        for (x = x_min; x <= x_max; x++) {
            video_put_cell(x + 17, 24 - y,
                           field_screen[y][x].ch,
                           field_screen[y][x].attr);
        }
    }
    video_refresh();
}

static int check_collision(void)
{
    for (int i = 0; i < cur_piece.num_blocks; i++) {
        const int px = cur_x + cur_piece.blocks[i].dx;
        const int py = cur_y + cur_piece.blocks[i].dy;
        if (px < 1 || px > FIELD_W || py < 1) {
            return 1;
        }
        if (py < BUF_H && !is_cell_empty(field_static[py][px].attr)) {
            return 1;
        }
    }
    return 0;
}

static void rotate_piece(int clockwise)
{
    for (int i = 1; i < cur_piece.num_blocks; i++) {
        if (clockwise) {
            signed char tmp = cur_piece.blocks[i].dx;
            cur_piece.blocks[i].dx = cur_piece.blocks[i].dy;
            cur_piece.blocks[i].dy = (signed char)(-tmp);
        } else {
            signed char tmp = cur_piece.blocks[i].dy;
            cur_piece.blocks[i].dy = cur_piece.blocks[i].dx;
            cur_piece.blocks[i].dx = (signed char)(-tmp);
        }
    }
}

////////////////////////////////////////////////
///// HUD, levels, scoring & line clearing /////
////////////////////////////////////////////////

static void update_hud(void)
{
    char buf[40];

    video_textcolor(0x0C);
    sprintf(buf, "Lines  %4u", lines_cleared);
    video_print_at(2, 1, buf);

    video_textcolor(0x0C);
    sprintf(buf, "Level  %4u", game_level);
    video_print_at(2, 3, buf);

    video_textcolor(0x0C);
    video_print_at(2, 5, "Score");
    sprintf(buf, "%5u", game_score);
    video_textcolor(0x0E);
    video_print_at(8, 5, buf);

    video_textcolor(0x0C);
    video_print_at(2, 9, "Statistics");

    for (int i = 0; i < NUM_PIECES; i++) {
        video_put_cell(2, 11 + i, pieces[i].ch, pieces[i].attr);
        video_put_cell(3, 11 + i, pieces[i].ch, pieces[i].attr);
        video_textcolor(pieces[i].attr & 0x0F);
        sprintf(buf, " : %3u", pieces_state.stat_count[i]);
        video_print_at(4, 11 + i, buf);
    }

    drop_delay_ms = (unsigned short)(5000 / (game_level * (game_level + 7)));
    video_refresh();
}


static void level_up(void)
{
    if (game_level < 9) {
        game_level++;
        if (get_sound_enabled()) {
            play_tone(1200, 100);
            play_tone(1800, 100);
        }
    }
    update_hud();
}


static void level_down(void)
{
    if (game_level > 1) {
        game_level--;
        if (get_sound_enabled()) {
            play_tone(1800, 100);
            play_tone(1200, 100);
        }
    }
    update_hud();
}


static void spawn_next_piece(void)
{
    clear_key_buffer();
    const unsigned char idx = pieces_state.piece_bag[tp_random((unsigned short)pieces_state.piece_bag_size)];
    next_piece = pieces[idx];
    cur_x = 5;
    cur_y = 21;
    pieces_spawned++;
    pieces_state.stat_count[idx]++;

    video_textcolor(pieces[idx].attr & 0x0F);
    {
        char buf[16];
        sprintf(buf, "%3u", pieces_state.stat_count[idx]);
        video_print_at(7, 11 + idx, buf);
    }

    if ((pieces_spawned % 80) == 0) {
        level_up();
    }
}


static int is_row_full(int y)
{
    for (int x = 1; x <= FIELD_W; x++) {
        if (is_cell_empty(field_static[y][x].attr)) return 0;
    }
    return 1;
}

static void clear_completed_lines(void)
{
    int cleared = 0, shift = 0;
    char buf[16];

    for (int y = FIELD_H; y >= 1; y--) {
        if (is_row_full(y)) {
            cleared++;
        }
    }
    if (cleared == 0) return;

    if (get_sound_enabled()) {
        for (int s = 1; s <= 6; s++) {
            play_tone((unsigned short)(s * 480), 10);
            play_tone(30, 20);
        }
    }

    for (int y = 1; y <= FIELD_H; y++) {
        while (y + shift <= FIELD_H && is_row_full(y + shift)) {
            shift++;
        }
        if (y + shift <= FIELD_H) {
            memcpy(field_static[y], field_static[y + shift], sizeof(field_static[y]));
        } else {
            memcpy(field_static[y], field_base[y], sizeof(field_base[y]));
        }
        for (int x = 1; x <= FIELD_W; x++) {
            video_put_cell(x + 17, 24 - y,
                           field_static[y][x].ch,
                           field_static[y][x].attr);
        }
    }

    lines_cleared = (unsigned short)(lines_cleared + cleared);
    video_textcolor(0x0E);
    sprintf(buf, "%4u", lines_cleared);
    video_print_at(9, 1, buf);
}

////////////////////////////////////
///// Input/output subroutines /////
////////////////////////////////////

/**
 * @brief Read the current command/action from keyboard
 */
static Command poll_command(void)
{
    KeyCode key;
    if (!read_key_nonblock(&key)) {
        return 0;
    }
    switch (KeyCode_to_uint(key)) {
        case '7': case TP_KEY_HOME:
        case '4': case TP_KEY_LEFT:  return CMD_LEFT;

        case '8': case TP_KEY_UP:
        case '5': case TP_KEY_NUM5:  return CMD_ROTATE_CCW;

        case '9': case TP_KEY_PGUP:
        case '6': case TP_KEY_RIGHT: return CMD_RIGHT;

        case '0': case TP_KEY_INS:   return CMD_ROTATE_CW;
        case TP_KEY_SPACE:           return CMD_HARD_DROP;
        case '3': case TP_KEY_PGDN:  return CMD_LEVEL_INC;
        case '2': case TP_KEY_DOWN:  return CMD_LEVEL_DEC;
        case '1': case TP_KEY_END:   return CMD_TOGGLE_SOUND;
        case TP_KEY_ESC:             return CMD_QUIT;
        case 's': case 'S':
            while (!read_key_nonblock(&key)) {
                tp_delay(10);
            }
            return CMD_PAUSE;
        default:
            return CMD_PAUSE;
    }
}

static void select_game_level(void)
{
    char input[16];
    int lvl = 5;

    for (;;) {
        video_set_mode(MODE_CO40);
        video_textattr(0x0F);
        video_clrscr();
        video_textcolor(0x0F);
#ifndef ORIGINAL_INTRO
        video_print_at(1, 2, "------------  BLOCKS ++  ------------");
#else
        video_print_at(1, 2, "------------  TETRIS ++  ------------");
#endif
        video_print_at(1, 6, "Enter game level (1..9) [5]: ");
        video_show_cursor();
        video_gotoxy(30, 6);
        video_refresh();

        if (tp_get_string(input, sizeof(input)) != NULL) {
            input[strcspn(input, "\r\n")] = '\0';
            if (input[0] == '\0') {
                lvl = 5;
                break;
            }
            lvl = atoi(input);
            if (lvl >= 1 && lvl <= 9) {
                break;
            }
        }
    }
    game_level = (unsigned char)lvl;
    clear_key_buffer();
}


static Command poll_command_with_wait(void)
{
    Command cmd;
    const unsigned long long wait_ms = tp_timer_ms() + drop_delay_ms + 10;
    do {
        cmd = poll_command();
        tp_delay(2);
    } while (tp_timer_ms() < wait_ms && cmd == CMD_UNKNOWN);
    return cmd;
}

//////////////////////////
///// Main game loop /////
//////////////////////////

/**
 * @brief Main game loop, works in the 40x25 text mode
 */
static void play_session(void)
{
    PieceDef saved_piece;
    signed char saved_x, saved_y;

    tp_randomize();

    video_set_mode(MODE_CO40);
    video_hide_cursor();
    video_textcolor(0x0F);
    video_clrscr();

    lines_cleared = 0;
    game_score = 0;
    pieces_spawned = 0;

    spawn_next_piece();
    init_playfield();
    draw_full_playfield();
    update_hud();

    for (;;) {
        cur_piece = next_piece;
        spawn_next_piece();

        if (check_collision()) {
            stamp_piece_to_screen();
            redraw_piece_area();
            break;
        }

        stamp_piece_to_screen();
        redraw_piece_area();
        tp_delay(70);
        piece_landed = 0;

        while (!piece_landed) {
            const Command cmd = poll_command_with_wait();
            saved_piece = cur_piece;
            saved_x = cur_x;
            saved_y = cur_y;
            switch (cmd) {
                case CMD_LEFT:       cur_x--; break;
                case CMD_RIGHT:      cur_x++; break;
                case CMD_ROTATE_CW:  rotate_piece(1); break;
                case CMD_ROTATE_CCW: rotate_piece(0); break;
                case CMD_HARD_DROP:
                    memcpy(field_screen, field_static, sizeof(field_static));
                    redraw_piece_area();
                    game_score += (unsigned short)(
                        (((unsigned short)cur_piece.score_bonus * game_level * (game_level + 2)) >> 3) * 24
                        / (cur_y + 15)
                    );
                    while (!check_collision()) {
                        cur_y--;
                    }
                    cur_y++;
                    piece_landed = 1;
                    break;
                case CMD_LEVEL_INC: level_up(); break;
                case CMD_LEVEL_DEC: level_down(); break;
                case CMD_TOGGLE_SOUND: set_sound_enabled(!get_sound_enabled()); break;
                case CMD_QUIT: goto game_over;
                case CMD_UNKNOWN: cur_y--; break;
                case CMD_PAUSE: play_tone(2000, 100); break;
            }

            if (cmd != CMD_HARD_DROP) {
                if (check_collision()) {
                    cur_piece = saved_piece;
                    cur_x = saved_x;
                    cur_y = saved_y;
                    piece_landed = (cmd == CMD_UNKNOWN) ? 1 : 0;
                    if (!piece_landed) {
                        play_tone(3000, 6);
                    }
                } else {
                    memcpy(field_screen, field_static, sizeof(field_static));
                    stamp_piece_to_screen();
                }
            } else {
                memcpy(field_screen, field_static, sizeof(field_static));
                stamp_piece_to_screen();
            }
            redraw_piece_area();
        }

        game_score += (unsigned short)(
            ((unsigned short)cur_piece.score_bonus * game_level * (game_level + 2)) >> 3
        );
        video_textcolor(0x0E);
        {
            char buf[16];
            sprintf(buf, "%5u", game_score);
            video_print_at(8, 5, buf);
        }

        memcpy(field_static, field_screen, sizeof(field_screen));
        clear_completed_lines();

        if (piece_landed && cur_y >= 21) {
            break;
        }
    }

game_over:
    video_textcolor(0x8E);
    video_print_at(1, 24, "  Game Over  ");
    video_delay(800);
    clear_key_buffer();
}


static int ask_play_again(void)
{
    KeyCode code;
    clear_key_buffer();

    while (!read_key_nonblock(&code)) {
        video_delay(32);
    }
    return (code.ascii != 0x1B);
}

/////////////////////////////////////////////////////////

/**
 * @brief Program entry point.
 */
int main(int argc, char **argv)
{
    VideoOptions vopts = {
        .title = "BLOCKS++",
        .mode = MODE_CO80,
        .full_screen = true,
        .scale = 2
    };
    (void)argc;
    (void)argv;

    if (argc > 1) {
        vopts.full_screen = false;
    }

    video_init(&vopts);
    tp_randomize();
    show_intro_screen();

    do {
        init_pieces();
        select_game_level();
        play_session();
        handle_high_scores(game_score);
    } while (ask_play_again());

    video_set_mode(MODE_CO80);
    video_show_cursor();
    video_refresh(); // Mainly for Emscripten
    video_close();
    return 0;
}
