//***************************************************************
// File: util.c
// Description:
//   Implements cross-platform utility helpers.
// Notes:
//   - clear_screen uses ANSI escapes on non-Windows terminals
//***************************************************************

#include "util.h"
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

// Function: clear_screen
// Parameters:
//   None
// Output:
//   Clears the terminal screen.
// Notes:
//   - Windows: cls
//   - Others: ANSI escape clear
void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
#endif
}

// Function: sleep_ms
// Parameters:
//   int ms - milliseconds to sleep
// Output:
//   Sleeps for ms milliseconds.
// Notes:
//   - Windows uses Sleep
//   - POSIX uses usleep
void sleep_ms(int ms) {
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    usleep((useconds_t)ms * 1000);
#endif
}
