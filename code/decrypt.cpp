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
#include <sstream>
#include <string>
#include "decrypt.h"


MTX_MTH DE_mtx_mth;

typedef std::vector<char> vec_char;
typedef std::vector<std::vector<char>> vec_char_mt;
typedef unsigned char un_char;
typedef std::vector<int> int_vec;
typedef std::vector<std::vector<int>> int_vec_mtx;

void DECRYPT::real_decrypt(int atr_num, int_vec &coe_vec,vec_map &C1,vec_map &C2,vec_map h1,vec_map h2, int_vec &w, int &decrypt_value)
    {
        std::cout<<"decrypt_start"<<std::endl;
        int c1temp;
        int c2temp;
        int_vec h;
        int tempfinal2 = 0;
        int_vec temp4;
        int_vec test(5,0);

        for (int i=0;i<atr_num;i++)
        {
            int tempfinal = 0;
            h = DE_mtx_mth.vec_add(h1.at(i), h2.at(i));
            c1temp=DE_mtx_mth.vec_muilt(C1.at(i), h);
            c2temp=DE_mtx_mth.vec_muilt(C2.at(i),w);
            tempfinal = tempfinal + c1temp + c2temp;
            tempfinal2 = tempfinal2 + coe_vec.at(i)*tempfinal;

        }
        decrypt_value = tempfinal2/w.at(0);



        //std::cout<<"test:"<<std::endl;
        //DE_mtx_mth.vec_pf(test);
        std::cout<<"decrypt_value:";
        std::cout << decrypt_value << std::endl;
        std::cout << std::endl;
        std::cout<<"decrypt_end"<<std::endl;
    }

void DECRYPT::scv_to_data(std::string T_FILE_NAME,std::string COE_FILE_NAME,std::string K1_FILE_NAME,std::string K2_FILE_NAME,std::string C1_FILE_NAME,std::string C2_FILE_NAME,std::map<int, std::vector<int>> &C1,std::map<int, std::vector<int>> &C2,std::map<int, std::vector<int>> &K1,std::map<int, std::vector<int>> &K2,int_vec &T,int_vec &coe)
{
    
    std::ifstream T_File("cipher_file/"+ T_FILE_NAME,std::ios::in);
    std::ifstream COE_File("cipher_file/" + COE_FILE_NAME,std::ios::in);
    std::ifstream K1_File("cipher_file/" + K1_FILE_NAME,std::ios::in);
    std::ifstream K2_File("cipher_file/" + K2_FILE_NAME,std::ios::in);
    std::ifstream C1_File("cipher_file/" + C1_FILE_NAME,std::ios::in);
    std::ifstream C2_File("cipher_file/"+C2_FILE_NAME,std::ios::in);
    std::string line;
    std::string elem;
    std::vector<int> vec_elem;
    int int_elem;
    int atr_num = 8;
    int i=0;
    while(getline(C1_File,line))
    {
        std::stringstream ss(line);
        
        while(getline(ss,elem,' '))
        {
            int_elem = std::stoi(elem);
            vec_elem.push_back(int_elem);
            //std::cout << "C1TEST" << std::endl;
        }
        C1[i] = vec_elem;
        vec_elem.clear();
        i++;
    }
    i=0;
    while(getline(C2_File,line))
    {
        std::stringstream ss(line);
        
        while(getline(ss,elem,' '))
        {
            int_elem = std::stoi(elem);
            vec_elem.push_back(int_elem);
            //std::cout << "C2TEST" << std::endl;
        }
        C2[i] = vec_elem;
        vec_elem.clear();
        i++;
    }
    i=0;
    while(getline(K1_File,line))
    {
        std::stringstream ss(line);
        //std::cout << "line:" << std::endl;
        //std::cout << line << std::endl;
        
        while(getline(ss,elem,' '))
        {
            
            int_elem = std::stoi(elem);
            vec_elem.push_back(int_elem);
            //std::cout << "K1TEST" << std::endl;
        }
        K1[i] = vec_elem;
        vec_elem.clear();
        i++;
    }
    i=0;
    while(getline(K2_File,line))
    {
        std::stringstream ss(line);
        
        while(getline(ss,elem,' '))
        {
            int_elem = std::stoi(elem);
            vec_elem.push_back(int_elem);
            std::cout << int_elem << " ";
            //std::cout << "K2TEST" << std::endl; 
        }
        K2[i] = vec_elem;
        vec_elem.clear();
        i++;
    }
    while(getline(T_File,line))
    {
        std::stringstream ss(line);
        while(getline(ss,elem,' '))
        {
            int_elem = std::stoi(elem);
            T.push_back(int_elem);
            //std::cout << "TTEST" << std::endl;
        }
    }

    while(getline(COE_File,line))
    {
        std::stringstream ss(line);
        //std::cout << "line:" << std::endl;
        //std::cout << line << std::endl;
        while(getline(ss,elem,' '))
        {
             
            //std::cout << "COETEST" << std::endl;
            int_elem = std::stoi(elem);
            coe.push_back(int_elem);
                
        }
    }
}