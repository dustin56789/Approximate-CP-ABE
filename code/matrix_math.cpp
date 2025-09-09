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




    
    //輸出vec_matrix
    void MTX_MTH::mtx_pf(int_mtx mtx)
    {
        for ( int i = 0 ;i < mtx.size(); i++)
        {
            for ( int j = 0; j < mtx[i].size(); j++)
            {
                std::cout << mtx.at(i).at(j) << ' ';
            }
            std::cout << '\n';

        }
    }
    //輸出intvec矩陣
    int_mtx MTX_MTH::mtx_gen(int n, int r, int q)
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(0,q-1);
        int_mtx int_matrix(n, std::vector<int>(r, 0));
        for ( int i = 0 ;i < n; i++)
        {
            for ( int j = 0; j < r; j++)
            {
                int_matrix.at(i).at(j) = dist(gen);
            }

        }
        return int_matrix;
    }
    
    //矩陣串接
    int_mtx MTX_MTH::mtx_con(int_mtx fw_mtx, int_mtx bw_mtx)
    {
        unsigned raw = fw_mtx.size();
        unsigned raw2 = bw_mtx.size();
        std::cout << raw << std::endl;
        std::cout << raw2 << std::endl;
        unsigned bw_mtx_clm = bw_mtx.at(0).size();
        std::vector<std::vector<int>> con_mtx = fw_mtx;
        for (unsigned i=0;i<raw;i++)
        {
            for (unsigned j=0;j<bw_mtx_clm;j++)
            {
                //std::cout << "con" << std::endl;
                con_mtx.at(i).push_back(bw_mtx.at(i).at(j));
            }
        }
        std::cout << "condown" << std::endl;
        return con_mtx; 
    }
    //矩陣反轉
    int_mtx MTX_MTH::mtx_tran(int_mtx inp_mtx)
    {
        unsigned raw = inp_mtx.size();
        unsigned clm = inp_mtx.at(0).size();
        int_mtx tran_mtx(clm, std::vector<int>(raw, 0));
        for (unsigned i=0;i<clm;i++)
        {
            for (unsigned j=0;j<raw;j++)
            {
                tran_mtx.at(i).at(j) = inp_mtx.at(j).at(i);
            }
        }
        return tran_mtx;
    }
    //mtx_muilt矩陣乘法
    int_mtx MTX_MTH::mtx_muilt(int_mtx fw_mtx, int_mtx bw_mtx)
    {
        unsigned fw_raw = fw_mtx.size();
        unsigned fw_clm = fw_mtx.at(0).size();
        unsigned bw_raw = bw_mtx.size();
        unsigned bw_clm = bw_mtx.at(0).size();
        unsigned mid_num = 0;
        unsigned tran_raw = 0;
        unsigned tran_clm = 0;
        if(fw_clm != bw_raw)
        {
            std::cout << "please input right mtx";
        }
        if(fw_clm == bw_raw)
        {
            mid_num = fw_clm;
            tran_raw = fw_raw;
            tran_clm = bw_clm;
            
        }
       
        int_mtx muilt_mtx(tran_raw, std::vector<int>(tran_clm, 0));
       
        for (unsigned i=0;i<tran_raw;i++)
        {
            for (unsigned j=0;j<tran_clm;j++)
            {
                int tmp = 0;
                for (unsigned k=0;k<mid_num;k++)
                {
                    
                    tmp=tmp+fw_mtx.at(i).at(k)*bw_mtx.at(k).at(j);          
                }   
                muilt_mtx.at(i).at(j) = tmp;
            }
        }
        return muilt_mtx;  
    }
    //矩陣減法
    int_mtx MTX_MTH::mtx_sub(int_mtx fw_mtx, int_mtx bw_mtx)
    {
        unsigned raw = fw_mtx.size();
        unsigned clm = fw_mtx.at(0).size();
        int_mtx oup_mtx(raw, std::vector<int>(clm, 0));
        for (unsigned i=0;i<raw;i++)
        {
            for (unsigned j=0;j<clm;j++)
            {
                //std::cout << "sub" << std::endl;
                oup_mtx.at(i).at(j) = fw_mtx.at(i).at(j)-bw_mtx.at(i).at(j);
            }
        }
        return oup_mtx;
    }
    //矩陣加法
    int_mtx MTX_MTH::mtx_add(int_mtx fw_mtx, int_mtx bw_mtx)
    {
        unsigned raw = fw_mtx.size();
        unsigned clm = fw_mtx.at(0).size();
        int_mtx oup_mtx(raw, std::vector<int>(clm, 0));
        for (unsigned i=0;i<raw;i++)
        {
            for (unsigned j=0;j<clm;j++)
            {
                oup_mtx.at(i).at(j) = fw_mtx.at(i).at(j)+bw_mtx.at(i).at(j);
            }
        }
        return oup_mtx;
    }
    //隨機向量
   int_vec MTX_MTH::vec_gen(int n, int q)
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(0,q-1);
        std::vector<int> oup_vec(n,0); 
        for (int i=0;i<n;i++)
        {
            oup_vec.at(i) = dist(gen);
        }
        return oup_vec;
    }
    //向量加法
    int_vec MTX_MTH::vec_add(int_vec fw_vec, int_vec bw_vec)
    {
        int size = fw_vec.size();
        int_vec oup_vec;
        for (int i=0;i<size;i++)
        {
            oup_vec.push_back(fw_vec.at(i)+bw_vec.at(i));
        }
        return oup_vec;
    }
    //向量減法
    int_vec MTX_MTH::vec_sub(int_vec fw_vec, int_vec bw_vec)
    {
        unsigned size = fw_vec.size();
        int_vec oup_vec(size,0);
        for (unsigned i=0;i<size;i++)
        {
            oup_vec.at(i)=fw_vec.at(i)-bw_vec.at(i);
        }
        return oup_vec;
    }
    //輸出向量
    void MTX_MTH::vec_pf(int_vec inp_vec)
    {
        for(unsigned i=0;i<inp_vec.size();i++)
        {
            std::cout << inp_vec.at(i) << ' ';
        }
        std::cout << '\n';
    }
    void MTX_MTH::vec_pf_str(int_vec &inp_vec)
    {
        for(unsigned i;i< inp_vec.size();i++)
        {
            std::cout << inp_vec.at(i) << ' ';
        }
        std::cout << '\n';
    }
    //矩陣x向量乘法
    int_vec MTX_MTH::mtx_vec_muilt(int_mtx fw_mtx,int_vec bw_vec)
    {
        unsigned raw = fw_mtx.size();
        unsigned clm = fw_mtx.at(0).size();
        int_vec oup_vec(raw,0); 
        for (unsigned i=0;i<raw;i++)
        {
            int temp = 0;
            for (unsigned j=0;j<clm;j++)
            {
                temp=temp+fw_mtx.at(i).at(j)*bw_vec.at(j);
            }
            oup_vec.at(i) = temp;
        }
        return oup_vec;
    }
    //向量x矩陣乘法
    int_vec MTX_MTH::vec_mtx_muilt(int_vec fw_vec, int_mtx bw_mtx)
    {
        int_vec oup_vec;
        int temp=0;
        int_mtx new_mtx = mtx_tran(bw_mtx);
        int raw = new_mtx.size();
        int clm = new_mtx.at(0).size();
        for (int i=0;i<raw;i++)
        {
            for (int j=0;j<clm;j++)
            {
                temp = temp+fw_vec.at(j)*new_mtx.at(i).at(j);
            }
            oup_vec.push_back(temp);
            temp = 0;
        }
        return oup_vec;
    }
    //向量x向量
    int MTX_MTH::vec_muilt(int_vec fw_vec, int_vec bw_vec)
    {
        int oup = 0;
        //std::cout << "oup:";
        for (int i=0;i<fw_vec.size();i++)
        {
            oup=oup+fw_vec.at(i)*bw_vec.at(i);
            //std::cout << oup << " ";
        }
        return oup;
    }
    //純量x向量
    int_vec MTX_MTH::scalr_vec_muilt(int scal, int_vec vec)
    {
        int_vec oup;
        for (int i=0;i<vec.size();i++)
        {
            oup.push_back(scal*vec.at(i));
        }
        return oup;
    }
    //trapdoor_extend : unit matrix extend
    int_mtx MTX_MTH::trap_extend(int_mtx trapdoor)
    {
        unsigned clm = trapdoor.at(0).size();
        int_mtx ext_trapdoor = trapdoor;
        for (unsigned i=0;i<clm;i++)
        {
            std::vector<int> unit_vec(clm,0);
            unit_vec.at(i) = 1;
            ext_trapdoor.push_back(unit_vec);
        }
        return ext_trapdoor;
    }
    //隨機排列int元素
    int_vec MTX_MTH::rand_sort_vec (int_vec inp_vec)
    {
        int_vec oup_vec;
        int_vec temp_vec = inp_vec;
        int_vec::iterator position;
        unsigned temp;
        std::random_device rd;
        std::mt19937 gen(rd());
        //從最大的位置量隨基
        for (unsigned i=inp_vec.size();i>0;i--)
        {
            std::uniform_int_distribution<> dist(0,i-1);
            temp = dist(gen);
            position = temp_vec.begin()+temp;
            oup_vec.push_back(*position);
            temp_vec.erase(position);
        }
        return oup_vec;
    }
    //隨機排列vec(int)元素
    int_mtx MTX_MTH::rand_sort_mtx (int_mtx inp_mtx)
    {
        int raw = inp_mtx.size();
        int clm = inp_mtx.at(0).size();
        //int_vec vec(clm,0);
        int_mtx oup_mtx;
        int_mtx temp_mtx = inp_mtx;
        int_mtx::iterator it;
        //int_vec::iterator position;
        int temp=0;
        std::random_device rd;
        std::mt19937 gen(rd());
        for (unsigned i=raw;i>0;i--)
        {
            std::uniform_int_distribution<> dist(0,i-1);
            temp = dist(gen);
            oup_mtx.push_back(temp_mtx.at(temp));
            it = temp_mtx.begin()+temp;
            temp_mtx.erase(it);
        }
        return oup_mtx;
    }

