#include "../include/ecc.h"

#include <iostream>
#include <ctime>

using namespace std;

csprng RNG;

void init_curve()
{
    char raw[100];

    time_t seed = time(NULL);

    for(int i = 0; i < 100; i++)
    {
        raw[i] = seed + i;
    }

    octet RAW = {0, 100, raw};

    RAW.len = 100;

    CREATE_CSPRNG(&RNG, &RAW);

    cout << "ECC Curve Initialized" << endl;
}


