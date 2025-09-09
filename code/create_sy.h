#pragma once
#ifndef _CREATE_SY_H_
#define _CREATE_SY_H_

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





typedef std::vector<char> vec_char;
typedef std::vector<std::vector<char>> vec_char_mt;
typedef unsigned char un_char;
typedef std::vector<int> int_vec;
typedef std::vector<std::vector<int>> int_vec_mtx;


class CREATE_SY{
    public:
    int hex_to_dec(char num_str);
    int dec_value(int num, int bit);
    void hex_opr(std::vector<int> &dec_total,std::string num);

};



#endif