#include "../include/vehicle.h"
#include "../include/hash.h"
#include "../include/globals.h"
#include <iostream>

using namespace std;

extern csprng RNG;
void generate_vehicle_keys();

void generate_vehicle_identity()
{
    BIG s;

    BIG order;

    ECP AID;

    BIG_rcopy(order, CURVE_Order);

    BIG_randomnum(s, order, &RNG);

    ECP_generator(&AID);

    ECP_mul(&AID, s);
    global_AID=AID;
    global_RID = 123456;
    string hash_value = simple_hash("vehicle_secret");
    int hash_int =stoi(hash_value);
    global_PID=hash_int^global_RID;

    cout << endl;

    cout << "Vehicle Secret Generated from Zq*" << endl;

    cout << "Anonymous ID (AID) Generated Successfully" << endl;
    cout<< "RID:"<<global_RID<<endl;
    cout<<"PID:"<<global_PID<<endl;
}
void verify_partial_key()
{
    string hash_input =
        to_string(global_RID) + global_timestamp;

    string hash_value = simple_hash(hash_input);

    BIG h;

    BIG_zero(h);

    h[0] = stoi(hash_value);

    ECP left;

    ECP right;

    ECP temp;

    ECP_generator(&left);

    ECP_mul(&left, global_PSK);

    right = global_A;

    temp = global_Tpub;

    ECP_mul(&temp, h);

    ECP_add(&right, &temp);

    if(ECP_equals(&left, &right))
    {
        cout << endl;

        cout << "Vehicle Verified Partial Secret Key Successfully" << endl;
        generate_vehicle_keys();
    }
    else
    {
        cout << endl;

        cout << "Partial Secret Key Verification Failed" << endl;
    }
}
void generate_vehicle_keys()
{
BIG order;

    BIG_rcopy(order, CURVE_Order);

    BIG_randomnum(global_S, order, &RNG);

    ECP_generator(&global_PK);

    ECP_mul(&global_PK, global_S);

    cout << endl;

    cout << "Vehicle Secret Value S Generated from Zq*" << endl;
    cout << "Vehicle Public Key PK : ";

ECP_output(&global_PK);

cout << endl;

    cout << "Vehicle Public Key PK Generated Successfully" << endl;
    generate_signature();
}
void generate_signature()
{
    BIG u;

    BIG order;

    BIG h3;

    BIG temp;

    BIG total;

    BIG_rcopy(order, CURVE_Order);

    BIG_randomnum(u, order, &RNG);

    ECP_generator(&global_U);

    ECP_mul(&global_U, u);

    global_message = "Hello VANET";

    string hash_input =
        global_message +
        to_string(global_PID);

    string hash_value = simple_hash(hash_input);

    BIG_zero(h3);

    h3[0] = stoi(hash_value);

    BIG_add(total, global_S, global_PSK);

    BIG_mod(total, order);

    BIG_modmul(global_sigma, h3, total, order);

    cout << endl;

    cout << "Message : "
         << global_message << endl;

    cout << "Random nonce u Generated from Zq*" << endl;

    cout << "Temporary Point U Generated Successfully" << endl;

    cout << "Signature Generated Successfully" << endl;

    cout << "Signature sigma : ";

    BIG_output(global_sigma);

    cout << endl;
    verify_signature();
}
void verify_signature()
{
    string hash_input =
        global_message +
        to_string(global_PID);

    string hash_value = simple_hash(hash_input);

    BIG h3;

    BIG_zero(h3);

    h3[0] = stoi(hash_value);

    ECP left;

    ECP right;

    ECP temp1;

    ECP temp2;

    ECP_generator(&left);

    ECP_mul(&left, global_sigma);

    temp1 = global_PK;

    ECP_generator(&temp2);

    ECP_mul(&temp2, global_PSK);

    ECP_add(&temp1, &temp2);

    ECP_mul(&temp1, h3);

    right = temp1;

    if(ECP_equals(&left, &right))
    {
        cout << endl;

        cout << "Signature Verification Successful" << endl;
    }
    else
    {
        cout << endl;

        cout << "Signature Verification Failed" << endl;
    }
}
