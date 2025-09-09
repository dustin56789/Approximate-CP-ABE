#pragma once
#ifndef _DECRYPT_H_
#define _DECRYPT_H_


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
#include "matrix_math.h"
//#include "setup.h"







typedef std::vector<char> vec_char;
typedef std::vector<std::vector<char>> vec_char_mt;
typedef unsigned char un_char;
typedef std::vector<int> int_vec;
typedef std::vector<std::vector<int>> int_vec_mtx;


class DECRYPT{
    
    public:
    void atr_decrypt(int_vec &s,std::map<int, std::vector<std::vector<int>>> &A,std::map<int, std::vector<std::vector<int>>> &P,int_vec ver_vl, int_vec &syn_vc,int_vec_mtx signA,int atr_num, int_vec &coe_vec, std::map<int, std::vector<int>> &C1, std::map<int, std::vector<int>> &C2, std::map<int, std::vector<std::vector<int>>> &K, int_vec &T, int &decrypt_value);
    void ver(int_vec_mtx signA, int_vec ver_vl, int_vec &syn_vc);
    void real_decrypt(int atr_num, int_vec &coe_vec, std::map<int, std::vector<int>> &C1, std::map<int, std::vector<int>> &C2, std::map<int, std::vector<int>> K1,std::map<int, std::vector<int>> K2, int_vec &T, int &decrypt_value);
    void scv_to_data(std::string T_FILE_NAME,std::string COE_FILE_NAME,std::string K1_FILE_NAME,std::string K2_FILE_NAME,std::string C1_FILE_NAME,std::string C2_FILE_NAME,std::map<int, std::vector<int>> &C1,std::map<int, std::vector<int>> &C2,std::map<int, std::vector<int>> &K1,std::map<int, std::vector<int>> &K2,int_vec &T,int_vec &coe);
};


#endif