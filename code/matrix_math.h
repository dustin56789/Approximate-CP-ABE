#pragma once
#ifndef _MATRIX_MATH_H_
#define _MATRIX_MATH_H_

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






typedef std::vector<int> int_vec;
typedef std::vector<std::vector<int>> int_mtx;
typedef std::map<int, int_mtx> mtx_map;
typedef std::map<int, int_vec> vec_map;

class MTX_MTH{

    public:
    void mtx_pf(int_mtx mtx);
    int_mtx mtx_gen(int n, int r, int q);
    int_mtx mtx_con(int_mtx fw_mtx, int_mtx bw_mtx);
    int_mtx mtx_tran(int_mtx inp_mtx);
    int_mtx mtx_muilt(int_mtx fw_mtx, int_mtx bw_mtx);
    int_mtx mtx_sub(int_mtx fw_mtx, int_mtx bw_mtx);
    int_mtx mtx_add(int_mtx fw_mtx, int_mtx bw_mtx);

    int_vec vec_gen(int n, int q);
    int_vec vec_add(int_vec fw_vec, int_vec bw_vec);
    int_vec vec_sub(int_vec fw_vec, int_vec bw_vec);
    void vec_pf(int_vec inp_vec);
    void vec_pf_str(int_vec &inp_vec);
    int vec_muilt(int_vec fw_vec, int_vec bw_vec);

    int_vec mtx_vec_muilt(int_mtx fw_mtx,int_vec bw_vec);
    int_vec vec_mtx_muilt(int_vec fw_vec, int_mtx bw_mtx);
    
    int_vec scalr_vec_muilt(int scal, int_vec vec);
    int_mtx trap_extend(int_mtx trapdoor);
    int_vec rand_sort_vec (int_vec inp_vec);
    int_mtx rand_sort_mtx (int_mtx inp_mtx);

};



#endif