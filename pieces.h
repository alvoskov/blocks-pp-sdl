/**
 * @file pieces.h
 * @brief BLOCKS++ (new_game.exe) engine remake in C99: pieces definitions
 * and related constants and data structures.
 * @copyright The code was written by A.L. Voskov by means of reconstruction
 * of game logic from the disassembled new_game.exe.
 *
 * Distributed under The Unlicense license.
 *
 * The original game was developed by Radoslav Getov in 1988.
 */
#ifndef PIECES_H_
#define PIECES_H_

#define NUM_PIECES      12
#define MAX_BLOCKS      5

/**
 * @brief Piece block relative coordinates.
 */
typedef struct {
    signed char dx;
    signed char dy;
} Point;

/**
 * @brief Predefined information about the TETRIS++ piece like shape, color,
 * spawn probability, scoring.
 */
typedef struct {
    unsigned char num_blocks;    ///< Number of blocks in the pieces
    unsigned char ch;            ///< Used symbol (usually ch_block / ch_shade_med)
    unsigned char redraw_radius; ///< Redraw radius in text positions
    unsigned char attr;          ///< Text mode color attribute (as in DOS)
    unsigned char score_bonus;   ///< Basic score bonus for figure dropped
    unsigned char weight;        ///< Weight proportional to piece spawn probablity
    Point blocks[MAX_BLOCKS];    ///< Offsets of each block
} PieceDef;

/**
 * @brief Dynamically changed information about pieces: statistics and
 * weighted piece table used for spawning.
 */
typedef struct {
    unsigned short stat_count[NUM_PIECES]; ///< Number of pieces spawned
    unsigned char piece_bag[256]; ///< Weighted piece table
    int piece_bag_size; ///< Actual number of elements in the piece bag
} PiecesState;

/**
 * @brief The predefined pieces used by TETRIS++.
 */
extern const PieceDef pieces[NUM_PIECES];


#endif /* pieces.h */
