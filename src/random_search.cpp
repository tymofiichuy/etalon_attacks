#include "attack_model.hpp"

using namespace std;
using namespace CryptoPP;

void random_search::set_target(const string& trg){
    target.init_msg = trg;

    hash_f.Restart();
    hash_f.Update(reinterpret_cast<const CryptoPP::byte*>(target.init_msg.data()), target.init_msg.size());
    hash_f.Final(trg_hash);

    memcpy(&cmp_trg, &trg_hash[30], sizeof(cmp_trg));
}

void random_search::get_trg_hash(CryptoPP::byte* to){
    memcpy(to, trg_hash, SHA3_256::DIGESTSIZE);
}

bool random_search::trial(const string& candidate){
    if(target.init_msg.empty()){
        throw runtime_error("empty message");
    }

    uint16_t cmp_cand;
    CryptoPP::byte cand_hash[32];

    hash_f.Restart();
    hash_f.Update(reinterpret_cast<const CryptoPP::byte*>(candidate.data()), candidate.size());
    hash_f.Final(cand_hash);

    memcpy(&cmp_cand, &cand_hash[30], sizeof(cmp_cand));

    return (cmp_trg == cmp_cand);
}

void random_search::search_inc(vector<string>& to, vector<int>& counter_v, int iter, int fuse){
    if(target.init_msg.empty()){
        throw runtime_error("empty message");
    }

    to.clear();
    to.reserve(iter);
    to.push_back(target.init_msg);

    string candidate;
    int curr = 0, f_counter = 0;
    while(curr < iter){
        candidate = target.concat_num(f_counter);
        if(trial(candidate)){
            if(count(to.begin(), to.end(), candidate)==0){
                to.push_back(candidate);
                counter_v.push_back(f_counter+1);
                curr++;
            }
        }
        f_counter++;
        if(f_counter>fuse){
            counter_v.push_back(fuse);
            throw runtime_error("fuse lock");
        }
    }
}

void random_search::search_alt(vector<string>& to, vector<int>& counter_v, int iter, int fuse){
    if(target.init_msg.empty()){
        throw runtime_error("empty message");
    }
    
    to.clear();
    to.reserve(iter);
    to.push_back(target.init_msg);

    string candidate;
    int curr = 0, f_counter = 0;
    while(curr < iter){
        candidate = target.alter();
        if(trial(candidate)){
            if(count(to.begin(), to.end(), candidate)==0){
                to.push_back(candidate);
                counter_v.push_back(f_counter+1);
                curr++;
            }
        }
        f_counter++;
        if(f_counter>fuse){
            counter_v.push_back(fuse);
            throw runtime_error("fuse lock");
        }
    }
}