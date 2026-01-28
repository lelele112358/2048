//***************************************************************
// File: io.h
// Description:
//   Declares input/output helpers for terminal UI and save/load.
// Notes:
//   - Input is portable: reads a line then takes first non-space char
//   - Save is binary with a magic header
//***************************************************************

#ifndef IO_H
#define IO_H

#include <stdbool.h>
#include "board.h"

typedef struct {
    Board board;
    int score;
    int best;
} SaveState;

// Function: io_read_key
// Parameters:
//   None
// Output:
//   Returns a single command character (first non-whitespace char).
// Notes:
//   - User presses key then Enter (portable approach)
char io_read_key(void);

// Function: io_draw
// Parameters:
//   const Board* b - board to draw
//   int score - current score
//   int best - best score
// Output:
//   Prints the UI and board to standard output.
// Notes:
//   - Clears the screen each draw
void io_draw(const Board* b, int score, int best);

// Function: io_save
// Parameters:
//   const char* path - file path for save
//   const SaveState* s - state to store
// Output:
//   Returns true if save succeeded, false otherwise.
// Notes:
//   - Binary format with magic header
bool io_save(const char* path, const SaveState* s);

// Function: io_load
// Parameters:
//   const char* path - file path for save
//   SaveState* s - output state buffer
// Output:
//   Returns true if load succeeded, false otherwise.
// Notes:
//   - Verifies magic header
bool io_load(const char* path, SaveState* s);

// Function: io_load_best
// Parameters:
//   const char* path - file path
//   int* best - output best score
// Output:
//   Returns true if loaded, false otherwise.
// Notes:
//   - Simple binary int file
bool io_load_best(const char* path, int* best);

// Function: io_save_best
// Parameters:
//   const char* path - file path
//   int best - best score value
// Output:
//   Returns true if saved, false otherwise.
// Notes:
//   - Simple binary int file
bool io_save_best(const char* path, int best);

#endif
