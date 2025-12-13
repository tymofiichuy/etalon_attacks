#include "attack_model.hpp"

using namespace std;
using namespace CryptoPP;

int main(){
    random_search rs;
    vector<string> res;

    rs.set_target("sensei_nia_niaa_niaaa_niaaaa");
    try{
        rs.search_inc(res, 5);        
    }
    catch(runtime_error err){
        cerr << err.what();
        return 1;
    }

    cout << res[0] << "\n" << res[1] << "\n" << res[2] << "\n" << res[3] << "\n" << res[4] << "\n" << res[5];

    return 0;
}