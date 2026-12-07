#include <vector>
#include <string>
#include <iostream>
#include "solution.h"

using namespace std;

void print_mat(vector<vector<char>> );

int main(){
    vector<vector<char>> mat = {
        {'a', 'b', 'c'},
        {'d', 'e', 'f'},
        {'g', 'h', 'i'}
    };

    vector<vector<char>> mat2 = {
        {'a', 'b', 'c', 'd'},
        {'e', 'f', 'g', 'h'},
        {'i', 'j', 'k', 'l'},
        {'m', 'n', 'o', 'p'}
    };

    vector<vector<char>> s = rotate_matrix(mat, 2);
    print_mat(s);

    s = rotate_matrix(mat2, 3);
    print_mat(s);

    return 0;
}


void print_mat(vector<vector<char>> mat){

    for (int i = 0; i < mat.size(); i++){

        for (int j = 0; j < mat.size(); j++){
            cout << mat[i][j] << " ";
        }
        cout << endl ;
    }
}