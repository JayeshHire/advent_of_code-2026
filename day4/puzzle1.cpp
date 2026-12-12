#include "puzzle1.h"
#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <fstream>

using namespace std;

int solution(vector<string> barcodes){

    ofstream outFile("test_result.txt");

    int total_instruction_size = 0;

    for (const string& s: barcodes){
        int instr_size = 1;

        unordered_set<char> uni_char ;
        // int questions = 0;
        for (const char& c: s){
            if (c == '?')
                continue;
            uni_char.insert(c);
        }

        while (instr_size < s.size()){
            int p = s.size();
            bool flg = false;
            unordered_map<int, int> question_pos;

            for (int i = 0; i < p; i++){
                int rem = i % instr_size;
                if (s[i] != s[rem]){
                    if (s[i] == '?' && s[rem] != '?'){
                        if(question_pos.count(i) == 1){
                            if (question_pos[i] != s[rem]){
                                break;
                            }
                        } else {
                            question_pos.insert({i, s[rem]});
                        }
                    } 
                    else if (s[rem] == '?' && s[i] != '?'){
                        if (question_pos.count(rem) == 1){
                            if (question_pos[rem] != s[i]){
                                break;
                            }
                        } else {
                            question_pos.insert({rem, s[i]});
                        }
                    }
                    if (s[i] != '?' && s[rem] != '?')
                        break;
                }

                if (i == (p-1)){
                    if (uni_char.size() > instr_size)
                        break;
                    flg = true;
                }
            }
            if (flg)
                break;
            instr_size++;
        }
        outFile << "barcode: " << s << ", instruction size: " << instr_size  << endl ;
        total_instruction_size += instr_size ;
    }

    return total_instruction_size;
}