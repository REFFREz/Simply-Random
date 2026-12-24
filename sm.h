#ifndef SM_H
#define SM_H

#include <stdint.h>
#include <limits.h>

// feel free to change, library can adapt to 16, 32 and 64 bit types.
typedef uintmax_t smInt;
typedef intmax_t smSInt;
typedef uint8_t smBool;
typedef double smFloat;

#define SM_TRUE ((smBool)1)
#define SM_FALSE ((smBool)0)

#define SM_INT_MAX UINTMAX_MAX

#define SM_INT_SIZE (sizeof(smInt))
#define SM_INT_SIZE_BIT (sizeof(smInt) * 8)

#define SM_FLOAT_SIZE (sizeof(smFloat))
#define SM_FLOAT_SIZE_BIT (sizeof(smFloat) * 8)

#define SM_CHARSET_LOWERCASE "abcdefghijklmnopqrstuvwxyz"
#define SM_CHARSET_UPPERCASE "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define SM_CHARSET_ALPHABET  "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define SM_CHARSET_DIGITS    "0123456789"
#define SM_CHARSET_HEX       "0123456789abcdef"
#define SM_CHARSET_ALPHANUM  "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"

extern smInt smGlobalState;

// if any function that takes in a states recives a NULL instead it will default to use
// the gloabal "smGlobalState" variable for its state
typedef struct {
    smInt state;
    smInt calls; // just incremented each time state is used
} smState;

typedef struct {
    smInt size;
    smInt data[];
} smPack;

smInt smRandom(smState* state);
smInt smRand(smState* state, smInt min, smInt max);
smFloat smRandomF(smState* state);
smFloat smRandF(smState* state, smFloat min, smFloat max);

smInt* smRandomArray(smState* state, size_t amount);
smInt* smRandArray(smState* state, size_t amount, smInt min, smInt max);

smSInt smRandS(smState* state, smSInt min, smSInt max);
smSInt* smRandArrayS(smState* state, size_t amount, smSInt min, smSInt max);

smBool smRandomBool(smState* state);
smBool smRandomBoolP(smState* state, double probability); // range is (0.0 - 1.0)

smInt smRandomSign(smState* state);

void smRandomBytes(smState* state, void* buffer, size_t amount);

char smRandomChar(smState* state);
char smRandomCharFrom(smState* state, const char* charset);

char* smRandomString(smState* state, size_t length);
char* smRandomStringFrom(smState* state, size_t length, const char* charset);

char smRandomDigit(smState* state);
char smRandomLetter(smState* state);
char smRandomLetterLowercase(smState* state);
char smRandomLetterUppercase(smState* state);

smState* smCopyState(smState* state);
smState* smForkState(smState* state);

smPack* smCreatePack(smInt size);
void smRandomPack(smPack* pack);

smState smCreateState();
smState smCreateStateRandom();

void smShuffleState(smState* state);

#endif