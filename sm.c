#include "sm.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>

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
    if (state != NULL && state->state == 0) state->state = 43281487502387ULL;
    if (state == NULL && smGlobalState == 0) smGlobalState = 9882137581238ULL;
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
    if (min > max) {
        smSInt temp = min;
        min = max;
        max = temp;
    }

    smInt random = smRandom(state) & INTMAX_MAX;

    return smRangeS((smSInt)random, min, max);
}

smSInt* smRandArrayS(smState* state, size_t amount, smSInt min, smSInt max) {
    smSInt* out = malloc(sizeof(smSInt) * amount);
    if (out == NULL) return NULL;

    for (size_t i = 0; i < amount; i++) {
        out[i] = smRandS(state, min, max);
    }

    return out;
}

smBool smRandomBool(smState* state) {
    return (smBool)smRand(state, 0, 1);
}

// range is (0.0 - 1.0)
smBool smRandomBoolP(smState* state, double probability) {
    smFloat val = smRandF(state, 0, 1);

    return (val < probability) ? SM_TRUE : SM_FALSE;
}

void smRandomBytes(smState* state, void* buffer, size_t amount) {
    if (buffer == NULL || amount == 0) return;

    unsigned char* bytes = buffer;

    for (size_t i = 0; i < amount; i++) {
        // this way the other 56 bits by default type are thrown away
        bytes[i] = (unsigned char)(smRandom(state) & 0xFF);
    }
}

// this can return NULL terminators, new lines, special chars and such
// use at your own risk
char smRandomChar(smState* state) {
    return (char)smRandS(state, 0, CHAR_MAX);
}

char smRandomCharFrom(smState* state, const char* charset) {
    if (charset == NULL || charset[0] == '\0') return '\0';

    return charset[smRand(state, 0, strlen(charset) - 1)];
}

char* smRandomString(smState* state, size_t length) {
    char* out = malloc((length + 1) * sizeof(char));
    if (out == NULL) return NULL;

    for (size_t i = 0; i < length; i++) {
        out[i] = smRandomChar(state);
        if (out[i] == '\0') out[i] = smRandomCharFrom(state, SM_CHARSET_ALPHANUM);
    }

    out[length] = '\0';
    return out;
}

char* smRandomStringFrom(smState* state, size_t length, const char* charset) {
    char* out = malloc((length + 1) * sizeof(char));
    if (out == NULL) return NULL;

    for (size_t i = 0; i < length; i++) {
        out[i] = smRandomCharFrom(state, charset);
    }

    out[length] = '\0';
    return out;
}

smState* smCopyState(smState* state) {
    if (state == NULL) return NULL;

    smState* out = malloc(sizeof(smState));
    if (out == NULL) return NULL;

    out->state = state->state;
    out->calls = state->calls;

    return out;
}

smState* smForkState(smState* state) {
    if (state == NULL) return NULL;

    smState* out = malloc(sizeof(smState));
    if (out == NULL) return NULL;

    out->state = state->state;
    smShuffleState(out);
    out->calls = 0;

    return out;
}

smPack* smCreatePack(smInt size) {
    smPack* out = malloc(sizeof(smPack) + size * sizeof(smInt));
    if (out == NULL) return NULL;

    out->size = size;

    return out;
}

void smRandomPack(smPack* pack) {
    if (pack == NULL) return;
    if (pack->size == 0) return;

    for (size_t i = 0; i < pack->size; i++) {
        pack->data[i] = smRandom(NULL);
    }
}

char smRandomDigit(smState* state) {
    return smRandomCharFrom(state, SM_CHARSET_DIGITS);
}

char smRandomLetter(smState* state) {
    return smRandomCharFrom(state, SM_CHARSET_ALPHABET);
}

char smRandomLetterLowercase(smState* state) {
    return smRandomCharFrom(state, SM_CHARSET_LOWERCASE);
}

char smRandomLetterUppercase(smState* state) {
    return smRandomCharFrom(state, SM_CHARSET_UPPERCASE);
}

smState smCreateState() {
    return (smState) {
        .calls = 0,
        .state = 94123875192384ULL
    };
}

smState smCreateStateRandom(void) {
    smState out = { 0 };

    smInt t = (smInt)time(NULL);

    out.state = (t << 32) | t;

    smShuffleState(&out);

    out.calls = 0;
    return out;
}

smInt smRandomSign(smState* state) {
    smShuffleState(state);

    return (state->state << 23) ? 1 : -1;
}