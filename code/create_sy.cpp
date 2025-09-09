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
#include "create_sy.h"




typedef std::vector<char> vec_char;
typedef std::vector<std::vector<char>> vec_char_mt;
typedef unsigned char un_char;
typedef std::vector<int> int_vec;
typedef std::vector<std::vector<int>> int_vec_mtx;

//173BFCD87B330D300DDB1265AFA94752

int CREATE_SY::hex_to_dec(char num_str)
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

int CREATE_SY::dec_value(int num, int bit)
{
    int value;
    if(bit == 0)
    {
        value = pow(16,7);
    }
    else if(bit == 1)
    {
        value = pow(16,6);
    }
    else if(bit == 2)
    {
        value = pow(16,5);
    }
    else if(bit == 3)
    {
        value = pow(16,4);
    }
    else if(bit == 4)
    {
        value = pow(16,3);
    }
    else if(bit == 5)
    {
        value = pow(16,2);
    }
    else if(bit == 6)
    {
        value = pow(16,1);
    }
    else if(bit == 7)
    {
        value = pow(16,0);
    }
    return num*value;
}

void CREATE_SY::hex_opr(std::vector<int> &dec_total,std::string num)
{
    for (int i=0;i<num.size();i++)
    {
        if(i<8)
        {
            //std::cout << i << std::endl;
           //std::cout << hex_to_dec(num[i]) << std::endl;
            dec_total.at(0)=dec_total.at(0)+dec_value(hex_to_dec(num[i]),i);
        }
        else if(i>=8 && i<16)
        {
            //std::cout << i << std::endl;
            //std::cout << hex_to_dec(num[i]) << std::endl;
            dec_total.at(1)=dec_total.at(1)+dec_value(hex_to_dec(num[i]),i-8);
        }
        else if(i>=16 && i<24)
        {
            //std::cout << i << std::endl;
            //td::cout << hex_to_dec(num[i]) << std::endl;
            dec_total.at(2)=dec_total.at(2)+dec_value(hex_to_dec(num[i]),i-16);
        }
        else if(i>=24 && i<32)
        {
            //std::cout << i << std::endl;
            //std::cout << hex_to_dec(num[i]) << std::endl;
            dec_total.at(3)=dec_total.at(3)+dec_value(hex_to_dec(num[i]),i-24);
        }
        else if(i>=32 && i<40)
        {
            //std::cout << i << std::endl;
            //std::cout << hex_to_dec(num[i]) << std::endl;
            dec_total.at(4)=dec_total.at(4)+dec_value(hex_to_dec(num[i]),i-32);
        }
        else if(i>=40 && i<48)
        {
            //std::cout << i << std::endl;
            //std::cout << hex_to_dec(num[i]) << std::endl;
            dec_total.at(5)=dec_total.at(5)+dec_value(hex_to_dec(num[i]),i-40);
        }
        else if(i>=48 && i<56)
        {
            //std::cout << i << std::endl;
            //td::cout << hex_to_dec(num[i]) << std::endl;
            dec_total.at(6)=dec_total.at(6)+dec_value(hex_to_dec(num[i]),i-48);
        }
        else
        {
            //std::cout << i << std::endl;
            //std::cout << hex_to_dec(num[i]) << std::endl;
            dec_total.at(7)=dec_total.at(7)+dec_value(hex_to_dec(num[i]),i-56);
        }
    }
}
