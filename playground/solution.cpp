#include "solution.h"
#include <vector>
#include <string>
#include <iostream>


using namespace std;

// vector<vector<pair<int, int>>> generate_rotation_base_mat(int n){
    
// }

vector<vector<char>> rotate_matrix(vector<vector<char>> mat, int k = 0){
    // vector<string> rotated_mat;


    int rings = mat.size() / 2;

    vector<vector<char>> circles;

    for (int i = 0; i < rings; i++){
        vector<char> circle;

        // top 
        int r = i;
        for(int c = r; c < (mat.size() - r); c++){
            circle.push_back(mat[r][c]);
        }

        // right
        int c = mat.size() - i - 1;
        for (int r = i + 1; r < (mat.size() - i); r++){
            circle.push_back(mat[r][c]);
        }

        // bottom
        r = mat.size() -i - 1;
        for (int c = mat.size() -i -2; c >= i; c--){
            circle.push_back(mat[r][c]);
        }

        // left
        c = i;
        for (int r = mat.size() -i -2; r > i; r--){
            circle.push_back(mat[r][c]);
        }

        circles.push_back(circle);
    }



    // for (int i = 0; i< circles.size(); i++){
    //     cout << "printing circle no. " << i << endl;
    //     for (int j = 0; j < circles[i].size(); j++){
    //         cout << circles[i][j] << " ";
    //     }
    //     cout << endl;
    // }
    vector<char> x(mat.size(), 'x');
    vector<vector<char>> result(mat.size(), x);
    for (int i = 0; i < rings; i++){

        int idx = k;
        //  top
        int r = i;
        for (int c = i; c < (mat.size() - i); c++){
            cout << "idx1: " << idx << endl;
            if (idx >= mat.size()){
                idx = idx % mat.size();
            }
            result[r][c] = circles[i][idx];
            idx = idx + c - i;
        }

        // right
        int c = mat.size() - i - 1;
        for (int r = i + 1; r < (mat.size() - i); r++){
            cout << "idx2: " << idx << endl;
            if (idx >= mat.size()){
                idx = idx % mat.size();
            }
            result[r][c] = circles[i][idx];
            idx = idx + r - i - 1;
        }

        // bottom
        r = mat.size() -i -1;
        for (int c = mat.size() -i -2; c >= i; c--){
            cout << "idx3: " << idx << endl;
            if (idx >= mat.size()){
                idx = idx % mat.size();
            }
            result[r][c] = circles[i][idx];
            idx = idx + c - mat.size() +i +2;
        }


        // left
        c = i;
        for (int r = mat.size() -i -2; r > i; r--){
            cout << "idx1: " << idx << endl;
            if (idx >= mat.size()){
                idx = idx % mat.size();
            }
            result[r][c] = circles[i][idx];
            idx = idx + r -mat.size() +i +2;
        }
    }

    return result;
}