#include "puzzle2.h"


using namespace std;

bool isDigit(string button);

long int solution(ofstream *logfptr, vector<string> buttons){
    vector<int> digitPos ;

    for (int i  = 0; i < buttons.size(); i++){
        if (isDigit(buttons[i])){
            digitPos.push_back(i);
        }
    }
    
    unordered_set<int> unique_nos;

    // vector<vector<string>> combinations;

    int inp_len = 1;
    while(true){

        vector<vector<string>> comb_groups ;
        vector<string> current;
        generateCombinations(buttons, inp_len, 0, current, comb_groups);

        vector<bool> isLT4Digit(comb_groups.size(), false);
        // generate input value for each entry in comb_group
        // the input value should not be greater than 4 digits
        // add the input value to the set of unique values
        for (int i = 0; i < comb_groups.size(); i++){
            int value = stoi(create_input( logfptr, comb_groups[i]));
            if (value <= 9999)
                isLT4Digit[i] = true;
            unique_nos.insert(value);
        }

        if (all_of(isLT4Digit.begin(), isLT4Digit.end(), [&](bool x){
            return x == false;
        })){
            *logfptr << "exiting the loop at inp_len: " << inp_len << endl;
            break;
        } else {
            inp_len ++;
            *logfptr << "next input len is: " << inp_len << endl ;
        }

        // combinations.reserve(combinations.size() + comb_groups.size());
        // combinations.insert(combinations.end(), comb_groups.begin(), comb_groups.end());

    }

    long int total = 0;
    for (int n: unique_nos){
        total += n;
    }
    return total;
}


void generateCombinations(const vector<string>& elements, int r, int start, 
                          vector<string>& current, vector<vector<string>>& result) {
    if (current.size() == r) {
        result.push_back(current);
        return;
    }

    for (int i = 0; i <= elements.size() - (r - current.size()); ++i) {
        current.push_back(elements[i]);
        generateCombinations(elements, r, 0, current, result);
        current.pop_back(); // Backtrack
    }
}


bool isDigit(string button){

    size_t pos;
    if((pos = button.find("->")) == string::npos){
        if (isdigit(button[1])){
            return true;
        }
    }
    return false;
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