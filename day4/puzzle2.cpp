
#include "puzzle2.h"

using namespace std;

int solution(vector<string> barcodes){

    string barcode  = "";
    for (const string& b: barcodes){
        barcode += b;
    }
    // cout << barcode << endl;

    int instr_size = 1;

    unordered_set<char> uni_char ;
    // int questions = 0;
    for (const char& c: barcode){
        if (c == '?')
            continue;
        uni_char.insert(c);
    }
    while (instr_size < barcode.size()){
        int p = barcode.size();
        bool flg = false;
        unordered_map<int, int> question_pos;
        for (int i = 0; i < p; i++){
            int rem = i % instr_size;
            if (barcode[i] != barcode[rem]){
                if (barcode[i] == '?' && barcode[rem] != '?'){
                    if(question_pos.count(i) == 1){
                        if (question_pos[i] != barcode[rem]){
                            break;
                        }
                    } else {
                        question_pos.insert({i, barcode[rem]});
                    }
                } 
                else if (barcode[rem] == '?' && barcode[i] != '?'){
                    if (question_pos.count(rem) == 1){
                        if (question_pos[rem] != barcode[i]){
                            break;
                        }
                    } else {
                        question_pos.insert({rem, barcode[i]});
                    }
                }
                if (barcode[i] != '?' && barcode[rem] != '?')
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
    return instr_size;
}