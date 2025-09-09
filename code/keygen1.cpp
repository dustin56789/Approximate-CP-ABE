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
#include "keygen.h"

MTX_MTH KYG_mtx_mth;
SETUP KYG_st;

typedef std::vector<char> vec_char;
typedef std::vector<std::vector<char>> vec_char_mt;
typedef unsigned char un_char;
typedef std::vector<int> int_vec;
typedef std::vector<std::vector<int>> int_vec_mtx;



void KEYGEN::getvec(int_vec &vec,int q)
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(0,31);
        for (int i=0;i<vec.size();i++)
        {
            vec.at(i)=dist(gen);
        }
    }

int KEYGEN::product_elem (int_vec value_vec, int wide)
    {
        int i_temp=0;
        float f_temp=0;
        for (int i=0;i<value_vec.size();i++)
        {
            i_temp=i_temp+value_vec.at(i);
        }
        if(i_temp<0)
        {
            i_temp=-i_temp;
        }
        f_temp = floor(i_temp/wide);
        i_temp = floor(sqrt(f_temp));
        return i_temp;
    }

void KEYGEN::T_vec(int_vec &vec, int_vec value_vec)
    {
        int size = vec.size();
        int rd_elem = product_elem(value_vec,size);
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist1(rd_elem-10,rd_elem);
        std::uniform_int_distribution<> dist2(0,100);
        for (int j=0;j<size;j++)
        {
            if(j==0)
            {
                vec.at(j)=1;
            }
            else
            {
                if (dist2(gen)>50)
                {
                    vec.at(j)=dist1(gen);
                }
                else
                {
                    vec.at(j)=-dist1(gen);
                }
                
            }
        }

    }
    //P_mtx
    void KEYGEN::P_mtx(int_vec vec, int_vec_mtx &mtx,int_vec value_vec)
    {
        int raw = mtx.size();
        int clm = mtx.at(0).size();
        int rd_elem = product_elem(value_vec,clm);
        int temp =0;
        int_vec mtx_vec(clm,0);
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist1(rd_elem-10,rd_elem);
        for (int i=0;i<raw;i++)
        {
             for (int k=1;k<clm;k++)
            {
                if (vec.at(k)>0)
                {
                    mtx_vec.at(k) = -dist1(gen);
                    temp = temp + mtx_vec.at(k)*vec.at(k);
                }
                else
                {
                    mtx_vec.at(k) = dist1(gen);
                    temp = temp + mtx_vec.at(k)*vec.at(k);
                }
                
            }
            mtx_vec.at(0) = -(temp-value_vec.at(i));
            temp = 0;
            mtx.at(i)=mtx_vec;
            //std::cout << "P_vec_size = " << mtx_vec.size() << std::endl;
        }

    }
void KEYGEN::t_P_gen(std::vector<int> &T, std::map<int, std::vector<std::vector<int>>> &P, int_vec value_vec,int atr_num,int l)
    {
        int raw = value_vec.size();
        //raw size = n
        int clm = l;
        //std::cout << "P_clm = " << clm << std::endl;
        int temp = 0;
        int_vec or_vec(clm,0);
        int_vec_mtx or_mtx(raw,int_vec(clm,0));
        std::random_device rd;
        T_vec(or_vec, value_vec);
        T = or_vec;
        for (int i=0;i<atr_num;i++)
        {
            
            //cout << "test4" << "\n";
            P_mtx(T, or_mtx, value_vec);
            //64 個矩陣的 P
            //std::cout << "or_mtx_size = " << or_mtx.at(0).size() << std::endl;
            P[i]=or_mtx;
            //cout << "test5" << "\n";
        }
        
        //cout << "test6" << "\n";
        
    }



std::vector<int>  KEYGEN::k_2(int_vec inp_vec)
{
        int_vec k2;
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(-3,3);
        for (int i=0;i<inp_vec.size();i++)
        {
            k2.push_back(-(inp_vec.at(i) - dist(gen)));
        }
        return k2;
    }



