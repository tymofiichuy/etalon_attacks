#include "attack_model.hpp"

using namespace std;
using namespace CryptoPP;

int main(){
    random_search rs;
    birthday_attack ba;
    vector<string> res;
    collision col;

    // rs.set_target("sensei_nia_niaa_niaaa_niaaaa");
    ba.set_target("sensei_nia_niaa_niaaa_niaaaa");
    try{
        //rs.search_inc(res, 5);
        ba.search_alt(col);       
    }
    catch(runtime_error err){
        cerr << err.what();
        return 1;
    }

    cout << col.first << " " << col.second;

    return 0;
}