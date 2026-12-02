#include "types.h"
#include "defs.h"

static uint state = 42;

void srand(uint seed) {
    state = seed;
}

uint rand(void) {
    state = state * 1103515245 + 12345;
    return state;
}

uint rand_range(uint max) {
    if (max == 0) {
        return 0;
    }

    return rand() % max;
}