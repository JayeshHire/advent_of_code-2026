#pragma once

#include <vector>
#include <string>

using namespace std;

typedef vector<vector<char>> mat_type;

mat_type rotate_matrix(mat_type m, int k = 0);

int count_squares(mat_type mp_str);

void print_mat(mat_type mat);

int solution(mat_type mp_str);
