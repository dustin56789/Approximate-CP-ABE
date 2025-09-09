#pragma once
#ifndef _ENCRYPT_h_
#define _ENCRYPT_h_

#include <iostream>
#include <iomanip>
#include <random>
#include <array>
#include <vector>
#include <math.h>
#include <map>
#include <stdio.h>
#include <time.h>
#include <fstream>
#include <string>
#include "setup.h"
#include "access.h"
#include "matrix_math.h"


class ENCRYPT{
    
    public:
    vec_map encrypt(int l, int_vec coe_vec, int_mtx& A, int_vec& auth_vec, int_mtx& P, int_vec& s, int& wx);
    void atr_encrypt(int l, int atr_num, int_vec& coe_vec, int_mtx& auth_mtx, mtx_map& A, mtx_map& P, int_vec& s, vec_map& C1, vec_map& C2, int& final_value, int n, int q);
    void C_cipher_file(int_vec coe_vec,vec_map &C2,vec_map &C1);
};

#endif