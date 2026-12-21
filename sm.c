#include "sm.h"

#include <stdint.h>
#include <stdlib.h>
#include <limits.h>

smInt smGlobalState = 3812309822102323147ULL;

static inline smInt smRange(smInt value, smInt min, smInt max) {
    if (value < min) return min;
    if (value > max) return max;

    return value;
}

static inline smSInt smRangeS(smSInt value, smSInt min, smSInt max) {
    if (value < min) return min;
    if (value > max) return max;

    return value;
}

void smFixState(smState* state) {
    if (state == NULL) {
        if (smGlobalState == 0) smGlobalState = 1337;
    } else {
        if (state->state == 0) state->state = 1337;
    }
}

void smShuffleState(smState* state) {
    smInt s = (state == NULL) ? smGlobalState : state->state;

    switch (SM_INT_SIZE) {
        case 2: {
            s ^= s << 7;
            s ^= s >> 9;
            s ^= s << 8;

            break;
        }

        case 8: {
            s ^= s >> 12;
            s ^= s << 25;
            s ^= s >> 27;
            s *= 2685821657736338717ULL;

            break;
        }

        // default assumes 32 bit int length
        default: {
            s ^= s << 13;
            s ^= s >> 17;
            s ^= s << 5;
        }
    }

    if (state == NULL) {
        smGlobalState = s;
    } else {
        state->state = s;
    }
}

smInt smRandom(smState* state) {
    smFixState(state);
    smShuffleState(state);

    if (state != NULL) state->calls++;
    return state == NULL ? smGlobalState : state->state;
}

smInt smRand(smState* state, smInt min, smInt max) {
    if (min > max) {
        smInt temp = min;
        min = max;
        max = temp;
    }

    smInt range = max - min;
    smInt random = smRandom(state);

    if (range == SM_INT_MAX) return random;

    return smRange(random, min ,max);
}

smFloat smRandomF(smState* state) {
    smInt r = smRandom(state);

    if (state != NULL) state->calls++;
    return (smFloat)r / ((smFloat)SM_INT_MAX + (smFloat)1);
}

smFloat smRandF(smState* state, smFloat min, smFloat max) {
    if (min > max) {
        smFloat temp = min;
        min = max;
        max = temp;
    }

    return min + smRandomF(state) * (max - min);
}

smInt* smRandomArray(smState* state, size_t amount) {
    smInt* out = malloc(amount * sizeof(smInt));
    if (out == NULL) return NULL;

    for (size_t i = 0; i < amount; i++) {
        out[i] = smRandom(state);
    }

    return out;
}

smInt* smRandArray(smState* state, size_t amount, smInt min, smInt max) {
    smInt* out = malloc(amount * sizeof(smInt));
    if (out == NULL) return NULL;

    for (size_t i = 0; i < amount; i++) {
        out[i] = smRand(state, min, max);
    }

    return out;
}

smSInt smRandS(smState* state, smSInt min, smSInt max) {
    if (state == NULL) {
        smShuffleState(state);

        if (smGlobalState > INTMAX_MAX) smGlobalState >>= 1;
        return smRangeS((smSInt)smGlobalState, min, max);
    } else {
        smShuffleState(state);
        state->calls++;

        if (state->state > INTMAX_MAX) return smRangeS((state->state >> 1), min, max);
    }

    return 0; // cant really reach here can you?
}

smSInt* smRandArrayS(smState* state, size_t amount, smSInt min, smSInt max) {
    smSInt* out = malloc(sizeof(smSInt) * amount);
    if (out == NULL) return NULL;

    for (size_t i = 0; i < amount; i++) {
        out[i] = smRandS(state, min, max);
    }

    return out;
}