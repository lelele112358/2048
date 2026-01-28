//***************************************************************
// File: util.h
// Description:
//   Declares small cross-platform utility helpers.
// Notes:
//   - clear_screen uses ANSI codes on non-Windows
//   - sleep_ms wraps Sleep/usleep
//***************************************************************

#ifndef UTIL_H
#define UTIL_H

// Function: clear_screen
// Parameters:
//   None
// Output:
//   Clears the terminal screen.
// Notes:
//   - On Windows uses system("cls")
//   - On others uses ANSI escape sequences
void clear_screen(void);

// Function: sleep_ms
// Parameters:
//   int ms - milliseconds to sleep
// Output:
//   Sleeps for the given amount of time.
// Notes:
//   - Uses Sleep on Windows
//   - Uses usleep on POSIX systems
void sleep_ms(int ms);

#endif
