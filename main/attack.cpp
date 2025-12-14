#include "attack_model.hpp"

using namespace std;
using namespace CryptoPP;

    // rs.set_target("tymofii_chui_oleksandrovich_random_search");
    // ba.set_target("tymofii_chui_oleksandrovich_birthday_attack");

int main(){
    random_search rs;
    birthday_attack ba;
    vector<string> res;
    collision col;

    message temp_rs, temp_ba;
    temp_rs.init_msg = "tymofii_chui_oleksandrovich_random_search";
    temp_ba.init_msg = "tymofii_chui_oleksandrovich_birthday_attack";
    random_device rd;
    mt19937 mt(rd());
    uniform_int_distribution<int> dist(0,99999);

    vector<int> rs_inc_c_v, rs_alt_c_v, ba_inc_c_v, ba_alt_c_v;
    rs_inc_c_v.reserve(100); rs_alt_c_v.reserve(100); ba_inc_c_v.reserve(100); ba_alt_c_v.reserve(100);

    for(int i = 0; i < 100; i++){
        rs.set_target(temp_rs.concat_num(dist(mt)));
        ba.set_target(temp_ba.concat_num(dist(mt)));
        try{
            rs.search_inc(res, rs_inc_c_v, 1);
            rs.search_alt(res, rs_alt_c_v, 1);
            ba.search_inc(col, ba_inc_c_v);
            ba.search_alt(col, ba_alt_c_v);       
        }
        catch(runtime_error err){
            cerr << err.what();
            // return 1;
        }        
    }

    cout << "rs_inc_c_v: ";
    for(int i = 0; i < 100; i++){
        cout << rs_inc_c_v[i] << " ";
    }
    cout << "\n\n" << "rs_alt_c_v: ";
    for(int i = 0; i < 100; i++){
        cout << rs_alt_c_v[i] << " ";
    }
    cout << "\n\n" << "ba_inc_c_v: ";
    for(int i = 0; i < 100; i++){
        cout << ba_inc_c_v[i] << " ";
    }
    cout << "\n\n" << "ba_alt_c_v: ";
    for(int i = 0; i < 100; i++){
        cout << ba_alt_c_v[i] << " ";
    }
    cout << "\n\n\n";

    float sample_mean_rs_inc = 0, sample_mean_rs_alt = 0, sample_mean_ba_inc = 0, sample_mean_ba_alt = 0,
          sample_variance_rs_inc = 0, sample_variance_rs_alt = 0, sample_variance_ba_inc = 0, sample_variance_ba_alt = 0;
    for(int i = 0; i < 100; i++){
        sample_mean_rs_inc+=rs_inc_c_v[i];
        sample_mean_rs_alt+=rs_alt_c_v[i];
        sample_mean_ba_inc+=ba_inc_c_v[i];
        sample_mean_ba_alt+=ba_alt_c_v[i];
    }
    sample_mean_rs_inc /= 100, sample_mean_rs_alt /= 100, sample_mean_ba_inc /= 100, sample_mean_ba_alt /= 100;

    for(int i = 0; i < 100; i++){
        sample_variance_rs_inc+=(rs_inc_c_v[i]-sample_mean_rs_inc)*(rs_inc_c_v[i]-sample_mean_rs_inc);
        sample_variance_rs_alt+=(rs_alt_c_v[i]-sample_mean_rs_alt)*(rs_alt_c_v[i]-sample_mean_rs_alt);
        sample_variance_ba_inc+=(ba_inc_c_v[i]-sample_mean_ba_inc)*(ba_inc_c_v[i]-sample_mean_ba_inc);
        sample_variance_ba_alt+=(ba_alt_c_v[i]-sample_mean_ba_alt)*(ba_alt_c_v[i]-sample_mean_ba_alt);
    }
    sample_variance_rs_inc /= 99, sample_variance_rs_alt /= 99, sample_variance_ba_inc /= 99, sample_variance_ba_alt /= 99;
    
    cout << "sample_mean_rs_inc: " << sample_mean_rs_inc << "\n"
         << "sample_mean_rs_alt: " << sample_mean_rs_alt << "\n"
         << "sample_mean_ba_inc: " << sample_mean_ba_inc << "\n"
         << "sample_mean_ba_alt: " << sample_mean_ba_alt << "\n\n"
         << "sample_variance_rs_inc: " << sample_variance_rs_inc << "\n"
         << "sample_variance_rs_alt: " << sample_variance_rs_alt << "\n"
         << "sample_variance_ba_inc: " << sample_variance_ba_inc << "\n"
         << "sample_variance_ba_alt: " << sample_variance_ba_alt << "\n";

    return 0;
}