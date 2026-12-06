#include "puzzle1.h"
#include <string>
#include <vector>
#include <cmath>
#include <unordered_map>
#include <algorithm>

using namespace std;


// all the inputs should be in proper sequence
/*
t1----t2
t3----t4
*/
bool isSquare(pair<int, int> t1, 
    pair<int, int> t2, 
    pair<int, int> t3,
    pair< int, int> t4            
){
    int d1 = abs(t1.first - t2.first);
    int d2 = abs(t1.second - t3.second);
    int d3 = abs(t2.second - t4.second);
    int d4 = abs(t3.first - t4.first);
    if (d1 == d2 && d2 == d3 && d3 == d4)
        return true;
    return false;
}

int solution(vector<string> mp_str){

    int max_h = mp_str[0].length();
    int max_w = mp_str.size();

    /*
        - first find the x and y cordinate of all the trees.
        - get the next tree to the right of the current tree
        - get the next tree to the bottom of the current tree
        - get the next tree to the bottom of the next right tree.
        - if the position of all the trees suggest that it is a square then note it as a square
    */
    vector<vector<int>> pos_mp;
    for(int i = 0; i < mp_str.size(); i++){
        vector<int> tmp;
        for (int j = 0; j < mp_str[0].length(); j++){
            if (mp_str[i][j] == '#'){
                tmp.push_back(j);
            }
        }
        pos_mp.push_back(tmp);
    }

    int total_squares = 0;

    for (int j = 0 ; j < pos_mp.size(); j++){
        vector<int> line = pos_mp[j];
        if (line.size() <= 1)
            continue;
        
        
        for (int k = 0; k < line.size() - 1; k++){
            int x1 = line[k];
            for (int i = k + 1; i < line.size(); i++){
                int x2 = line[i];
                int s = abs(x1 - x2);
                if ( (j+s) >= pos_mp.size())
                    continue;
                vector<int> line_ = pos_mp[j+s];
                if (line_.size() <= 1){
                    continue;
                } else {
                    bool x1_exists = find(line_.begin(), line_.end(), x1) != line_.end();
                    bool x2_exists = find(line_.begin(), line_.end(), x2) != line_.end();
                    if (x1_exists && x2_exists)
                        total_squares ++;
                }
            }
        }
        // int x1 = line[0];
        // for (int i = 1; i < line.size(); i++){
        //     int x2 = line[i];
        //     int s = abs(x1 - x2);
        //     if ( (j+s) >= pos_mp.size())
        //         continue;
        //     vector<int> line_ = pos_mp[j+s];
        //     if (line_.size() <= 1){
        //         x1 = x2;
        //         continue;
        //     } else {
        //         bool x1_exists = find(line_.begin(), line_.end(), x1) != line_.end();
        //         bool x2_exists = find(line_.begin(), line_.end(), x2) != line_.end();
        //         if (x1_exists && x2_exists)
        //             total_squares ++;
        //         x1 = x2;
        //     }
        // }
    }

    return total_squares;
}