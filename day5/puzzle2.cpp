#include "puzzle2.h"

using namespace std;


long int solution(ofstream* logfptr, vector<string> buttons){

    stack<node> g_stack ;

    node n = node(0);
    unordered_set <int> s;
    s.insert(0);
    while(true){
        *logfptr << "node value: " << n.value << ", operation index: " << n.op_idx << endl ;
        if (n.op_idx >= buttons.size()){
            n = g_stack.top();
            g_stack.pop();
            if (g_stack.size() == 1)
                break;
            continue;
        }
        int val = perform_op(logfptr, n.value, buttons[n.op_idx]);
        *logfptr << "value of operation is: " << val << endl ;

        if (val > 9999){
            n.op_idx++;
            continue;
        }
        n.op_idx++;
        if (s.count(val) == 1)
            continue;
        g_stack.push(n);

        s.insert(val);
        n = node(val);
    }

    long int res = 0;
    for (const int& x: s)
        res += x;
    
    return res;
}


bool stack_contains(stack<node>& s, int v){
    stack<node> tmp;
    for (int i = 0; i < s.size(); i++){
        if (s.top().value == v){
            while(!tmp.empty()){
                s.push(tmp.top());
                tmp.pop();
            }
            return true;
        }
        tmp.push(s.top());
        s.pop();
    }
    if (s.empty()){
        while(!tmp.empty()){
            s.push(tmp.top());
            tmp.pop();
        }
        return false;
    }
    return false;
}

int perform_op(ofstream* logfptr, int val, string op){

    string res_str = to_string(val);
    int res = val;
    size_t rep_sign_pos = op.find("->");

    if (op[0] == '[' && op[op.size() - 1] == ']'){

            // input is number
        if (isdigit(op[1]) && rep_sign_pos == string::npos){
            if (res == 0){
                res_str = op.substr(1, op.size() - 2);
            } else {
                res_str += op.substr(1, op.size() - 2);
            }
            *logfptr<< "input is a digit: "<< res_str << endl;
        }
        // input is number multiplier
        else if (op[1] == '*'){
            *logfptr << "inside multiply | op: " << op << endl;
            res *= stoi(op.substr(2, op.size() - 3));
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
        else if (op[1] == '/'){
            *logfptr << "inside divide | op: " << op << endl;
            res /= stoi(op.substr(2, op.size() - 3));
            if (res == 0){
                res_str = "0";
            } else {
                res_str = to_string(res);
            }
            *logfptr<< "input is a divider: " << res_str << endl;
        }
        // input is replace
        else if (op.find("->") != string::npos){
            size_t pos = op.find("->");
            string a = op.substr(1, pos - 1);
            string b = op.substr(pos+2, op.size() -pos -3);
            size_t a_pos;
            size_t b_pos = 0;
            while((a_pos = res_str.find(a, b_pos)) != string::npos){
                res_str.replace(a_pos, a.length(), b);
                b_pos += b.length();
            }
            *logfptr<< "input is replace: " << res_str << endl ;
        }
        // input is octal command
        else if (op.substr(1, 3).compare("oct") == 0){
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
        else if (op.substr(1, op.size() - 2).compare("bksp") == 0){
            if (res != 0){
                res_str = res_str.substr(0, res_str.size() - 1);
            }
            
            if (res_str.compare("") == 0){
                res_str = "0";
            }
            *logfptr<< "input is backspace: " << res_str << endl;
        }
    }

    res = stoi(res_str);
    return res;
}