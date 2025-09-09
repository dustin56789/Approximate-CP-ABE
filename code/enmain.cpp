
#ifndef _MAIN_
#define _MATH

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
#include <string>
#include <sstream>
#include <stack>
#include <sys/stat.h>
#include <filesystem>
#include <fstream>

#include "keygen.h"
#include "encrypt.h"
#include "decrypt.h"
#include "setup.h"
#include "matrix_math.h"

#endif


SETUP MN_st;
KEYGEN MN_kyg;
ENCRYPT MN_enc;
DECRYPT MN_dec;
MTX_MTH MN_mth;





//173BFCD87B330D300DDB1265AFA94752
//16進位字元轉10進位int值
int hex_to_dec(char num_str)
{
    int dec_num;
    if(num_str == '0')
    {
        dec_num = 0;
    }
    else if(num_str == '1')
    {
        dec_num = 1;
    }
    else if(num_str == '2')
    {
        dec_num = 2;
    }
    else if(num_str == '3')
    {
        dec_num = 3;
    }
    else if(num_str == '4')
    {
        dec_num = 4;
    }
    else if(num_str == '5')
    {
        dec_num = 5;
    }
    else if(num_str == '6')
    {
        dec_num = 6;
    }
    else if(num_str == '7')
    {
        dec_num = 7;
    }
    else if(num_str == '8')
    {
        dec_num = 8;
    }
    else if(num_str == '9')
    {
        dec_num = 9;
    }
    else if(num_str == 'A')
    {
        dec_num = 10;
    }
    else if(num_str == 'B')
    {
        dec_num = 11;
    }
    else if(num_str == 'C')
    {
        dec_num = 12;
    }
    else if(num_str == 'D')
    {
        dec_num = 13;
    }
    else if(num_str == 'E')
    {
        dec_num = 14;
    }
    else if(num_str == 'F')
    {
        dec_num = 15;
    }
    return dec_num;
}


//字串16進位10進位int
int hex_to_int(std::string num)
{
    int value = 0;
    std::stack<char> str_stk;
    char item;
    for (int i = 0;i < num.size();i++)
    {
        str_stk.push(num[i]);
    }
    for (int i = 0;i < num.size();i++)
    {
        std::cout << i << std::endl;
        std::cout << hex_to_dec(str_stk.top()) << std::endl;
        value = value + hex_to_dec(str_stk.top()) * pow(16, i);
        str_stk.pop();
    }

    return value;
}

//取得檔案大小
std::uintmax_t get_size(std::string file_path)
{

    std::error_code ec{};
    std::uintmax_t size = std::filesystem::file_size(file_path, ec);
    if (ec == std::error_code{})
        std::cout << "size of file '" << file_path << "' = " << size << std::endl;
    else
        std::cout << "Error accessing file '" << file_path << "' message: " << ec.message() << std::endl;
    return size;
}


int main(int argc,char *argv[])
{


    int begin,end,n,m,r,l,b,q,atr_num;
    int_vec T_vec;
    int_mtx P_mtx;

    mtx_map A;
    mtx_map R;
    mtx_map h;
    int_vec w;
    mtx_map P;
    int_vec s;
    int_vec coe_vec;
    int_vec x;
    int_mtx auth_mtx;
    
    std::string fwd_wd = "HEVC";
    std::string fwd_sec0 = "sec0";



    int_vec n_pm = {64,128,256,512,1024};
    int_vec begin_pm = {0,4,8,12,16};
    int_vec end_pm = {16,24,32};
    int_vec q_pm = {16,32,64};
    int_vec atr_num_pm = {32,48,64,80,96};

    n = 3;
    begin = begin_pm.at(0);
    end = 2;//決定G行非零元素數量與指數
    b = 2;//G 中冪運算元素的底數
    q = q_pm.at(0);//取樣的範圍
    atr_num = 8;//需與存取矩陣列數相同
    m = 2;
    r = n+(end-begin);
    l = m + n * (end - begin+1);
    
    std::string num = argv[1];
   
    int value = hex_to_int(num);
    std::cout << "value" << std::endl;
    std::cout << value << std::endl;
    

  
    vec_map sc1_C1;
    vec_map  sc1_C2;
    int decrypt_value0 = 0;
    std::cout << "setup_start" << std::endl;
    clock_t setup_start_t = clock();
    MN_st.setup(atr_num,n,m,r,b,q,begin,end,A,P,R,x);
    clock_t setup_end_t = clock();
    std::cout << "setup_end" << std::endl;
    double setup_t = (((double)(setup_end_t - setup_start_t)) / CLOCKS_PER_SEC);

    std::cout << "keygen_start" << std::endl;
    clock_t keygen_start_t = clock();
    MN_kyg.keygen(fwd_wd,s,atr_num,n,m,r,b,q,begin,end,b,A,R,h,w,P,x,l);
    clock_t keygen_end_t = clock();
    std::cout << "keygen_end" << std::endl;

    double keygen_t = (((double)(keygen_end_t - keygen_start_t)) / CLOCKS_PER_SEC);

    

    std::cout << "sec1_encrypt_start" << std::endl;
    clock_t encrypt_start_t = clock();
    
    MN_enc.atr_encrypt(l,atr_num,coe_vec,auth_mtx,A,P,s,sc1_C1,sc1_C2,value,n,q);
    clock_t encrypt_end_t = clock();
    std::cout << "sec1_encrypt_end" << std::endl;

    double encrypt_t = (((double)(encrypt_end_t - encrypt_start_t)) / CLOCKS_PER_SEC);
 
 
  
    std::ofstream size_table;
    size_table.open("size_table.csv", std::ios::out);
    size_table << n << ',' << atr_num << ',' << "\n";
    size_table << "PK" << ',' << "MSK" << ',' << "SK" << ',' << "CT" << ',' << "KEYGEN(s)" << ',' << "ENCRYPT(s)" << "\n";
    
    
    std::string c1_name = "cipher_file/C1.csv";
    std::string c2_name = "cipher_file/C2.csv";
  
    size_t SK = get_size("cipher_file/h1_CIPHER.csv") + get_size("cipher_file/h2_CIPHER.csv")+ get_size("cipher_file/w_CIPHER.csv");
    size_t CT = get_size(c1_name) + get_size(c2_name);
    size_t MSK = get_size("cipher_file/MSK_file.csv");
    size_t PK = get_size("cipher_file/A_file.csv") + get_size("cipher_file/P_file.csv");

    size_table << PK << ',' << MSK << ',' << SK << ',' << CT << ',' << keygen_t << ',' << encrypt_t << "\n";
    size_table.close();
    
    

    
}