#pragma once
#ifndef __KEYGEN_H__
#define _KEYGEN_H_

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
#include "access.h"
#include "setup.h"
#include "matrix_math.h"






class KEYGEN{
    public:
    void keygen(std::string fwd_wd,int_vec &s,int atr_num,int n,int m,int r,int b,int q,int begin,int end,int base,mtx_map &A,mtx_map &R,mtx_map &h,int_vec &w,mtx_map &P,int_vec &x,int l);
    void hw_cipher_file(std::string fwd_wd,mtx_map &h, int_vec &w);
};


#endif