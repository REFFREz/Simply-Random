# Simply Random

Simply Random (sm) is a simple pseudo-random number generator (PRNG) written in C that's designed to be easy to use. It uses Xorshift algorithms under the hood to generate random numbers. The library is also designed to adapt to users' needs, supporting customizable types and automatically adapting to changes in their configuration.

## How to use it

Simply Random has its own smState type, which can be used to generate random numbers and keep track of how many times the generator has been called. However, you're not required to use it. Every function that accepts an smState pointer also accepts NULL, in which case it uses a global state to generate numbers instead.

Functions:

```C
smInt smRandom(smState* state);
smInt smRand(smState* state, smInt min, smInt max);
smFloat smRandomF(smState* state);
smFloat smRandF(smState* state, smFloat min, smFloat max);

smInt* smRandomArray(smState* state, size_t amount);
smInt* smRandArray(smState* state, size_t amount, smInt min, smInt max);

smSInt smRandS(smState* state, smSInt min, smSInt max);
smSInt* smRandArrayS(smState* state, size_t amount, smSInt min, smSInt max);
```

## Naming convention

The naming convention is straightforward:

F means the function works with the smFloat type, which can be either float or double.
S means the function works with the smSInt type, which is intmax_t (the largest available signed integer type).
Functions without either suffix work with smInt, which is uintmax_t by default (the largest available unsigned integer type).
