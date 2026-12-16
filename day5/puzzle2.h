#pragma once

#include <fstream>
#include <vector>
#include <string>
#include <cctype>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <iostream>
#include <stack>

using namespace std;

struct node{
    int value;
    int op_idx;

    node(int v): value(v), op_idx(0){};
};


long int solution(ofstream*, vector<string> );

bool stack_contains(stack<node>& , int );

int perform_op(ofstream*, int, string);