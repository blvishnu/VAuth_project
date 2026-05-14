#include "../include/hash.h"

#include <iostream>

using namespace std;

string simple_hash(string input)
{
    int sum = 0;

    for(char c : input)
    {
        sum += c;
    }

    return to_string(sum);
}
