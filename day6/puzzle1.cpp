#include "puzzle1.h"
#include <set>

using namespace std;

struct node {
    node *n1, *n2, *n3, *n4;
    int value;

    node(int val){
        value = val;
        n1 = nullptr;
        n2 = nullptr;
        n3 = nullptr;
        n4 = nullptr;
    }
};

struct nodeCompare {

    using is_transparent = void;

    bool operator()(node a, node b){
        return a.value < b.value;
    }

    bool operator()(int val, node a){
        return val < a.value;
    }

    bool operator()(node a, int val){
        return a.value < val;
    }
};

int solution(vector<string> instr_man){

    node* head ;
    set<node, nodeCompare> node_s;

    for (const string& instr: instr_man){
        vector<string> ht = split(instr, "-");
        int h = stoi(ht[0]);
        node hn(h);
        vector<string> tl = split(ht[1], ",");
        for (const string& t: tl){
            int ti = stoi(t);
            auto it = node_s.find(ti);
            node* tn_ptr;
            if (it != node_s.end()){
                tn_ptr = const_cast<node*>(&*it);
            } else {
                tn_ptr = new node(ti);
            }

            // point tail node to head
            if (tn_ptr->n1 == nullptr){
                tn_ptr-> n1 = &hn;
            } else if (tn_ptr-> n2 == nullptr){
                tn_ptr->n2 = &hn;
            } else if (tn_ptr->n3 == nullptr){
                tn_ptr->n3 = &hn;
            } else if (tn_ptr->n4 == nullptr){
                tn_ptr->n4 = &hn;
            }

            // point head to tail
            if (hn.n1 == nullptr){
                hn.n1 = tn_ptr;
            } else if (hn.n2 == nullptr){
                hn.n2 = tn_ptr;
            } else if (hn.n3 == nullptr){
                hn.n3 = tn_ptr;
            } else if (hn.n4 == nullptr){
                hn.n4 = tn_ptr;
            }
        }

    }
}

vector<string> split(string s, string delimiter){
    size_t start = 0;
    size_t end = s.find(delimiter);
    vector<string> res ;

    while (start != string::npos){
        string tmp = s.substr(start, end - start);
        start = end + 1;
        end = s.find(delimiter, start);
        res.push_back(tmp);
    }

    return res ;
}