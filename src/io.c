//***************************************************************
// File: io.c
// Description:
//   Implements terminal rendering and save/load logic.
// Notes:
//   - Input is line-based (portable)
//   - Board drawing uses ASCII grid
//***************************************************************

#include "io.h"
#include "util.h"
#include <stdio.h>
#include <string.h>

// Function: draw_border
// Parameters:
//   None
// Output:
//   Prints the border line for the board.
// Notes:
//   - Used internally by io_draw
static void draw_border(void) {
    printf("+------+------+------+------+ \n");
}

// Function: draw_cell
// Parameters:
//   uint16_t v - value to print
// Output:
//   Prints a single formatted cell.
// Notes:
//   - Prints '.' for empty cells
static void draw_cell(uint16_t v) {
    if (v == 0) printf("|%6s", ".");
    else        printf("|%6u", (unsigned)v);
}

// Function: io_draw
// Parameters:
//   const Board* b - board to render
//   int score - current score
//   int best - best score
// Output:
//   Prints UI and board to standard output.
// Notes:
//   - Clears screen each frame
void io_draw(const Board* b, int score, int best) {
    clear_screen();
    printf("2048 in C (WASD to move) | n=new | r=restart | p=save | l=load | q=quit\n");
    printf("Score: %d   Best: %d\n\n", score, best);

    draw_border();
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) draw_cell(b->cell[r][c]);
        printf("|\n");
        draw_border();
    }
    printf("\n");
}

// Function: io_read_key
// Parameters:
//   None
// Output:
//   Returns first non-whitespace character from input line.
// Notes:
//   - User presses key then Enter
//   - Returns '\0' on input failure
char io_read_key(void) {
    char buf[64];
    if (!fgets(buf, sizeof(buf), stdin)) return '\0';

    for (int i = 0; buf[i]; i++) {
        if (buf[i] != ' ' && buf[i] != '\n' && buf[i] != '\t' && buf[i] != '\r')
            return buf[i];
    }
    return '\n';
}

// Function: io_save
// Parameters:
//   const char* path - file path for save
//   const SaveState* s - state to save
// Output:
//   Returns true if successful, false otherwise.
// Notes:
//   - Writes a magic header then score/best/board
bool io_save(const char* path, const SaveState* s) {
    FILE* f = fopen(path, "wb");
    if (!f) return false;

    const uint32_t magic = 0x32303438u; // "2048"
    if (fwrite(&magic, sizeof(magic), 1, f) != 1) { fclose(f); return false; }
    if (fwrite(&s->score, sizeof(s->score), 1, f) != 1) { fclose(f); return false; }
    if (fwrite(&s->best, sizeof(s->best), 1, f) != 1) { fclose(f); return false; }
    if (fwrite(&s->board, sizeof(s->board), 1, f) != 1) { fclose(f); return false; }

    fclose(f);
    return true;
}

// Function: io_load
// Parameters:
//   const char* path - file path to load from
//   SaveState* s - output loaded state
// Output:
//   Returns true if successful, false otherwise.
// Notes:
//   - Validates magic header before reading fields
bool io_load(const char* path, SaveState* s) {
    FILE* f = fopen(path, "rb");
    if (!f) return false;

    uint32_t magic = 0;
    if (fread(&magic, sizeof(magic), 1, f) != 1) { fclose(f); return false; }
    if (magic != 0x32303438u) { fclose(f); return false; }

    if (fread(&s->score, sizeof(s->score), 1, f) != 1) { fclose(f); return false; }
    if (fread(&s->best, sizeof(s->best), 1, f) != 1) { fclose(f); return false; }
    if (fread(&s->board, sizeof(s->board), 1, f) != 1) { fclose(f); return false; }

    fclose(f);
    return true;
}

// Function: io_load_best
// Parameters:
//   const char* path - file path
//   int* best - output best score
// Output:
//   Returns true if loaded, false otherwise.
// Notes:
//   - If file doesn't exist, caller can treat best=0
bool io_load_best(const char* path, int* best) {
    FILE* f = fopen(path, "rb");
    if (!f) return false;

    int x = 0;
    bool ok = fread(&x, sizeof(x), 1, f) == 1;
    fclose(f);
    if (!ok) return false;

    *best = x;
    return true;
}

// Function: io_save_best
// Parameters:
//   const char* path - file path
//   int best - best score
// Output:
//   Returns true if saved, false otherwise.
// Notes:
//   - Writes a single int value
bool io_save_best(const char* path, int best) {
    FILE* f = fopen(path, "wb");
    if (!f) return false;

    bool ok = fwrite(&best, sizeof(best), 1, f) == 1;
    fclose(f);
    return ok;
}
