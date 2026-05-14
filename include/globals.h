#ifndef GLOBALS_H
#define GLOBALS_H

#include "params.h"
#include <string>
using namespace std;
extern BIG global_PSK;
extern ECP global_A;
extern BIG global_d;
extern ECP global_Tpub;
extern string global_timestamp;
extern int global_RID;
extern BIG global_S;
extern ECP global_U;

extern BIG global_sigma;
extern BIG aggregate_C;

extern string global_message;
extern ECP global_PK;
extern int global_PID;

extern ECP global_AID;

#endif
