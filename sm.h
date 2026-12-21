#ifndef SM_H
#define SM_H

#include <stdint.h>
#include <limits.h>

// feel free to change, library can adapt to 16, 32 and 64 bit types.
typedef uintmax_t smInt;
typedef intmax_t smSInt;
typedef double smFloat;

#define SM_INT_MAX UINTMAX_MAX

#define SM_INT_SIZE (sizeof(smInt))
#define SM_INT_SIZE_BIT (sizeof(smInt) * 8)

#define SM_FLOAT_SIZE (sizeof(smFloat))
#define SM_FLOAT_SIZE_BIT (sizeof(smFloat) * 8)

extern smInt smGlobalState;

// if any function that takes in a states recives a NULL instead it will default to use
// the gloabal "smGlobalState" variable for its state
typedef struct {
    smInt state;
    smInt calls; // just incremented each time state is used
} smState;

smInt smRandom(smState* state);
smInt smRand(smState* state, smInt min, smInt max);
smFloat smRandomF(smState* state);
smFloat smRandF(smState* state, smFloat min, smFloat max);

smInt* smRandomArray(smState* state, size_t amount);
smInt* smRandArray(smState* state, size_t amount, smInt min, smInt max);

smSInt smRandS(smState* state, smSInt min, smSInt max);
smSInt* smRandArrayS(smState* state, size_t amount, smSInt min, smSInt max);

void smShuffleState(smState* state);

#endif