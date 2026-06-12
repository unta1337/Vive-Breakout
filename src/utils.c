#include "utils.h"
#include <stdlib.h>
#include <time.h>

void InitRand(void)
{
    srand(time(NULL));
}

double GetRandDouble(void)
{
    return (double)rand() / RAND_MAX;
}

double GetRandDoubleRange(double min, double max)
{
    return min + GetRandDouble() * (max - min);
}

int GetRandInt(int min, int max)
{
    if (min >= max) return min;
    return min + rand() % (max - min + 1);
}

bool GetRandChance(double probability)
{
    return GetRandDouble() < probability;
}
