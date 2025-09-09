#pragma once
#ifndef _SETUP_H_
#define _SETUP_H_

#include <iostream>
#include <iomanip>
#include <random>
#include <array>
#include <vector>
#include <math.h>
#include <map>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "matrix_math.h"


class SETUP{
    public:
    mtx_map AR_pair_gen(int n, int r, int m, int q, int base, int begin, int end);
    int_vec pre_samp1e(int_mtx R, int_vec u, int begin, int end, int n, int base);
    void setup(int atr_num,int n,int m,int r,int b,int q,int begin,int end, mtx_map &A, mtx_map& P,mtx_map &R, int_vec &x);
    void get_file(mtx_map Map, std::ofstream& file);
    int_mtx G_gen(int n, int bs, int bg, int ed);
};


#endif