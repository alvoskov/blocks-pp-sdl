#include "pieces.h"
#include "video.h"


const PieceDef pieces[NUM_PIECES] = {
    { // 1. Monomino (gray)
        .num_blocks = 1, .ch = ch_block, .redraw_radius = 2,
        .attr = 0x07, .score_bonus = 5, .weight = 2,
        .blocks = { {0, 0} }
    },
    { // 2. Domino (white)
        .num_blocks = 2, .ch = ch_block, .redraw_radius = 2,
        .attr = 0x0F, .score_bonus = 6, .weight = 3,
        .blocks = { {0, 0}, {0, 1}}
    },
    { // 3. Tromino I («елЄный, 0x02)
        .num_blocks = 3, .ch = ch_block, .redraw_radius = 2,
        .attr = 0x02, .score_bonus = 7, .weight = 3,
        .blocks = { {0, 0}, {0, 1}, {0, -1} }
    },    
    { // 4. Tromino L (light blue)
        .num_blocks  = 3, .ch = ch_block, .redraw_radius = 2,
        .attr = 0x09, .score_bonus = 7, .weight = 4,
        .blocks = { {0, 0}, {1, 0}, {0, 1} }
    },
    { // 5. Tetromino I, stick (light red)
        .num_blocks  = 4, .ch = ch_block, .redraw_radius = 2,
        .attr = 0x0C, .score_bonus = 8, .weight = 4,
        .blocks = { {0, 0}, {-1, 0}, {1, 0}, {2, 0} }
    },    
    { // 6. Tetromino O, square (cyan)
        .num_blocks = 4, .ch = ch_block, .redraw_radius = 2,
        .attr = 0x03, .score_bonus = 8, .weight = 4,
        .blocks = { {0, 0}, {1, 0}, {0, 1}, {1, 1} }
    },
    { // 7. Tetromino T (light magenta)
        .num_blocks = 4, .ch = ch_block, .redraw_radius = 2,
        .attr = 0x0D, .score_bonus = 8, .weight = 4,
        .blocks = { {0, 0}, {-1, 0}, {1, 0}, {0, 1} }
    },
    { // 8. Tetromino L (green / light red dithering)
        .num_blocks = 4, .ch = ch_shade_med, .redraw_radius = 2,
        .attr = 0x2C, .score_bonus = 8, .weight = 4,
        .blocks = { {0, 0}, {-1, 0}, {1, 0}, {1, 1} }
    },
    { // 9. Tetromino J (black/light cyan dithering)
        .num_blocks = 4, .ch = ch_shade_med, .redraw_radius = 2,
        .attr = 0x0B, .score_bonus = 8, .weight = 4,
        .blocks = { {0, 0}, {-1, 0}, {1, 0}, {-1, 1} }
    },
    { // 10. Tetromino Z (yellow)
        .num_blocks = 4, .ch = ch_block, .redraw_radius = 2,
        .attr = 0x0E, .score_bonus = 8, .weight = 4,
        .blocks = { {0, 0}, {-1, 1}, {0, 1}, {1, 0} }
    },
    { // 11. Tetromino S (blue/light green dithering
        .num_blocks = 4, .ch = ch_shade_med, .redraw_radius = 2,
        .attr = 0x1A, .score_bonus = 8, .weight = 5,
        .blocks = { {0, 0}, {-1, 0}, {0, 1}, {1, 1} }
    },
    { // 12. Pentomino X (red / light blue dithering)
        .num_blocks = 5, .ch = ch_shade_med, .redraw_radius = 2,
        .attr = 0x49, .score_bonus = 20, .weight = 1,
        .blocks = { {0, 0}, {-1, 0}, {1, 0}, {0, 1}, {0, -1}}
    }
};
