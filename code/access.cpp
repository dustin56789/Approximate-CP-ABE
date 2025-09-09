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
#include <fstream>
#include <sstream>
#include "access.h"





//自acs_mtx取 acsmtx
//總共有8,16,32,64,128_acs_mtx
//對應8,16,32,64,128個屬性
void ACCESS::get_auth_mtx2(int_mtx& auth_mtx, int atr_num)
{
    
    std::ifstream acs_File("acsmtx/8_acsmtx.csv", std::ios::in);
    std::string line;
    std::string elem;
    std::vector<int> vec_elem;
    int int_elem;

    if (atr_num != 0)
    {

        while (getline(acs_File, line))
        {
            ;
            std::stringstream ss(line);
            //std::cout << "C1_TEST" << std::endl;
            while (getline(ss, elem, ','))
            {
                int_elem = std::stoi(elem);
                //std::cout << "auth_start4" << std::endl;
                vec_elem.push_back(int_elem);
                //std::cout << "C1TEST" << std::endl;
            }
            auth_mtx.push_back(vec_elem);
            vec_elem.clear();
        }
    }
}

//依據
void ACCESS::get_coe2(int_vec & coe_vec, int atr_num)
{
    int_vec coe_orn(atr_num, 0);
    if (atr_num == 8)
    {
        coe_orn.at(0) = 1;
        coe_orn.at(2) = 1;
    }
    else if (atr_num == 16)
    {
        coe_orn.at(0) = 1;
        coe_orn.at(4) = 1;
    }
    else if (atr_num == 32)
    {
        coe_orn.at(0) = 1;
        coe_orn.at(2) = 1;
        coe_orn.at(10) = 1;
    }
    else if (atr_num == 64)
    {
        coe_orn.at(0) = 1;
        coe_orn.at(2) = 1;
        coe_orn.at(10) = 1;
    }
    else
    {
        coe_orn.at(32) = 1;
        coe_orn.at(34) = 1;
        coe_orn.at(40) = 1;
        coe_orn.at(42) = 1;
    }
    coe_vec = coe_orn;

}

/*int main()
{
    int n=8;
    int_vec coe(n,0);
    int_vec_mtx auth_mtx;
    access_py(n,1024,auth_mtx);
    find_coe(auth_mtx,coe);
    test(auth_mtx,coe);
}
*/