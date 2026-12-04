#include <iostream>
#include <vector>
#include <unordered_map>


using namespace std;


int solution(vector<int> ids){

    unordered_map <int, int> mp;

    for (int &id: ids){
        if (mp.count(id) == 1){
            mp[id] = mp[id] + 1;
        } else {
            mp[id] = 1;
        }
    }

    pair<int, int> less = {0, 0}, lesser = {0, 0}, least = {0, 0};
    for(const auto& m: mp){
        if (less.first == 0 && lesser.first == 0 && least.first == 0){
            // initial condition
            less = m;
            lesser = m;
            least = m;
        } else if (m.second <= least.second){
            less = lesser;
            lesser = least;
            least = m;
        } else if (m.second <= lesser.second){
            less = lesser;
            lesser = m;
        } else if (m.second < less.second){
            less = m;
        }
    }

    cout << "least: " << least.first << ", count: " << least.second << endl;
    cout << "lesser: " << lesser.first << ", count: " << lesser.second << endl;
    cout << "less: " << less.first << ", count: " << less.second << endl;
    
    return least.first * lesser.first * less.first;
}