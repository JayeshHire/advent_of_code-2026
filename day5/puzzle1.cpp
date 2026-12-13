#include "puzzle1.h"
#include <fstream>
#include <unordered_set>
#include <algorithm>

// using namespace std;
typedef vector<string> comm_cont ;

// ofstream *logfptr("debug.log", ios::app);

int solution(ofstream *logfptr ,vector<string> buttons){

    // ofstream *logfptr = **logfptr;

    // create repetitive combinations groups of 3 for each button
    vector<comm_cont> combinations ;
    for (int i = 0; i < buttons.size(); i++){
        for (int j = 0; j < buttons.size(); j++){
            // if (i == j)
            //     continue;
            for (int k = 0; k < buttons.size(); k++){
                // if (i == k)
                //     continue;
                // if (j == k)
                //     continue;
                comm_cont group ;
                group.push_back(buttons[i]);
                group.push_back(buttons[j]);
                group.push_back(buttons[k]);
                combinations.push_back(group);
            }
        }
    }

    // create combination groups of 2
    for (int i = 0; i < buttons.size(); i++){
        for (int j = 0; j < buttons.size(); j++){
            comm_cont group ;
            group.push_back(buttons[i]);
            group.push_back(buttons[j]);
            combinations.push_back(group);
        }
    }

    // create groups of 1
    for (int i = 0; i < buttons.size(); i++){
        comm_cont group ;
        group.push_back(buttons[i]);
        combinations.push_back(group);
    }


    int total = 0;
    unordered_set<int> result_set;
    for (comm_cont group: combinations){
        if (group.size() == 3){
            *logfptr << "combination group is " << group[0] <<", " << group[1] << ", " << group[2] << endl;
        } else if (group.size() == 2){
            *logfptr << "combination group is " << group[0] <<", " << group[1] << endl;
        } else if (group.size() == 1){
            *logfptr << "combination group is " << group[0] << endl;
        }
        int res = stoi(create_input(logfptr, group));
        result_set.insert(res);
    }

    for (int x: result_set) {
        *logfptr << "elements of set: " << x << endl;
        total += x;
    }
    return total ;
}

string create_input(ofstream *logfptr, vector<string> buttons){

    string res_str = "0";

    *logfptr << "button sequence is starting: " << endl ;

    for (const string& button: buttons){
        *logfptr << "button: " << button << endl;
        int res = stoi(res_str);
        size_t rep_sign_pos = button.find("->") ;
        *logfptr << "current result is: " << res << endl;
        
        if (button[0] == '[' && button[button.size() - 1] == ']'){

            // input is number
            if (isdigit(button[1]) && rep_sign_pos == string::npos){
                if (res == 0){
                    res_str = button.substr(1, button.size() - 2);
                } else {
                    res_str += button.substr(1, button.size() - 2);
                }
                *logfptr<< "input is a digit: "<< res_str << endl;
            }

            // input is number multiplier
            else if (button[1] == '*'){
                *logfptr << "inside multiply | button: " << button << endl;
                res *= stoi(button.substr(2, button.size() - 3));
                if (res == 0){
                    res_str = "0";
                } else {
                    if (res_str.compare("0")){
                        res_str = to_string(res);
                    }
                }
                *logfptr<< "input is a number multiplier: " << res_str << endl;
            }

            // input is divider
            else if (button[1] == '/'){
                *logfptr << "inside divide | button: " << button << endl;
                res /= stoi(button.substr(2, button.size() - 3));
                if (res == 0){
                    res_str = "0";
                } else {
                    res_str = to_string(res);
                }
                *logfptr<< "input is a divider: " << res_str << endl;
            }

            // input is replace
            else if (button.find("->") != string::npos){
                size_t pos = button.find("->");
                string a = button.substr(1, pos - 1);
                string b = button.substr(pos+2, button.size() -pos -3);

                size_t a_pos;
                size_t b_pos = 0;
                while((a_pos = res_str.find(a, b_pos)) != string::npos){
                    res_str.replace(a_pos, a.length(), b);
                    b_pos += b.length();
                }

                *logfptr<< "input is replace: " << res_str << endl ;
            }

            // input is octal command
            else if (button.substr(1, 3).compare("oct") == 0){
                string oct = "";
                int rem = res % 8;
                int quotient = res / 8;
                while(quotient != 0){
                    oct = to_string(rem) + oct;
                    res = quotient;
                    rem = res % 8;
                    quotient = res / 8;
                }
                oct = to_string(rem) + oct;
                if (oct[0] == '0' && oct.size() != 1)
                    oct = oct.substr(1, oct.size() -1);
                res_str = oct;

                *logfptr<< "input is octal: " << res_str << endl;
            }

            // input is backspace
            else if (button.substr(1, button.size() - 2).compare("bksp") == 0){
                if (res != 0){
                    res_str = res_str.substr(0, res_str.size() - 1);
                }
                
                if (res_str.compare("") == 0){
                    res_str = "0";
                }
                *logfptr<< "input is backspace: " << res_str << endl;
            }
        }
    }

    *logfptr << "result: " << res_str << endl ;

    return res_str;
}