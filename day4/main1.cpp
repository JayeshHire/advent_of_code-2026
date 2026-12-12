#include "puzzle1.h"
#include <fstream>
#include <iostream>

using namespace std;

vector<string> read_test_from_file(string fname);

int main(){

    vector<string> test1 = read_test_from_file("test1");
    vector<string> final_test = read_test_from_file("final_test1");

//     int res = solution(test1);
//     cout << "result of test1: " << res << endl;
    int res = solution(final_test);
    cout << "result of test1: " << res << endl;
    return 0;
}

vector<string> read_test_from_file(string fname){
     ifstream file(fname);

     if(!file.is_open()){
          cerr<< "could not open the file" << endl;
          return {};
     }

     string line;
     vector<string> test;
     while(getline(file, line)){
          test.push_back(line);
     }
     file.close();
     return test;
}