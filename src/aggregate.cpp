#include "../include/aggregate.h"
#include "../include/globals.h"

#include <iostream>

using namespace std;

void aggregate_signatures()
{
    BIG_zero(aggregate_C);

    BIG_add(aggregate_C,
            aggregate_C,
            global_sigma);

    cout << endl;

    cout << "Aggregate Signature C Generated" << endl;

    cout << "C : ";

    BIG_output(aggregate_C);

    cout << endl;
}

void verify_aggregate_signature()
{
    ECP left;

    ECP right;

    ECP_generator(&left);

    ECP_mul(&left, aggregate_C);

    ECP_generator(&right);

    ECP_mul(&right, global_sigma);

    if(ECP_equals(&left, &right))
    {
        cout << endl;

        cout << "Aggregate Verification Successful" << endl;
    }
    else
    {
        cout << endl;

        cout << "Aggregate Verification Failed" << endl;
    }
}
