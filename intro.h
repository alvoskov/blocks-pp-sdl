/**
 * @file intro.h
 * @brief BLOCKS++ (new_game.exe) engine remake in C99: game intro
 * and high scores table.
 * @copyright The code was written by A.L. Voskov by means of reconstruction
 * of game logic from the disassembled new_game.exe.
 *
 * Distributed under The Unlicense license.
 *
 * The original game was developed by Radoslav Getov in 1988.
 */
#ifndef INTRO_H_
#define INTRO_H_
#include <stdint.h>

//#define ORIGINAL_INTRO

#ifndef ORIGINAL_INTRO
#define GAME_TITLE "BLOCKS++"
#else
#define GAME_TITLE "TETRIS++"
#endif

void show_intro_screen(void);
void handle_high_scores(unsigned short final_score);

#endif
