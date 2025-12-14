#pragma once

#include "cryptopp/sha3.h"
#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <random>
#include <algorithm>

class message{
private:
    std::vector<char> s_table[26] = {{'a', 'A', '@'},{'b', 'B'},{'c','C'},{'d','D'},{'e','E'},{'f','F'},{'g','G'},{'h','H'},
                                     {'i','I','1','!',':',';'},{'j','J'},{'k','K'},{'l','L','|'},{'m','M'},{'n','N'},
                                     {'o','O','0'},{'p','P'},{'q','Q'},{'r','R'},{'s','S','$'},{'t','T'},{'u','U','4'},
                                     {'v','V'},{'w','W'},{'x','X'},{'y','Y'},{'z','Z'}};

    std::uniform_int_distribution<int> d_array[3] = {std::uniform_int_distribution<int>(0,1),
                                                     std::uniform_int_distribution<int>(0,2),
                                                     std::uniform_int_distribution<int>(0,5)};

    std::mt19937 mt;
public:
    std::string init_msg;

    std::string alter();
    std::string concat_num(int num);

    message();
};

struct collision{
    std::string first;
    std::string second;

    void reset();
};

class random_search{
private:
    CryptoPP::SHA3_256 hash_f;

    message target;
    CryptoPP::byte trg_hash[32];
    uint16_t cmp_trg;

    bool trial(const std::string& candidate); 
public:
    void set_target(const std::string& trg);

    //ensure that 'to' has enough space! (32 bytes)
    void get_trg_hash(CryptoPP::byte* to);

    void search_inc(std::vector<std::string>& to, std::vector<int>& counter_v, int iter, int fuse = 1<<20);
    void search_alt(std::vector<std::string>& to, std::vector<int>& counter_v, int iter, int fuse = 1<<20);
};

class birthday_attack{
private:
    CryptoPP::SHA3_256 hash_f;

    message target;
    CryptoPP::byte trg_hash[32];

    std::map<uint32_t, std::string>* mp;
    bool trial(const std::string& candidate, uint32_t& cmp_cand); 
public:
    void set_target(const std::string& trg);

    //ensure that 'to' has enough space! (32 bytes)
    void get_trg_hash(CryptoPP::byte* to);

    void search_inc(collision& to, std::vector<int>& counter_v, int fuse = 1<<20);
    void search_alt(collision& to, std::vector<int>& counter_v, int fuse = 1<<20);

    birthday_attack();
    ~birthday_attack();
};