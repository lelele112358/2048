//***************************************************************
// File: board.c
// Description:
//   Implements movement and merge rules for the 2048 board.
// Notes:
//   - Implements compress -> merge -> compress per line
//***************************************************************

#include "board.h"
#include <string.h>

// Function: slide_and_merge_line
// Parameters:
//   uint16_t line[BOARD_SIZE] - line to modify in place
//   int* gained - output: total gained score from merges
// Output:
//   Returns true if line changed, false otherwise.
// Notes:
//   - Each tile merges at most once per move
static bool slide_and_merge_line(uint16_t line[BOARD_SIZE], int* gained) {
    uint16_t tmp[BOARD_SIZE] = {0};
    int t = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        if (line[i] != 0) tmp[t++] = line[i];
    }

    uint16_t out[BOARD_SIZE] = {0};
    int o = 0;

    for (int i = 0; i < BOARD_SIZE; ) {
        if (i + 1 < BOARD_SIZE && tmp[i] != 0 && tmp[i] == tmp[i + 1]) {
            out[o] = (uint16_t)(tmp[i] * 2);
            *gained += out[o];
            i += 2;
        } else {
            out[o] = tmp[i];
            i += 1;
        }
        o++;
        if (o >= BOARD_SIZE) break;
    }

    bool changed = memcmp(line, out, sizeof(out)) != 0;
    memcpy(line, out, sizeof(out));
    return changed;
}

// Function: board_init
// Parameters:
//   Board* b - board to initialize
// Output:
//   Clears the board to all zeros.
// Notes:
//   - Resets all tiles to empty
void board_init(Board* b) {
    memset(b, 0, sizeof(*b));
}

// Function: board_count_empty
// Parameters:
//   const Board* b - board to scan
// Output:
//   Returns number of empty cells.
// Notes:
//   - Empty cell means value is 0
int board_count_empty(const Board* b) {
    int cnt = 0;
    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            if (b->cell[r][c] == 0) cnt++;
    return cnt;
}

// Function: board_get_empty_positions
// Parameters:
//   const Board* b - board to scan
//   int* out_count - output count of empty cells
//   int out_r[] - output rows
//   int out_c[] - output cols
// Output:
//   Writes all empty positions to out_r/out_c and count to out_count.
// Notes:
//   - out_r/out_c must hold up to BOARD_SIZE*BOARD_SIZE entries
void board_get_empty_positions(const Board* b, int* out_count, int out_r[], int out_c[]) {
    int k = 0;
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (b->cell[r][c] == 0) {
                out_r[k] = r;
                out_c[k] = c;
                k++;
            }
        }
    }
    *out_count = k;
}

// Function: board_has_2048
// Parameters:
//   const Board* b - board to scan
// Output:
//   Returns true if any cell equals 2048.
// Notes:
//   - Used to detect "win" state
bool board_has_2048(const Board* b) {
    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            if (b->cell[r][c] == 2048) return true;
    return false;
}

// Function: board_can_move
// Parameters:
//   const Board* b - board to check
// Output:
//   Returns true if at least one move is possible.
// Notes:
//   - True if any empty cell exists or any adjacent equal tiles exist
bool board_can_move(const Board* b) {
    if (board_count_empty(b) > 0) return true;

    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            uint16_t v = b->cell[r][c];
            if (r + 1 < BOARD_SIZE && b->cell[r + 1][c] == v) return true;
            if (c + 1 < BOARD_SIZE && b->cell[r][c + 1] == v) return true;
        }
    }
    return false;
}

// Function: get_line
// Parameters:
//   const Board* b - source board
//   Move m - move direction
//   int index - which row/col to extract
//   uint16_t out[BOARD_SIZE] - output line
// Output:
//   Writes the selected line into out.
// Notes:
//   - For RIGHT/DOWN, line is reversed to reuse left-merge logic
static void get_line(const Board* b, Move m, int index, uint16_t out[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        switch (m) {
            case MOVE_LEFT:  out[i] = b->cell[index][i]; break;
            case MOVE_RIGHT: out[i] = b->cell[index][BOARD_SIZE - 1 - i]; break;
            case MOVE_UP:    out[i] = b->cell[i][index]; break;
            case MOVE_DOWN:  out[i] = b->cell[BOARD_SIZE - 1 - i][index]; break;
        }
    }
}

// Function: set_line
// Parameters:
//   Board* b - board to modify
//   Move m - move direction
//   int index - which row/col to write
//   const uint16_t in[BOARD_SIZE] - input line
// Output:
//   Writes the line back into the board.
// Notes:
//   - For RIGHT/DOWN, writes back reversed
static void set_line(Board* b, Move m, int index, const uint16_t in[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        switch (m) {
            case MOVE_LEFT:  b->cell[index][i] = in[i]; break;
            case MOVE_RIGHT: b->cell[index][BOARD_SIZE - 1 - i] = in[i]; break;
            case MOVE_UP:    b->cell[i][index] = in[i]; break;
            case MOVE_DOWN:  b->cell[BOARD_SIZE - 1 - i][index] = in[i]; break;
        }
    }
}

// Function: board_move
// Parameters:
//   Board* b - board to modify
//   Move m - move direction
//   int* gained_score - output gained score (can be NULL)
// Output:
//   Returns true if board changed, false otherwise.
// Notes:
//   - Processes each row/col as a line
//   - Merges update gained_score
bool board_move(Board* b, Move m, int* gained_score) {
    bool changed_any = false;
    int gained = 0;

    for (int idx = 0; idx < BOARD_SIZE; idx++) {
        uint16_t line[BOARD_SIZE];
        get_line(b, m, idx, line);

        bool changed = slide_and_merge_line(line, &gained);
        if (changed) {
            set_line(b, m, idx, line);
            changed_any = true;
        }
    }

    if (gained_score) *gained_score = gained;
    return changed_any;
}
