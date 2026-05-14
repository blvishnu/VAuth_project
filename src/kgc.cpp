#include "../include/kgc.h"
#include "../include/globals.h"
#include "../include/hash.h"
#include <iostream>

using namespace std;

extern csprng RNG;

void generate_kgc_keys()
{
    BIG d;

    BIG order;

    ECP Tpub;

    BIG_rcopy(order, CURVE_Order);

    BIG_randomnum(d, order, &RNG);
    BIG_copy(global_d,d);
    ECP_generator(&Tpub);

    ECP_mul(&Tpub, d);
    global_Tpub=Tpub;

    cout << endl;

    cout << "KGC Private Key Generated from Zq*" << endl;

    cout << "KGC Public Key Generated Successfully" << endl;
}
void generate_partial_key()
{
    BIG a;

    BIG order;

    ECP A;

    BIG_rcopy(order, CURVE_Order);

    BIG_randomnum(a, order, &RNG);

    ECP_generator(&A);

    ECP_mul(&A, a);

    global_A = A;

    global_timestamp = "2026";

    string hash_input =
        to_string(global_RID) + global_timestamp;

    string hash_value = simple_hash(hash_input);

    BIG h;

    BIG temp;

    BIG order_psk;

    BIG_rcopy(order_psk, CURVE_Order);

    BIG_zero(h);

    h[0] = stoi(hash_value);

    BIG_modmul(temp, global_d, h, order_psk);

    BIG_add(global_PSK, a, temp);

    BIG_mod(global_PSK, order_psk);

    cout << endl;

    cout << "KGC Received RID : "
         << global_RID << endl;

    cout << "Random value a Generated from Zq*" << endl;

    cout << "Partial Secret Key Generated Successfully" << endl;

    cout << "KGC sends PSK, A, t to Vehicle" << endl;

    cout << "Timestamp : "
         << global_timestamp << endl;
}
