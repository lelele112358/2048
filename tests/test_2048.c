//***************************************************************
// File: test_2048.c
// Description:
//   Minimal unit tests for 2048 board movement/merge logic.
// Notes:
//   - No external framework required
//   - Run: `make test && ./test_2048`
//***************************************************************

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "board.h"

// Function: expect_true
// Parameters:
//   bool cond - condition to check
//   const char* msg - message to print on failure
// Output:
//   Returns true if cond is true, false otherwise.
// Notes:
//   - Prints a readable failure message
static bool expect_true(bool cond, const char* msg) {
    if (!cond) {
        printf("[FAIL] %s\n", msg);
        return false;
    }
    return true;
}

// Function: expect_int_eq
// Parameters:
//   int a - actual value
//   int b - expected value
//   const char* msg - message to print on failure
// Output:
//   Returns true if a == b, false otherwise.
// Notes:
//   - Prints both actual and expected values
static bool expect_int_eq(int a, int b, const char* msg) {
    if (a != b) {
        printf("[FAIL] %s (actual=%d expected=%d)\n", msg, a, b);
        return false;
    }
    return true;
}

// Function: expect_board_eq
// Parameters:
//   const Board* a - actual board
//   const Board* b - expected board
//   const char* msg - message to print on failure
// Output:
//   Returns true if boards match, false otherwise.
// Notes:
//   - Compares all cells
static bool expect_board_eq(const Board* a, const Board* b, const char* msg) {
    if (memcmp(a, b, sizeof(Board)) != 0) {
        printf("[FAIL] %s\n", msg);
        printf("  Actual:\n");
        for (int r = 0; r < BOARD_SIZE; r++) {
            printf("  ");
            for (int c = 0; c < BOARD_SIZE; c++) printf("%4u", a->cell[r][c]);
            printf("\n");
        }
        printf("  Expected:\n");
        for (int r = 0; r < BOARD_SIZE; r++) {
            printf("  ");
            for (int c = 0; c < BOARD_SIZE; c++) printf("%4u", b->cell[r][c]);
            printf("\n");
        }
        return false;
    }
    return true;
}

// Function: set_row
// Parameters:
//   Board* b - board to modify
//   int r - row index
//   uint16_t a,bv,c,d - four cell values
// Output:
//   Writes values into row r.
// Notes:
//   - Convenience helper for test readability
static void set_row(Board* b, int r, uint16_t a, uint16_t bv, uint16_t c, uint16_t d) {
    b->cell[r][0] = a;
    b->cell[r][1] = bv;
    b->cell[r][2] = c;
    b->cell[r][3] = d;
}

// Function: clear_board
// Parameters:
//   Board* b - board to clear
// Output:
//   Sets all cells to 0.
// Notes:
//   - Uses board_init
static void clear_board(Board* b) {
    board_init(b);
}

// Function: test_simple_merge_left
// Parameters:
//   None
// Output:
//   Returns true if test passes.
// Notes:
//   - Checks: [2 2 0 0] -> [4 0 0 0], gained=4
static bool test_simple_merge_left(void) {
    Board b; clear_board(&b);
    set_row(&b, 0, 2, 2, 0, 0);

    int gained = 0;
    bool moved = board_move(&b, MOVE_LEFT, &gained);

    Board exp; clear_board(&exp);
    set_row(&exp, 0, 4, 0, 0, 0);

    bool ok = true;
    ok &= expect_true(moved, "simple_merge_left: board should change");
    ok &= expect_int_eq(gained, 4, "simple_merge_left: gained score should be 4");
    ok &= expect_board_eq(&b, &exp, "simple_merge_left: board state mismatch");
    return ok;
}

// Function: test_no_double_merge
// Parameters:
//   None
// Output:
//   Returns true if test passes.
// Notes:
//   - Checks: [2 2 2 0] left -> [4 2 0 0] (not [8 0 0 0])
static bool test_no_double_merge(void) {
    Board b; clear_board(&b);
    set_row(&b, 0, 2, 2, 2, 0);

    int gained = 0;
    bool moved = board_move(&b, MOVE_LEFT, &gained);

    Board exp; clear_board(&exp);
    set_row(&exp, 0, 4, 2, 0, 0);

    bool ok = true;
    ok &= expect_true(moved, "no_double_merge: board should change");
    ok &= expect_int_eq(gained, 4, "no_double_merge: gained should be 4");
    ok &= expect_board_eq(&b, &exp, "no_double_merge: board state mismatch");
    return ok;
}

