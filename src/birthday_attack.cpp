#include "attack_model.hpp"

using namespace std;
using namespace CryptoPP;

void collision::reset(){first="";second="";};

birthday_attack::birthday_attack(){
    mp = new map<uint32_t, string>;
}

birthday_attack::~birthday_attack(){
    delete mp;
}

void birthday_attack::set_target(const string& trg){
    target.init_msg = trg;

    hash_f.Restart();
    hash_f.Update(reinterpret_cast<const CryptoPP::byte*>(target.init_msg.data()), target.init_msg.size());
    hash_f.Final(trg_hash);
}

void birthday_attack::get_trg_hash(CryptoPP::byte* to){
    memcpy(to, trg_hash, SHA3_256::DIGESTSIZE);
}

bool birthday_attack::trial(const string& candidate, uint32_t& cand){
    if(target.init_msg.empty()){
        throw runtime_error("empty message");
    }

    uint32_t cmp_cand;
    CryptoPP::byte cand_hash[32];

    hash_f.Restart();
    hash_f.Update(reinterpret_cast<const CryptoPP::byte*>(candidate.data()), candidate.size());
    hash_f.Final(cand_hash);

    memcpy(&cmp_cand, &cand_hash[28], sizeof(cmp_cand));
    cand = cmp_cand;

    return !(mp->insert({cmp_cand, candidate}).second);
}

void birthday_attack::search_inc(collision& to, vector<int>& counter_v, int fuse){
    if(target.init_msg.empty()){
        throw runtime_error("empty message");
    }

    mp->clear();

    to.reset();

    string candidate;
    int f_counter = 0;
    uint32_t cmp_cand;    
    while(true){
        candidate = target.concat_num(f_counter);
        if(trial(candidate, cmp_cand)){
            to.first = mp->find(cmp_cand)->second;
            to.second = candidate;
            counter_v.push_back(f_counter+1);
            break;
        }
        f_counter++;
        if(f_counter>fuse){
            counter_v.push_back(fuse);
            throw runtime_error("fuse lock");
        }
    }
}

void birthday_attack::search_alt(collision& to, vector<int>& counter_v, int fuse){
    if(target.init_msg.empty()){
        throw runtime_error("empty message");
    }

    mp->clear();

    to.reset();

    string candidate;
    int f_counter = 0;
    uint32_t cmp_cand;    
    while(true){
        candidate = target.alter();
        if(trial(candidate, cmp_cand)){
            to.first = mp->find(cmp_cand)->second;
            to.second = candidate;
            counter_v.push_back(f_counter+1);
            break;
        }
        f_counter++;
        if(f_counter>fuse){
            counter_v.push_back(fuse);
            throw runtime_error("fuse lock");
        }
    }
}