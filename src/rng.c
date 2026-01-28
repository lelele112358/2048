//***************************************************************
// File: rng.c
// Description:
//   Implements a small deterministic RNG (seedable).
// Notes:
//   - SplitMix64 used for seeding
//   - xorshift64* used for generating values
//***************************************************************

#include "rng.h"

// Function: splitmix64
// Parameters:
//   uint64_t* x - state value updated in place
// Output:
//   Returns next SplitMix64 value.
// Notes:
//   - Used only for seeding/mixing
static uint64_t splitmix64(uint64_t* x) {
    uint64_t z = (*x += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}

// Function: rng_seed
// Parameters:
//   Rng* r - RNG instance
//   uint64_t seed - seed value
// Output:
//   Seeds the RNG.
// Notes:
//   - If seed is 0, uses a default non-zero constant
void rng_seed(Rng* r, uint64_t seed) {
    uint64_t x = seed ? seed : 0x123456789ABCDEF0ULL;
    r->state = splitmix64(&x);
}

// Function: rng_u32
// Parameters:
//   Rng* r - RNG instance
// Output:
//   Returns a pseudo-random 32-bit integer.
// Notes:
//   - Advances internal state using xorshift64*
uint32_t rng_u32(Rng* r) {
    uint64_t x = r->state;
    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;
    r->state = x;
    return (uint32_t)((x * 0x2545F4914F6CDD1DULL) >> 32);
}

// Function: rng_range
// Parameters:
//   Rng* r - RNG instance
//   int lo - inclusive lower bound
//   int hi - inclusive upper bound
// Output:
//   Returns integer in [lo, hi].
// Notes:
//   - Swaps if hi < lo
int rng_range(Rng* r, int lo, int hi) {
    if (hi < lo) { int t = lo; lo = hi; hi = t; }
    uint32_t span = (uint32_t)(hi - lo + 1);
    uint32_t x = rng_u32(r);
    return lo + (int)(x % span);
}
