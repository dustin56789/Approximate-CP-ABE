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
#include "encrypt.h"


typedef std::vector<char> vec_char;
typedef std::vector<std::vector<char>> vec_char_mt;
typedef unsigned char un_char;
typedef std::vector<int> int_vec;
typedef std::vector<std::vector<int>> int_vec_mtx;


MTX_MTH EN_mtx_mth;
SETUP EN_st;
ACCESS EN_ac;


//產生一個屬性的C1,C2
vec_map ENCRYPT::encrypt(int l,int_vec coe_vec,int_mtx &A, int_vec &auth_vec, int_mtx &P,int_vec &s,int &wx)
{
    int_vec c1;
    int_vec c2;
    int auth_vec_size = auth_vec.size();
    c1 = EN_mtx_mth.vec_mtx_muilt(s,A);            
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0,128);
    

    c2.push_back(auth_vec.at(0)* (wx+dist(gen)));
   
    for (int i=1;i< auth_vec_size;i++)
    {
        if(auth_vec.at(i) != 0)
        {
            c2.push_back(auth_vec.at(i)*9);
        }
        else
        {
            c2.push_back(0);
        }
    }
    for (int i=0;i<l- auth_vec_size;i++)
    {  
          c2.push_back(0);
                    
    }
    c2 = EN_mtx_mth.vec_sub(c2,EN_mtx_mth.vec_mtx_muilt(s,P));
    vec_map c_pair = {{1, c1}, {2,c2}};
    return c_pair;
}

//所有屬性加密
void ENCRYPT::atr_encrypt(int l,int atr_num, int_vec &coe_vec,int_mtx &auth_mtx,mtx_map &A,mtx_map &P,int_vec &s,vec_map &C1,vec_map &C2,int &final_value,int n,int q)
{
    //取得存取矩陣
    EN_ac.get_auth_mtx2(auth_mtx, atr_num);
    //取得重組係數
    EN_ac.get_coe2(coe_vec, atr_num);
    vec_map c_pair;
    int_vec temp(auth_mtx.at(0).size(),0);

    int wx = 0x546C04;
    int wx_12 = (wx >> 12) & 0xFFF;
    int enc_value = wx_12 ^ final_value;
    for (int i=0;i<atr_num;i++)
    {
        c_pair = encrypt(l,coe_vec,A.at(i),auth_mtx.at(i),P.at(i),s,wx);
        C1[i] = c_pair.at(1);
        C2[i] = c_pair.at(2);
        //測試重組後結果是否是1,0,.....,0
        temp = EN_mtx_mth.vec_add(temp, EN_mtx_mth.scalr_vec_muilt(coe_vec.at(i), auth_mtx.at(i)));
    }
    C_cipher_file(coe_vec, C1, C2);
    std::ofstream msg_File;
    msg_File.open("cipher_file/msg.txt", std::ios::out | std::ios::trunc);
    msg_File << enc_value << std::endl;
    msg_File.close();
}
//產生係數與C1, C2檔
void ENCRYPT::C_cipher_file(int_vec coe_vec, vec_map& C1, vec_map& C2)
{
    std::ofstream C1_File;
    std::ofstream C2_File;
    std::ofstream COE_File;
    C1_File.open("cipher_file/C1.csv", std::ios::out | std::ios::trunc);
    C2_File.open("cipher_file/C2.csv", std::ios::out | std::ios::trunc);
    COE_File.open("cipher_file/COE.csv", std::ios::out | std::ios::trunc);
    for (int i = 0;i < C1.size();i++)
    {
        for (int j = 0;j < C1.at(i).size();j++)
        {
            C1_File << C1.at(i).at(j) << " ";
        }
        C1_File << "\n";
    }
    for (int i = 0;i < C2.size();i++)
    {
        for (int j = 0;j < C2.at(i).size();j++)
        {
            C2_File << C2.at(i).at(j) << " ";
        }
        C2_File << "\n";
    }
    for (int i = 0;i < coe_vec.size();i++)
    {
        COE_File << coe_vec.at(i) << " ";
    }

}