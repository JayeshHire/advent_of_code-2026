#include <iostream>
#include "puzzle1.h"
#include <vector>
#include <fstream>
#include <string>

using namespace std;

string read_test_from_file(string fname);

int main(){
     string test = "roygbv";
     string test1 = "vbgyor";
     string test2 = "vvvvvv";
     string final_test = read_test_from_file("final_test.txt");

     int res = solution(test);
     cout << "res: " << res << endl;
     res = solution(test1);
     cout << "res: " << res << endl;
     res = solution(test2);
     cout << "res: " << res << endl;
     res = solution(final_test);
     cout << "final_result: " << res << endl;

     return 0;
}

string read_test_from_file(string fname){
     ifstream file(fname);

     if(!file.is_open()){
          cerr<< "could not open the file" << endl;
          return {};
     }

     string line;
     vector<int> test;
     string x;
     while(getline(file, line)){
          x = line;
     }
     file.close();
     return x;
}