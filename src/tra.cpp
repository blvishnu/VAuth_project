#include "../include/tra.h"
#include "../include/hash.h"
#include "../include/globals.h"
#include <iostream>

using namespace std;
extern csprng RNG;

void generate_tra_keys()
{
    BIG r;

    BIG order;

    ECP TR;

    BIG_rcopy(order, CURVE_Order);

    BIG_randomnum(r, order, &RNG);

    ECP_generator(&TR);

    ECP_mul(&TR, r);

    cout << endl;

    cout << "TRA Private Key Generated from Zq*" << endl;

    cout << "TRA Public Key Generated Successfully" << endl;
}

void verify_vehicle()
{
    int PID = global_PID;

    string recovered_hash = simple_hash("vehicle_secret");

    int hash_int = stoi(recovered_hash);

    int recovered_RID = hash_int ^ PID;

    cout << endl;

    cout << "TRA Verification Started" << endl;

    cout << "Recovered RID : " << recovered_RID << endl;

    cout << "TRA sends RID and AID to KGC" << endl;
}
