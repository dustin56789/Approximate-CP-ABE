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
#include <stack>

#include "keygen.h"

MTX_MTH KYG_mth;
SETUP KYG_st;

void KEYGEN::keygen(std::string fwd_wd,int_vec &s,int atr_num,int n,int m,int r,int b,int q,int begin,int end,int base,mtx_map &A,mtx_map &R,mtx_map &h,int_vec &w,mtx_map &P,int_vec &x,int l)
{

    int_mtx h_mtx;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(2,10);
    
    for(int i=0;i<A.at(0).size();i++)
    {
        s.push_back(dist(gen));
    }
    int_vec wbar;
    std::cout << "s" << std::endl;
    KYG_mth.vec_pf(s);
    std::random_device Grd;
    std::mt19937 Ggen(Grd());
    std::uniform_int_distribution<> Gdist(begin, end);

    //產生密鑰 wbar
    for (int i = 0;i < l;i++)
    {
        int widx = Gdist(Ggen);
        if (widx == end + 1)
        {
            wbar.push_back(0);
        }
        else
        {
            wbar.push_back((int)pow(2, widx));
        }
    }
    w = wbar;

    //產生各 i 的h1, h2
    for(int i=0;i<atr_num;i++)
    {
        //產生h1
        int_vec h1;
        for (int k = 0;k < l;k++)
        {
            int h1idx = Gdist(Ggen);
            if (h1idx == end + 1)
            {
                h1.push_back(0);
            }
            else
            {
                h1.push_back((int)pow(base, h1idx));
            }
        }

        int_vec Pw = KYG_mth.mtx_vec_muilt(P.at(i), w);
        int_vec Ah1 = KYG_mth.mtx_vec_muilt(A.at(i), h1);
        //u=PW-Ah1
        int_vec PW_Ah1 = KYG_mth.vec_sub(Pw,Ah1);
        std::cout << "PW-Ah1" << std::endl;
        KYG_mth.vec_pf(PW_Ah1);
        //求h2
        //使得 Ah2 = Pw - Ah1
        int_vec h2 = KYG_st.pre_samp1e(R.at(i), PW_Ah1, begin, end, n, base);
        
        h_mtx.push_back(h1);
        h_mtx.push_back(h2);
        //h_mtx 包含h1與h2
        h[i] = h_mtx;
        h_mtx.clear();
        //產生SK檔案
  
        //測試 sAh = sPw 
        /*
        int_vec ht = KYG_mth.vec_add(h1, h2);
        int_vec sP = KYG_mth.vec_mtx_muilt(s, P.at(i));
        int_vec sA = KYG_mth.vec_mtx_muilt(s, A.at(i));
        std::cout << "sA" << std::endl;
        KYG_mth.vec_pf(sA);
        std::cout << "sP" << std::endl;
        KYG_mth.vec_pf(sP);
        int sPw = KYG_mth.vec_muilt(sP, w);
        int sAh = KYG_mth.vec_muilt(sA, ht);
        std::cout << "sPw" << std::endl;
        std::cout << sPw << std::endl;
        std::cout << "sAh" << std::endl;
        std::cout << sAh << std::endl;
        */
        

   
        //印出A,P,h1,h2,w
        /*
        std::cout << "KYGPAR:" << i << std::endl;
        std::cout << "A" << std::endl;
        KYG_mth.mtx_pf(A.at(i));
        std::cout << "P" << std::endl;
        KYG_mth.mtx_pf(P.at(i));
        std::cout << "h1" << std::endl;
        KYG_mth.vec_pf(h1);
        std::cout << "G_h2" << std::endl;
        KYG_mth.vec_pf(h2);
        std::cout << "G_h" << std::endl;
        KYG_mth.vec_pf(ht);
        std::cout << "w" << std::endl;
        KYG_mth.vec_pf(w);
        */
    
        } 
        hw_cipher_file(fwd_wd, h, w);
    }


    void KEYGEN::hw_cipher_file(std::string fwd_wd,mtx_map &h, int_vec &w)
    {
        std::ofstream h1_CIPHER_File;
        std::ofstream h2_CIPHER_File;
        std::ofstream w_CIPHER_File;
     
        h1_CIPHER_File.open("cipher_file/h1_CIPHER.csv",std::ios::out | std::ios::trunc);
        h2_CIPHER_File.open("cipher_file/h2_CIPHER.csv",std::ios::out | std::ios::trunc);
        w_CIPHER_File.open("cipher_file/w_CIPHER.csv",std::ios::out | std::ios::trunc);
        //CIPHER_File << "K:" << "\n";
        for (int i=0;i<h.size();i++)
        {
            //每個屬性的h1
            for (int j=0;j<h.at(i).at(0).size();j++)
            {
                h1_CIPHER_File << h.at(i).at(0).at(j) << " ";
            }
            h1_CIPHER_File << "\n";
             //每個屬性的h2
            for (int j=0;j<h.at(i).at(0).size();j++)
            {
                
                h2_CIPHER_File << h.at(i).at(1).at(j) << " ";

            }
            h2_CIPHER_File << "\n";
            
        }
        //CIPHER_File << "T:" << "\n";
        for (int i=0;i<w.size();i++)
        {
            
            w_CIPHER_File << w.at(i) << " ";
        }


        
    }
