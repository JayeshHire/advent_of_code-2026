#include "puzzle2.h"

#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

int solution(string instr){
    string waypoint = "roygbv" ;
    unordered_map<char, int> mp = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

    unordered_map<char, int> inst_count = {};

    for (const char& i: instr){
        if (inst_count.count(i) == 1){
            inst_count[i] += 1;
        } else {
            inst_count[i] = 1;
        }
    }

    /*

        - find if more instructions of the same char as the current position are present
        - if the instruction of the same char doesn't exist move to the char prior to it
    */

    string new_inst = "" ;
    for (int i = 0; i < 6; i++){
        int pos;
        if (i == 0) 
            pos = 0;
        else
            pos = 6 - i;
        char single_i = waypoint.at(pos);
        while(inst_count[single_i] != 0){
            new_inst += single_i ;
            inst_count[single_i] --;
        }
    }

    cout << "new instruction string is: " << new_inst << endl ;

    int total_steps = 0;
    int current_pos = 0;
    int next_pos ;
    for(const char& i: new_inst){
        next_pos = mp[i];
        if (next_pos > current_pos){
            total_steps += next_pos - current_pos;
        } else {
            total_steps += 6 - current_pos + next_pos;
        }
        current_pos = next_pos;
    }
    return total_steps;
}