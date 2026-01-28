//***************************************************************
// File: rng.h
// Description:
//   Declares a small deterministic RNG (seedable) for gameplay.
// Notes:
//   - Used to place random tiles (2/4) in empty cells
//***************************************************************

#ifndef RNG_H
#define RNG_H

#include <stdint.h>

typedef struct {
    uint64_t state;
} Rng;

// Function: rng_seed
// Parameters:
//   Rng* r - RNG instance to seed
//   uint64_t seed - seed value (0 allowed; internally adjusted)
// Output:
//   Initializes the RNG state.
// Notes:
//   - Deterministic for the same seed
void rng_seed(Rng* r, uint64_t seed);

// Function: rng_u32
// Parameters:
//   Rng* r - RNG instance
// Output:
//   Returns a pseudo-random 32-bit unsigned integer.
// Notes:
//   - Advances internal RNG state
uint32_t rng_u32(Rng* r);

// Function: rng_range
// Parameters:
//   Rng* r - RNG instance
//   int lo - inclusive lower bound
//   int hi - inclusive upper bound
// Output:
//   Returns an integer in [lo, hi].
// Notes:
//   - Swaps bounds if hi < lo
int rng_range(Rng* r, int lo, int hi);

#endif
