
#include "puzzle1.h"
#include <iostream>
#include <string>
#include<unordered_map>

using namespace std;

int solution(string instru){
    string waypoint = "roygbv";
    unordered_map<char, int> color_mp = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };
    int cycle_len = 6;

    /*
    case 1: next position is within current cycle
        current_pos = color_mp['r']
        next_pos = color_mp['g]

        steps = next_pos - current_pos

    case 2: next position is in the next cycle
        current_pos = color_mp['y']
        next_pos = color_mp['r']

        steps = cycle_len - current_pos + next_pos;
    */
    int total_steps = 0;
    int current_pos = 0;
    for(const char& n_char: instru){
        int next_pos = color_mp.at(n_char);
        if (next_pos > current_pos){
            // cout << "first if" << endl;
            // cout << "curr: " << current_pos << ", next: " << next_pos << endl ;
            total_steps += next_pos - current_pos;
        } else {
            // cout << "second if" << endl;
            // cout << "curr: " << current_pos << ", next: " << next_pos << endl ;
            total_steps += cycle_len - current_pos + next_pos ;
        }
        current_pos = next_pos ;
    }
    return total_steps;
}