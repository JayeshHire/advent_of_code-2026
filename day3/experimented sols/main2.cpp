
#include "puzzle2.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

typedef vector<vector<char>> mat_type;

mat_type read_test_from_file(string fname);

int main(){
     
     mat_type test1 = read_test_from_file("test1.txt");
     mat_type test2 = read_test_from_file("test2");
     mat_type test3 = read_test_from_file("test3");
     mat_type test4 = read_test_from_file("test4");
     mat_type test5 = read_test_from_file("test5");
     mat_type final_test = read_test_from_file("final_test");

     int res = solution(test1);
     cout << "test1: " << res << endl ;
     res = solution(test2);
     cout << "test2: " << res << endl ;
     res = solution(test3);
     cout << "test3: " << res << endl ;
     res = solution(test4);
     cout << "test4: " << res << endl ;
     res = solution(final_test);
     cout << "final_test: " << res << endl ;
     return 0;
}

mat_type read_test_from_file(string fname){
     ifstream file(fname);

     if(!file.is_open()){
          cerr<< "could not open the file" << endl;
          return {};
     }

     string line;
     mat_type test;
     while(getline(file, line)){
          vector<char> tmp;
          for (const char& x: line){
               tmp.push_back(x);
          }
          test.push_back(tmp);
     }
     file.close();
     return test;
}