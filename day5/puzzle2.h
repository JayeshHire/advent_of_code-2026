#pragma once

#include <fstream>
#include <vector>
#include <string>
#include <cctype>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <iostream>

using namespace std;

long int solution(ofstream *logfptr, vector<string> buttons);

bool isDigit(string button);

void generateCombinations(const vector<string>& elements, int r, int start, 
                          vector<string>& current, vector<vector<string>>& result);

string create_input(ofstream *logfptr, vector<string> buttons);