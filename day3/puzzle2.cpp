#include "puzzle2.h"
// #include <vector>
#include <array>
#include <iostream>
#include <set>
#include <algorithm>

using namespace std;

int solution(mat_type mat){

    // get the position of all the trees in a map
    vector<pair<int, int>> tree_pos;
    for (int i = 0; i < mat.size(); i++){
        for (int j = 0; j < mat.size(); j++){
            if (mat[i][j] == '#')
                tree_pos.push_back({i, j});
        }
    }

    set<array<pair<int, int>, 4>> square_vertices;
    
    for (int i = 0; i < tree_pos.size(); i++){
        for (int j = i+1; j < tree_pos.size(); j++){
            pair<int, int> a = tree_pos[i];
            pair<int, int> b = tree_pos[j];
            int di = b.first - a.first;
            int dj = b.second - a.second;
            
            // first direction -> (-dj, di)
            pair<int, int> c0 = {
                a.first - dj,
                a.second + di
            };
            pair<int, int> d0 = {
                b.first - dj,
                b.second + di
            };

            // second direction -> (dj, -di)
            pair<int, int> c1 = {
                a.first + dj,
                a.second - di
            };
            pair<int, int> d1 = {
                b.first +dj,
                b.second -di
            };

            auto x0 = find(tree_pos.begin(), tree_pos.end(), c0);
            auto y0 = find(tree_pos.begin(), tree_pos.end(), d0) ;
            
            if (x0 != tree_pos.end() && y0 != tree_pos.end()){
                array<pair<int, int>, 4> tmp = {a, b, c0, d0};
                sort(tmp.begin(), tmp.end());
                square_vertices.insert(tmp);
            }

            auto x1 = find(tree_pos.begin(), tree_pos.end(), c1);
            auto y1 = find(tree_pos.begin(), tree_pos.end(), d1) ;
            if (x1 != tree_pos.end() && y1 != tree_pos.end()){
                array<pair<int, int>, 4> tmp = {a, b, c1, d1};
                sort(tmp.begin(), tmp.end());
                square_vertices.insert(tmp);
            }
        }
    }

    // cout << "printing square vertices" << endl;
    // for (auto& arr: square_vertices){
    //     for (int i = 0; i < 4; i++){
    //         cout << "( " << arr[i].first << ", " << arr[i].second << " ), ";
    //     }
    //     cout << endl ;
    // }

    return square_vertices.size();
}

