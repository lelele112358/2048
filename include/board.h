//***************************************************************
// File: board.h
// Description:
//   Declares board representation and movement/merge logic.
// Notes:
//   - Stores tile values directly (0,2,4,...)
//   - Implements 2048 slide+merge rules
//***************************************************************

#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include <stdint.h>

#define BOARD_SIZE 4

typedef enum {
    MOVE_UP,
    MOVE_DOWN,
    MOVE_LEFT,
    MOVE_RIGHT
} Move;

typedef struct {
    uint16_t cell[BOARD_SIZE][BOARD_SIZE];
} Board;

// Function: board_init
// Parameters:
//   Board* b - board to initialize
// Output:
//   Sets all cells to 0.
// Notes:
//   - Safe to call any time to reset the board
void board_init(Board* b);

// Function: board_move
// Parameters:
//   Board* b - board to modify
//   Move m - move direction
//   int* gained_score - output pointer for score gained (can be NULL)
// Output:
//   Returns true if the board changed, false otherwise.
// Notes:
//   - Applies compress + merge + compress in the move direction
//   - Each tile can merge at most once per move
bool board_move(Board* b, Move m, int* gained_score);

// Function: board_can_move
// Parameters:
//   const Board* b - board to check
// Output:
//   Returns true if at least one move is possible.
// Notes:
//   - True if any empty cell exists or any adjacent equal tiles exist
bool board_can_move(const Board* b);

// Function: board_has_2048
// Parameters:
//   const Board* b - board to check
// Output:
//   Returns true if any cell is exactly 2048.
// Notes:
//   - Used to detect "win" condition
bool board_has_2048(const Board* b);

// Function: board_count_empty
// Parameters:
//   const Board* b - board to check
// Output:
//   Returns the number of empty cells (value 0).
// Notes:
//   - Used for spawning a new tile
int board_count_empty(const Board* b);

// Function: board_get_empty_positions
// Parameters:
//   const Board* b - board to scan
//   int* out_count - output: number of empties found
//   int out_r[] - output array of row indices
//   int out_c[] - output array of col indices
// Output:
//   Writes all empty cell positions into out_r/out_c.
// Notes:
//   - out_r/out_c must be sized at least BOARD_SIZE*BOARD_SIZE
void board_get_empty_positions(const Board* b, int* out_count, int out_r[], int out_c[]);

#endif
