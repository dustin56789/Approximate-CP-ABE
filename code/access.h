#pragma once
#ifndef _ACCESS_H_
#define _ACCESS_H_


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




class ACCESS{
    public:
  
    void get_auth_mtx2(int_mtx &auth_mtx, int atr_num);
    void get_coe2(int_vec &coe_vec, int atr_num);
};


#endif