#include "puzzle1.h"
#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int add(int a, int b){
    return a+b;
}

int solution(vector<int> ids){
    unordered_map <int, int> mp = {};

    for (int id: ids){
        if (mp.count(id) == 1){
            mp[id] = mp[id] + 1;
            cout << id << " " << mp[id] << endl ;
        } else {
            mp[id] = 1;
        }
    }

    pair<int, int> max={0, 0}, mid={0, 0}, min={0, 0};
    for (const auto& m: mp){
        if (m.second >= max.second){
            min = mid;
            mid = max;
            max = m;
        } else if (m.second >= mid.second){
            min = mid;
            mid = m;
        } else if (m.second > min.second){
            min = m;
        }
    }

    
    return max.first * mid.first * min.first;
}
