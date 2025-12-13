#include "attack_model.hpp"

using namespace std;
using namespace CryptoPP;

message::message(){
    random_device rd;
    mt.seed(rd());
}

string message::alter(){
    if(init_msg.empty()){
        throw runtime_error("empty message");
    }

    string alt_msg = init_msg;
    for(string::iterator it = alt_msg.begin(); it != alt_msg.end(); it++){
        if((*it>0x60)&&(*it<0x7b)){
            uniform_int_distribution<int>* dist;
            switch(*it){
                case 'a':
                case 'l':
                case 'o':
                case 's':
                case 'u':
                    dist = &d_array[1];
                    break;
                case 'i':
                    dist = &d_array[2];
                    break;
                default:
                    dist = &d_array[0];
                    break;
            }
            *it = s_table[*it-0x61][(*dist)(mt)];
        }
    }
    return alt_msg;
}

string message::concat_num(int num){
    return init_msg+to_string(num);
}