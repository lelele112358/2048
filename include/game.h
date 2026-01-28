//***************************************************************
// File: game.h
// Description:
//   Declares Game state and high-level gameplay operations.
// Notes:
//   - Owns Board + RNG + score/best + win state
//***************************************************************

#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <stdint.h>
#include "board.h"
#include "rng.h"

typedef struct {
    Board board;
    Rng rng;
    int score;
    int best;
    bool running;
    bool won;
} Game;

// Function: game_init
// Parameters:
//   Game* g - game to initialize
//   uint64_t seed - RNG seed (0 allowed)
//   int best - initial best score
// Output:
//   Initializes internal state.
// Notes:
//   - Does not automatically start a new board; call game_new
void game_init(Game* g, uint64_t seed, int best);

// Function: game_new
// Parameters:
//   Game* g - game to reset
// Output:
//   Resets board and score and spawns two starting tiles.
// Notes:
//   - Clears win flag
void game_new(Game* g);

// Function: game_spawn_tile
// Parameters:
//   Game* g - game instance
// Output:
//   Returns true if a tile was spawned, false if board is full.
// Notes:
//   - 90% chance of 2, 10% chance of 4
bool game_spawn_tile(Game* g);

// Function: game_step
// Parameters:
//   Game* g - game instance
//   Move m - move direction
// Output:
//   Returns true if the move changed the board.
// Notes:
//   - If moved, updates score, updates best, checks win, then spawns a tile
bool game_step(Game* g, Move m);

// Function: game_over
// Parameters:
//   const Game* g - game instance
// Output:
//   Returns true if no moves remain.
// Notes:
//   - Uses board_can_move internally
bool game_over(const Game* g);

#endif
