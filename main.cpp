#include <iostream>
#include "include/ecc.h"
#include "include/kgc.h"
#include "include/vehicle.h"
#include "include/tra.h"
#include "include/aggregate.h"
using namespace std;

int main()
{
    cout << "MIRACL Core Connected Successfully" << endl;
    init_curve();
    generate_tra_keys();
    generate_kgc_keys();
    generate_vehicle_identity();
    verify_vehicle();
    generate_partial_key();
    verify_partial_key();
    aggregate_signatures();

    verify_aggregate_signature();
    return 0;
}
