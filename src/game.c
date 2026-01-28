//***************************************************************
// File: game.c
// Description:
//   Implements high-level 2048 game operations.
// Notes:
//   - Spawns tiles, updates score, tracks win state
//***************************************************************

#include "game.h"
#include <time.h>

// Function: default_seed
// Parameters:
//   None
// Output:
//   Returns a time-based seed.
// Notes:
//   - Used when caller passes seed=0
static uint64_t default_seed(void) {
    return (uint64_t)time(NULL) ^ 0xA5A5A5A5A5A5A5A5ULL;
}

// Function: game_init
// Parameters:
//   Game* g - game instance to init
//   uint64_t seed - RNG seed
//   int best - initial best score
// Output:
//   Initializes game state (but does not spawn start tiles).
// Notes:
//   - Call game_new to start a new game board
void game_init(Game* g, uint64_t seed, int best) {
    board_init(&g->board);
    rng_seed(&g->rng, seed ? seed : default_seed());
    g->score = 0;
    g->best = best;
    g->running = true;
    g->won = false;
}

// Function: game_spawn_tile
// Parameters:
//   Game* g - game instance
// Output:
//   Returns true if a tile was spawned, false otherwise.
// Notes:
//   - 90%: spawn 2
//   - 10%: spawn 4
bool game_spawn_tile(Game* g) {
    int empty = board_count_empty(&g->board);
    if (empty <= 0) return false;

    int rs[BOARD_SIZE * BOARD_SIZE], cs[BOARD_SIZE * BOARD_SIZE], cnt = 0;
    board_get_empty_positions(&g->board, &cnt, rs, cs);

    int pick = rng_range(&g->rng, 0, cnt - 1);
    int roll = rng_range(&g->rng, 1, 10);

    g->board.cell[rs[pick]][cs[pick]] = (roll == 10) ? 4 : 2;
    return true;
}

// Function: game_new
// Parameters:
//   Game* g - game to reset
// Output:
//   Creates a new game: clears board, score, and spawns two tiles.
// Notes:
//   - Clears win flag
void game_new(Game* g) {
    board_init(&g->board);
    g->score = 0;
    g->won = false;
    game_spawn_tile(g);
    game_spawn_tile(g);
}

// Function: game_step
// Parameters:
//   Game* g - game instance
//   Move m - move direction
// Output:
//   Returns true if board changed, false otherwise.
// Notes:
//   - If changed, updates score & best, checks win, then spawns a tile
bool game_step(Game* g, Move m) {
    int gained = 0;
    bool moved = board_move(&g->board, m, &gained);
    if (!moved) return false;

    g->score += gained;
    if (g->score > g->best) g->best = g->score;

    if (!g->won && board_has_2048(&g->board)) {
        g->won = true;
    }

    game_spawn_tile(g);
    return true;
}

// Function: game_over
// Parameters:
//   const Game* g - game instance
// Output:
//   Returns true if no moves remain.
// Notes:
//   - Delegates to board_can_move
bool game_over(const Game* g) {
    return !board_can_move(&g->board);
}