void KEYGEN::keygen(std::string fwd_wd,int_vec &s,int atr_num,int n,int m,int r,int b,int q,int begin,int end,std::map<int, std::vector<std::vector<int>>> &A,std::map<int, std::vector<std::vector<int>>> &R,std::map<int, std::vector<std::vector<int>>> &h,std::vector<int> &w,std::map<int, std::vector<std::vector<int>>> &P,int_vec &x,int l)
{
    std::cout<<"keygen_start"<<std::endl;
    //int_vec temp_vec(n,0);
    int_vec h1;
    int_vec_mtx h_mtx;
    int_vec_mtx k_mtx;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(2,10);
    for(int i=0;i<A.at(0).size();i++)
    {
        s.push_back(dist(gen));
    }
    int_vec w_bar;
    int_vec wbar1;
    
    std::random_device Grd;
    std::mt19937 Ggen(Grd());
    std::uniform_int_distribution<> Gdist(begin, end+1);
    int w_state = 0;
    //產生密鑰 w_bar
    
    for (int i = 0;i < l;i++)
    {
        int widx = Gdist(Ggen);
        
        if (widx = end + 1)
        {
            wbar1.push_back(0);
        }
        else
        {
            wbar1.push_back((int)pow(2, widx));
        }
        
        
  
    }

    
    
    
    //產生密鑰 w_bar
    if (w_state == 0)
    {
        for (int i=0;i<l;i++)
        {
            if(i<l-1)
            {
                w_bar.push_back(dist(gen));
            }
            else
            {
                w_bar.push_back(1);
            }
                
        }
        w_state++;
    }
    std::cout << "kyg2" << std::endl;
    //std::cout << "A_raw = " << A.at(0).size() << std::endl;
    for(int i=0;i<atr_num;i++)
    {
        
        
        int_vec G_h1;
        int_vec G_h2;
        for (int k = 0;k < l;k++)
        {
            int h1idx = Gdist(Ggen);
            int h2idx = Gdist(Ggen);
  
            if (h1idx = end + 1)
            {
                G_h1.push_back(0);
            }
            else
            {
                G_h1.push_back((int)pow(2, h1idx));
            }
            if (h2idx = end + 1)
            {
                G_h2.push_back(0);
            }
            else
            {
                G_h2.push_back((int)pow(2, h2idx));
            }


        }
      
        int_vec_mtx G_P = KYG_mtx_mth.int_mtx(n, l, q);

        int_vec Pw = KYG_mtx_mth.mtx_vec_muilt(G_P, wbar1);
        int_vec Ah1 = KYG_mtx_mth.mtx_vec_muilt(A.at(i), G_h1);
        int_vec Gz = KYG_mtx_mth.vec_sub(Pw,Ah1);
        int value;
        int_vec z;;
        for (int k = 0;k < Gz.size();k++)
        {
            for (int j = end;j>=begin;j--)
            {
                z.push_back(Gz.at(k) / (int)pow(2,j));
                value = Gz.at(k) % (int)pow(2,j);
            }
        }
        int_vec_mtx RI = KYG_mtx_mth.trap_extend(R.at(i));
        G_h2 = KYG_mtx_mth.mtx_vec_muilt(RI,z);
        int_vec G_h = KYG_mtx_mth.vec_add(G_h1, G_h2); 
        int_vec Ah2 = KYG_mtx_mth.mtx_vec_muilt(RI, G_h);
        int sPw1 = KYG_mtx_mth.vec_muilt(s,Pw);
        int sAh2 = KYG_mtx_mth.vec_muilt(s,Ah2);
        std::cout << "sPw13 == sAh2:" << std::endl;
        if (sPw1 == sAh2)
        {
            std::cout << "right" << std::endl;
        }
        else {
            std::cout << "no" << std::endl;
        }

        //std::cout << "atr:";
        // //std::cout << i << " ";
        // //temp 為 r + m 的向量
        // //pre_samp(int_vec_mtx trapdoor, int img_size, int pre_img_size, int q)
        //std::cout << "test2" << std::endl;
        h1 =KYG_st.pre_samp(R.at(i),n*(end-begin), n * (end - begin) + m, q);
        h_mtx.push_back(G_h1);
        h_mtx.push_back(G_h2);
        //h_mtx 包含h'與h"
        h[i]= h_mtx;
        //temp_vec = A(h'+h")
        int_vec Ah = KYG_mtx_mth.mtx_vec_muilt(A.at(i),KYG_mtx_mth.vec_add(h.at(i).at(0),h.at(i).at(1)));
        int_vec sA = KYG_mtx_mth.vec_mtx_muilt(s,A.at(i));
        int sAh = KYG_mtx_mth.vec_muilt(sA,KYG_mtx_mth.vec_add(h.at(i).at(0),h.at(i).at(1)));
        //std::cout<<"temp_size"<<std::endl;
        //std::cout<<temp_vec.size()<<std::endl;
        //std::cout<<"temp_vec:";
        //KYG_mtx_mth.vec_pf(temp_vec);
        int temp = 0;
        for(int i=0;i< Ah.size();i++)
        {
            temp = temp+abs(Ah.at(i))/ Ah.size();

        }
        //std::cout<<"temp/l"<<std::endl;
        //每個P*T的單元
        temp = temp/l;
        //std::cout<<"temp:";
        //std::cout<<temp<<std::endl;
        //temp取根號高斯數
        int elem = floor(sqrt(temp));
        //l-1個元素
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(elem-100,elem+100);
            
            
            
            //判斷Ah元素正負決定P行元素正負
            int_vec_mtx P_temp;
            //建立P_MTX
            //std::cout<<"test2"<<std::endl;
            for(int i=0;i< Ah.size();i++)
            {
                
                //std::cout << "vec:";
                //std::cout << i << " ";
                //std::cout<<"testp1"<<std::endl;
                if (Ah.at(i) < 0)
                {
                    //std::cout<<"testp2"<<std::endl;
                    //std::cout<<"psv"<<std::endl;
                    int_vec P_elem;
                    int new_value;
                    int temp_vl=0;
                    for (int j=0;j<l;j++)
                    {
                       //std::cout<<"testp3"<<std::endl;
                       
                       if (j<l-1)
                        {
                            P_elem.push_back(-dist(gen));
                            temp_vl = temp_vl+(P_elem.at(j)*w_bar.at(j));
                        }
                        else{
                            //std::cout<<"temp_v1"<<std::endl;
                            //std::cout<<temp_vl<<std::endl;
                            P_elem.push_back(Ah.at(i)-temp_vl);
                        }
                        
                    }
                    new_value = KYG_mtx_mth.vec_muilt(P_elem, w_bar);
                    P_temp.push_back(P_elem);
                }
                else if(Ah.at(i) > 0)
                {
                    
                    //std::cout<<"neg"<<std::endl;
                    int_vec P_elem;
                    int new_value;
                    int temp_vl=0;
                    for (int j=0;j<l;j++)
                    {
                        
                        //std::cout << "l:";
                        //std::cout << j << " ";
                        if (j<l-1)
                        {
                            P_elem.push_back(dist(gen));
                            temp_vl = temp_vl+(P_elem.at(j)* w_bar.at(j));
                        }
                        else{
                            //Ttemp值扣掉l-1個元素後剩下的值為P行元素最後一個值
                            //std::cout<<"temp_v1"<<std::endl;
                            //std::cout<<temp_vl<<std::endl;
                            P_elem.push_back(Ah.at(i)-temp_vl);
                                                       
                        }
                        new_value = KYG_mtx_mth.vec_muilt(P_elem, w_bar);
                        
                        
                    };
                    P_temp.push_back(P_elem);
                }
                
            }
            
            int_vec temp_vec2 = KYG_mtx_mth.mtx_vec_muilt(P_temp, w_bar);
            P[i] = G_P;
            w = w_bar;
            int_vec sP = KYG_mtx_mth.vec_mtx_muilt(s,P.at(i));
            


            
            int sPw = KYG_mtx_mth.vec_muilt(sP,w);
            int_vec k_vec = KYG_mtx_mth.vec_add(h.at(i).at(0),h.at(i).at(1));
            //KYG_mtx_mth.vec_pf(k_vec);
            //std::cout << "KYG_p_temp:" << std::endl;
            //KYG_mtx_mth.int_mtx_pf(P_temp);
            //std::cout << "KYG_T_temp:" << std::endl;
            //KYG_mtx_mth.vec_pf(T_temp);
            //std::cout << "sPt" << std::endl;
            //DE_mtx_mth.vec_pf(temp1);
            //std::cout << sP << std::endl;
            //std::cout << "sAk" << std::endl;
            //DE_mtx_mth.vec_pf(temp2);
            //std::cout << sA << std::endl;
            //std::cout << "T" << std::endl;
            //KYG_mtx_mth.vec_pf(T);
            /*if(sPw == sAh)
            {
                std::cout << "right" << std::endl;
            }
            else{
                std::cout << "no" << std::endl;
            }
            hw_cipher_file(fwd_wd,h,w);*/
            
            //std::cout << "A.at(i)clm = " << temp_vec.size() << std::endl;
            //std::cout << temp_vec.size() << std::endl;
            //t_P_gen(T,P,temp_vec,atr_num,l);

            //vec_pf(T);
            //int_mtx_pf(P.at(i));


            
            ///////////輸出K1,K2
            /*
            std::cout << "ATR:" << i << std::endl;
            std::cout << "ORIGIN_K1:" << std::endl;
            KYG_mtx_mth.vec_pf(K.at(i).at(0));
            std::cout << "ORIGIN_K2:" << std::endl;
            KYG_mtx_mth.vec_pf(K.at(i).at(1));
            */
            ////////////


            ///////////輸出T

            
        } 
    
        std::ofstream P_file;
        P_file.open("cipher_file/P_file.csv",std::ios::in| std::ios::trunc);
        get_file(P,P_file);
        getvec(x,q);
        //std::cout << std::endl;
        //std::cout<<"keygen_end"<<std::endl;
    }

    void KEYGEN::get_file(std::map<int, std::vector<std::vector<int>>> Map, std::ofstream& file)
    {


        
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

    void KEYGEN::hw_cipher_file(std::string fwd_wd,std::map<int, std::vector<std::vector<int>>> &h, int_vec &w)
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
            //每個屬性的k1
            for (int j=0;j<h.at(i).at(0).size();j++)
            {
                h1_CIPHER_File << h.at(i).at(0).at(j) << " ";
            }
            h1_CIPHER_File << "\n";
             //每個屬性的k2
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
