#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>

// Seeds the random number generator using the current time
void InitRand(void);

// Returns a random double between 0.0 and 1.0 (inclusive)
double GetRandDouble(void);

// Returns a random double in the range [min, max]
double GetRandDoubleRange(double min, double max);

// Returns a random integer in the range [min, max] (inclusive)
int GetRandInt(int min, int max);

// Returns true based on a decimal probability (between 0.0 and 1.0)
bool GetRandChance(double probability);

#endif // UTILS_H
