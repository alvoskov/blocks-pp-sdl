The restored data structure during the LLM-assisted decompilation:

```c
typedef struct {
    unsigned char num_blocks;       ///< +00h: Number of blocks in the pieces
    Point blocks[MAX_BLOCKS];       ///< +01h..+0Ah: Offsets of each block (5 x 2 bytes)
    unsigned char ch;               ///< +0Bh: Used character (usually ch_block / ch_shade_med)
    unsigned char attr;             ///< +0Ch: Text mode color attribute (as in DOS)
    unsigned short stat_count;      ///< +0Dh..+0Eh: Spawned figures counter
    unsigned char score_bonus;      ///< +0Fh: Basic score bonus for figure dropped
    unsigned char weight;           ///< +10h: Weight proportional to piece spawn probablity (sum 42???)
    unsigned char redraw_radius;    ///< +11h: Redraw radius in text positions
} PieceDef;
```

The core of finitialization subroutine is situated in `seg_a:10BE` of
the original `new_game.exe`. It works with the array of structures preinitialized
to zeros, ch_block for the `ch` fields and `redraw_radius` set to 2.

Note: LLMs (and humans too) can hallucinate heavily during the decompilation
of the figures data block, especially with scores and weights. Errors in these
fields are harder to detect by the game behaviour. To prevent these issues two
thing were made:

1. The disasembled listing was reexamined manually
2. The original `new_game.exe` was played three times, and the "statistics"
   table was logged. Then chi squared test was applied.

