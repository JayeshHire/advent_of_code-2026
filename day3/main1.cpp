
#include "puzzle1.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

vector<string> read_test_from_file(string fname);


int main(){

    vector<string> test = read_test_from_file("puzzle1_test_cases/test1.txt");
    vector<string> test2 = read_test_from_file("puzzle1_test_cases/test2.txt");
    vector<string> test3 = read_test_from_file("puzzle1_test_cases/test3.txt");
    vector<string> test4 = read_test_from_file("puzzle1_test_cases/test4.txt");
    vector<string> test5 = read_test_from_file("puzzle1_test_cases/test5.txt");
    vector<string> final_test = read_test_from_file("puzzle1_test_cases/final_test.txt");

    int res = solution(test);
    cout << "result: " << res << endl ;
    res = solution(test2);
    cout << "result: " << res << endl ;
    res = solution(test3);
    cout << "result: " << res << endl ;
    res = solution(test4);
    cout << "result: " << res << endl ;
    res = solution(test5);
    cout << "result: " << res << endl ;
    res = solution(final_test);
    cout << "final test: " << res << endl ;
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