// Function: test_merge_chain
// Parameters:
//   None
// Output:
//   Returns true if test passes.
// Notes:
//   - Checks: [2 2 4 4] left -> [4 8 0 0], gained=12
static bool test_merge_chain(void) {
    Board b; clear_board(&b);
    set_row(&b, 0, 2, 2, 4, 4);

    int gained = 0;
    bool moved = board_move(&b, MOVE_LEFT, &gained);

    Board exp; clear_board(&exp);
    set_row(&exp, 0, 4, 8, 0, 0);

    bool ok = true;
    ok &= expect_true(moved, "merge_chain: board should change");
    ok &= expect_int_eq(gained, 12, "merge_chain: gained should be 12");
    ok &= expect_board_eq(&b, &exp, "merge_chain: board state mismatch");
    return ok;
}

// Function: test_move_right_reversal
// Parameters:
//   None
// Output:
//   Returns true if test passes.
// Notes:
//   - Checks right move: [2 0 2 2] right -> [0 0 2 4], gained=4
static bool test_move_right_reversal(void) {
    Board b; clear_board(&b);
    set_row(&b, 0, 2, 0, 2, 2);

    int gained = 0;
    bool moved = board_move(&b, MOVE_RIGHT, &gained);

    Board exp; clear_board(&exp);
    set_row(&exp, 0, 0, 0, 2, 4);

    bool ok = true;
    ok &= expect_true(moved, "move_right: board should change");
    ok &= expect_int_eq(gained, 4, "move_right: gained should be 4");
    ok &= expect_board_eq(&b, &exp, "move_right: board state mismatch");
    return ok;
}

// Function: test_no_move_no_change
// Parameters:
//   None
// Output:
//   Returns true if test passes.
// Notes:
//   - If already packed with no merges on that direction, moved should be false
static bool test_no_move_no_change(void) {
    Board b; clear_board(&b);
    set_row(&b, 0, 2, 4, 8, 16);

    Board before = b;

    int gained = 123;
    bool moved = board_move(&b, MOVE_LEFT, &gained);

    bool ok = true;
    ok &= expect_true(!moved, "no_move: board should not change");
    ok &= expect_board_eq(&b, &before, "no_move: board should remain identical");
    // gained is set by the function only via merges; here it should be 0
    ok &= expect_int_eq(gained, 0, "no_move: gained should be 0");
    return ok;
}

// Function: test_can_move_false_on_full_no_merges
// Parameters:
//   None
// Output:
//   Returns true if test passes.
// Notes:
//   - Creates a full board with no adjacent equals; board_can_move should be false
static bool test_can_move_false_on_full_no_merges(void) {
    Board b; clear_board(&b);

    uint16_t v[4][4] = {
        { 2,   4,   8,  16 },
        { 32, 64, 128, 256 },
        { 512,1024, 2,   4 },
        { 8,  16,  32,  64 }
    };

    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            b.cell[r][c] = v[r][c];

    bool ok = true;
    ok &= expect_true(!board_can_move(&b), "can_move_false: should be false on full board with no merges");
    return ok;
}

// Function: main
// Parameters:
//   None
// Output:
//   Returns 0 if all tests pass, 1 otherwise.
// Notes:
//   - Runs all test functions and prints a summary
int main(void) {
    int passed = 0;
    int total = 0;

    struct {
        const char* name;
        bool (*fn)(void);
    } tests[] = {
        { "test_simple_merge_left", test_simple_merge_left },
        { "test_no_double_merge", test_no_double_merge },
        { "test_merge_chain", test_merge_chain },
        { "test_move_right_reversal", test_move_right_reversal },
        { "test_no_move_no_change", test_no_move_no_change },
        { "test_can_move_false_on_full_no_merges", test_can_move_false_on_full_no_merges },
    };

    int n = (int)(sizeof(tests) / sizeof(tests[0]));
    for (int i = 0; i < n; i++) {
        total++;
        printf("[RUN ] %s\n", tests[i].name);
        if (tests[i].fn()) {
            passed++;
            printf("[PASS] %s\n\n", tests[i].name);
        } else {
            printf("[FAIL] %s\n\n", tests[i].name);
        }
    }

    printf("Summary: %d/%d tests passed.\n", passed, total);
    return (passed == total) ? 0 : 1;
}
