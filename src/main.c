//***************************************************************
// File: main.c
// Description:
//   Program entry point for 2048 terminal game.
// Notes:
//   - Uses line-based input for portability
//   - Persists best score in highscore.dat
//***************************************************************

#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include "game.h"
#include "io.h"

// Function: key_to_move
// Parameters:
//   char k - input key
//   Move* out - output move direction
// Output:
//   Returns true if key maps to a move, false otherwise.
// Notes:
//   - Accepts both lower and uppercase WASD
static bool key_to_move(char k, Move* out) {
    switch (k) {
        case 'w': case 'W': *out = MOVE_UP; return true;
        case 'a': case 'A': *out = MOVE_LEFT; return true;
        case 's': case 'S': *out = MOVE_DOWN; return true;
        case 'd': case 'D': *out = MOVE_RIGHT; return true;
        default: return false;
    }
}

// Function: main
// Parameters:
//   None
// Output:
//   Returns 0 on normal exit.
// Notes:
//   - Commands: wasd move, p save, l load, r restart, n new, q quit
int main(void) {
    const char* SAVE_PATH = "save.dat";
    const char* BEST_PATH = "highscore.dat";

    int best = 0;
    (void)io_load_best(BEST_PATH, &best);

    Game g;
    game_init(&g, (uint64_t)time(NULL), best);
    game_new(&g);

    while (g.running) {
        io_draw(&g.board, g.score, g.best);

        if (g.won) {
            printf("You reached 2048! (keep playing or restart)\n");
        }
        if (game_over(&g)) {
            printf("Game over! Press r to restart, l to load, or q to quit.\n");
        }

        printf("Command: ");
        char k = io_read_key();

        if (k == 'q' || k == 'Q') {
            g.running = false;
        } else if (k == 'n' || k == 'N') {
            game_new(&g);
        } else if (k == 'r' || k == 'R') {
            game_new(&g);
        } else if (k == 'p' || k == 'P') {
            SaveState s = { .board = g.board, .score = g.score, .best = g.best };
            if (io_save(SAVE_PATH, &s)) printf("Saved to %s\n", SAVE_PATH);
            else printf("Save failed.\n");
        } else if (k == 'l' || k == 'L') {
            SaveState s;
            if (io_load(SAVE_PATH, &s)) {
                g.board = s.board;
                g.score = s.score;
                g.best  = s.best;
                printf("Loaded from %s\n", SAVE_PATH);
            } else {
                printf("Load failed.\n");
            }
        } else {
            Move m;
            if (key_to_move(k, &m)) {
                (void)game_step(&g, m);
            }
        }

        if (g.best > best) {
            best = g.best;
            (void)io_save_best(BEST_PATH, best);
        }
    }

    printf("Bye!\n");
    return 0;
}