```asm
; ---------------------------------------------------
; 1. Monomino (gray)
mov	byte ptr seg_e:118E,1 ; Number of blocks
mov	byte ptr seg_e:119A,7 ; Color 
mov	byte ptr seg_e:119D,5 ; Score bonus
mov	byte ptr seg_e:119E,1 ; Weight
; ---------------------------------------------------
; 2. Domino (white)
mov	byte ptr seg_e:11A0,2   ; Number of blocks
mov	byte ptr seg_e:11A3,1   ; | Pieces data
mov	byte ptr seg_e:11AC,0Fh ; Color
mov	byte ptr seg_e:11AF,6   ; Score bonus
mov	byte ptr seg_e:11B0,2   ; Weight
; -----------------------------------------------------
; 3. Tromino I (green)
mov	byte ptr seg_e:11B2,3  ; Number of blocks
mov	byte ptr seg_e:11B5,1  ; | Pieces data
mov	byte ptr seg_e:11B7,-1 ; |
mov	byte ptr seg_e:11BE,2  ; Color
mov	byte ptr seg_e:11C1,7  ; Score bonus
mov	byte ptr seg_e:11C2,3  ; Weight
; ----------------------------------------------------
; 4. Tromino L (light blue)
mov	byte ptr seg_e:11C4,3  ; Number of blocks
mov	byte ptr seg_e:11C7,1  ; | Pieces data
mov	byte ptr seg_e:11CA,1  ; |
mov	byte ptr seg_e:11D0,9  ; Color
mov	byte ptr seg_e:11D3,7  ; | Score bonus
mov	byte ptr seg_e:11D4,3  ; | Weight
; ----------------------------------------------------
; 5. Tetromino I, stick (light red)
mov	byte ptr seg_e:11D6,4   ; Number of blocks
mov	byte ptr seg_e:11D9,-1  ; | Pieces data
mov	byte ptr seg_e:11DB,1   ; |
mov	byte ptr seg_e:11DD,2   ; |
mov	byte ptr seg_e:11E2,0Ch ; Color
mov	byte ptr seg_e:11E5,8   ; Score bonus
mov	byte ptr seg_e:11E6,4   ; Weight
mov	byte ptr seg_e:11E7,3   ; Redraw radius (!)
; ----------------------------------------------------
; 6. Tetromino O, square (cyan)
mov	byte ptr seg_e:11E8,4   ; Number of blocks
mov	byte ptr seg_e:11EB,1   ; | Pieces data
mov	byte ptr seg_e:11EE,1   ; |
mov	byte ptr seg_e:11EF,1   ; |
mov	byte ptr seg_e:11F0,1   ; |
mov	byte ptr seg_e:11F4,3   ; Color
mov	byte ptr seg_e:11F7,8   ; Score bonus
mov	byte ptr seg_e:11F8,4   ; Weight
------------------------------------------------------
; 7. Tetromino T (light magenta)
mov	byte ptr seg_e:11FA,4   ; Number of pieces
mov	byte ptr seg_e:11FD,-1  ; | Pieces data
mov	byte ptr seg_e:11FF,1   ; |
mov	byte ptr seg_e:1202,1   ;
mov	byte ptr seg_e:1206,0Dh ; Color
mov	byte ptr seg_e:1209,8   ; Score bonus
mov	byte ptr seg_e:120A,4   ; Weight
------------------------------------------------------
; 8. Tetromino L (green / light red dithering)
mov	byte ptr seg_e:120C,4   ; Number of pieces
mov	byte ptr seg_e:120F,-1  ; | Pieces data
mov	byte ptr seg_e:1211,1   ; |
mov	byte ptr seg_e:1213,1   ; |
mov	byte ptr seg_e:1214,1   ; |
mov	al,data_69
mov	seg_e:1217,al           ; Symbol
mov	byte ptr seg_e:1218,2Ch ; Color
mov	byte ptr seg_e:121B,8   ; Score bonus
mov	byte ptr seg_e:121C,4   ; Weight
; -------------------------------------------------------
; 9. Tetromino J (black/light cyan dithering)
mov	byte ptr seg_e:121E,4    ; Number of pieces
mov	byte ptr seg_e:1221,-1   ; | Pieces data
mov	byte ptr seg_e:1223,1    ; |
mov	byte ptr seg_e:1225,1    ; |
mov	byte ptr seg_e:1226,-1   ; |
mov	al,data_69
mov	seg_e:1229,al            ; Symbol
mov	byte ptr seg_e:122A,0Bh  ; Color
mov	byte ptr seg_e:122D,8    ; Score bonus
mov	byte ptr seg_e:122E,4    ; Weight
; --------------------------------------------------------
; 10. Tetromino Z (yellow)
mov	byte ptr seg_e:1230,4   ; Number of pieces
mov	byte ptr seg_e:1233,-1  ; | Pieces data
mov	byte ptr seg_e:1236,1   ; |
mov	byte ptr seg_e:1237,1   ; |
mov	byte ptr seg_e:1238,1   ; |
mov	byte ptr seg_e:123C,0Eh ; Color
mov	byte ptr seg_e:123F,8   ; Score bonus
mov	byte ptr seg_e:1240,4   ; Weight
; ---------------------------------------------------------
; 11. Tetromino S (blue/light green dithering
mov	byte ptr seg_e:1242,4   ; Number of pieces
mov	byte ptr seg_e:1245,-1  ; | Pieces data
mov	byte ptr seg_e:1248,-1  ; |
mov	byte ptr seg_e:1249,1   ; |
mov	byte ptr seg_e:124A,-1  ; |
mov	al,data_69
mov	seg_e:124D,al           ; Char
mov	byte ptr seg_e:124E,1Ah ; Color
mov	byte ptr seg_e:1251,8   ; Score bonus
mov	byte ptr seg_e:1252,4   ; Weight
-----------------------------------------------------------
-- 12. Pentomino X (red / light blue dithering)
mov	byte ptr seg_e:1254,5   ; Number of pieces
mov	byte ptr seg_e:1257,-1  ; | Pieces data
mov	byte ptr seg_e:1259,1   ; |
mov	byte ptr seg_e:125C,-1  ; |
mov	byte ptr seg_e:125E,1   ; |
mov	al,data_69
mov	seg_e:125F,al           ; Char
mov	byte ptr seg_e:1260,49h ; Color
mov	byte ptr seg_e:1263,14h ; Score bonus
mov	byte ptr seg_e:1264,1   ; Weight
```
