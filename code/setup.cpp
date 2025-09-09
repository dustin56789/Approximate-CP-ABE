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

typedef std::vector<char> vec_char;
typedef std::vector<std::vector<char>> vec_char_mt;
typedef unsigned char un_char;
typedef std::vector<int> int_vec;
typedef std::vector<std::vector<int>> int_mtx;


MTX_MTH ST_mth;

// 初始矩陣 G : size = n x n(ed-bg+1),base = b
// 產生初始矩陣 G
std::vector<std::vector<int>> SETUP::G_gen(int n, int bs, int bg, int ed)
{
    std::vector<std::vector<int>> G_mtx(n, std::vector<int>(n*(ed-bg+1), 0));
    //0-11
    std::vector<int> gvec;
    //0-3
    for (int i = bg;i < ed+1;i++)
    {
        gvec.push_back(pow(bs, i));
    }
    for (int i = 0;i < n;i++)
    {
        int pos = 0;
        //0-3
        //4-7
        //8-11
        for (int j = i*(ed - bg+1);j < (i+1) * (ed - bg+1);j++)
        {
            G_mtx.at(i).at(j) = gvec.at(pos);
            pos++;
        }
    }
    return G_mtx;
}

    
mtx_map SETUP::AR_pair_gen(int n, int r, int m, int q, int base, int bg, int ed)
{
    //random mtx A_bar: n x m
    int_mtx rand_mtx = ST_mth.mtx_gen(n,m,q);

    //G_trapdoor R : m x n(ed-bg+1)
    int_mtx R = ST_mth.mtx_gen(m, n * (ed - bg + 1), 3);

    //G_lattice_mtx G : n x n(ed-bg+1)
    int_mtx G_mtx = G_gen(n,base,bg,ed);

    //parity_check_mtx A : n x (m+n(ed-bg+1))
    // A = [ A_bar | G - A'R ]
    int_mtx A = ST_mth.mtx_con(rand_mtx, ST_mth.mtx_sub(G_mtx, ST_mth.mtx_muilt(rand_mtx,R)));

    //擴增矩陣  RI : (m + n(ed-bg+1)) x n(ed-bg+1)
    //[R]
    //[I]
    int_mtx RI = ST_mth.trap_extend(R);
    std::cout << "RI" << std::endl;
    ST_mth.mtx_pf(RI);

    //確保 A 與 RI 相乘 = G 
    std::cout << "G" << std::endl;
    ST_mth.mtx_pf(G_mtx);
    int_mtx ARI = ST_mth.mtx_muilt(A, RI);
    std::cout << "ARI" << std::endl;
    ST_mth.mtx_pf(ARI);

    //pair of A & R
    mtx_map AR_pair = {{1,A}, {2,R}};
    return AR_pair;

}
//前像取樣
int_vec SETUP::pre_samp1e(int_mtx R, int_vec u, int begin, int end, int n, int base)
{
    int value;
    int_vec z;
    int_vec z_temp;

    //由於 Gz = u
    //在此假設 u 的元素皆由 G 中的指數 base^begin 至 base^end 所組成
    //以下求 base^begin 至 base^end 的係數組成 z  
    for (int i = 0;i < u.size();i++)
    {
        value = u.at(i);
        for (int j = end;j >= begin;j--)
        {
            
            z_temp.push_back(value / (int)pow(base, j));
            value = u.at(i) % (int)pow(base, j);
        }
        ST_mth.vec_pf(z_temp);
        for (int j = end;j >= begin;j--)
        {
            
            z.push_back(z_temp.at(j));

        }
        z_temp.clear();
    }

    //矩陣 RI 與 z 相乘得 y 
    //已確保 A 與 RI 相乘 = G 
    int_mtx RI = ST_mth.trap_extend(R);
    int_vec y = ST_mth.mtx_vec_muilt(RI, z);
    return y;

 }

    
//產生暗門與矩陣對
//隨機矩陣 P
//並產生PK與MSK檔案
void SETUP::setup(int atr_num,int n,int m,int r,int b,int q,int begin,int end,mtx_map &A, mtx_map& P,mtx_map &R, int_vec &x)
{
        
   std::ofstream A_file;
   A_file.open("cipher_file/A_file.csv", std::ios::in | std::ios::trunc);
   std::ofstream P_file;
   P_file.open("cipher_file/P_file.csv", std::ios::in | std::ios::trunc);
   std::ofstream MSK;
   MSK.open("cipher_file/MSK_file.csv", std::ios::in | std::ios::trunc);
   x = ST_mth.vec_gen(n,q);
   mtx_map AR_pair;
   for (int i=0;i<atr_num;i++)
   {
       
       AR_pair = AR_pair_gen(n,r,m,q,b,begin,end);
       A[i] = AR_pair.at(1);
       R[i] = AR_pair.at(2);
       P[i] = ST_mth.mtx_gen(n, m + n * (end - begin + 1), q);
  
       
   }

   get_file(A, A_file);
   get_file(P, P_file);
   get_file(R, MSK);

}


//產生金鑰檔案
void SETUP::get_file(mtx_map Map, std::ofstream& file)
{


    //CIPHER_File << "K:" << "\n";
    for (size_t k = 0; k < Map.size(); k++)
    {
        for (size_t i = 0; i < Map.at(k).size(); i++)
        {
            //每個屬性的A
            for (size_t j = 0; j < Map.at(k).at(i).size(); j++)
            {

                file << Map.at(k).at(i).at(j) << " ";

            }
            file << "\n";
        }
        file << "\n";

    }
    file.close();

}
