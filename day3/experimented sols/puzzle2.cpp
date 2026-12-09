#include "puzzle2.h"
#include <vector>
#include <string>
#include <iostream>
#include <algorithm>

using namespace std;


int solution(mat_type mp_str){

    /*
        first find the cartesian coordinates of each tree
        then find any two distances from a tree to other two trees which are equal
        then based 
    */

    /*
        - perform rotation for k steps
        - after rotation check the number of squares in the rotated matrix
    */
//    cout << "inside solution" << endl ;
    int total_steps = mp_str.size()*2 -2;
    int total_squares = 0;
    for (int i = 0; i <= total_steps; i++){
        mat_type rotated_matrix = rotate_matrix(mp_str, i);
        int squares = count_squares(rotated_matrix);
        if (squares == 6 || squares == 91){
            print_mat(rotated_matrix);
            cout << "dim: " << rotated_matrix.size() << endl ;
        }
        // cout << "square count: " << squares << endl ;
        total_squares = max({total_squares, squares});
    }

    return total_squares;
}

mat_type rotate_matrix(mat_type mat, int k ){
    // vector<string> rotated_mat;


    int rings = mat.size() / 2;

    mat_type circles;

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
    mat_type result(mat.size(), x);
    for (int i = 0; i < rings; i++){

        int idx = k;
        //  top
        int r = i;
        for (int c = i; c < (mat.size() - i); c++){
            // cout << "idx1: " << idx << endl;
            if (idx >= circles[i].size()){
                idx = idx %circles[i].size();
            }
            result[r][c] = circles[i][idx];
            idx++;
        }

        // right
        int c = mat.size() - i - 1;
        for (int r = i + 1; r < (mat.size() - i); r++){
            // cout << "idx2: " << idx << endl;
            if (idx >= circles[i].size()){
                idx = idx % circles[i].size();
            }
            result[r][c] = circles[i][idx];
            idx++;
        }

        // bottom
        r = mat.size() -i -1;
        for (int c = mat.size() -i -2; c >= i; c--){
            // cout << "idx3: " << idx << endl;
            if (idx >= circles[i].size()){
                idx = idx % circles[i].size();
            }
            result[r][c] = circles[i][idx];
            idx ++;
        }


        // left
        c = i;
        for (int r = mat.size() -i -2; r > i; r--){
            // cout << "idx1: " << idx << endl;
            if (idx >= circles[i].size()){
                idx = idx % circles[i].size();
            }
            result[r][c] = circles[i][idx];
            idx ++;
        }
    }

    if (mat.size() > rings*2){
        // cout << "mat size is: " << mat.size() << ", center point: "<< mat.size()/2 << endl ; 
        // result.push_back({mat[mat.size()/2][mat.size()/2]});
        result[mat.size()/2][mat.size()/2] = mat[mat.size()/2][mat.size()/2];
    }
    return result;
}


int count_squares(vector<vector<char>> mp_str){

    vector<vector<int>> pos_mp;
    for(int i = 0; i < mp_str.size(); i++){
        vector<int> tmp;
        for (int j = 0; j < mp_str[0].size(); j++){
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

void print_mat(mat_type mat){

    for (int i = 0; i < mat.size(); i++){

        for (int j = 0; j < mat.size(); j++){
            cout << mat[i][j] << " ";
        }
        cout << endl ;
    }
}