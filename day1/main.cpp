#include <iostream>
#include "puzzle2.h"
#include <vector>
#include <fstream>
#include <string>

using namespace std;

vector<int> read_test_from_file(string fname);

int main(){
     vector<int> test = {1, 1, 2, 3, 4, 5, 2, 4, 2, 3, 3};
     vector<int> test1 = read_test_from_file("test1.txt");
     vector<int> f_test = read_test_from_file("final_test.txt");

     int ans = solution(test);
     cout << "ans: " << ans << endl ;
     ans = solution(test1);
     cout << "ans: " << ans << endl ;

     ans = solution(f_test);
     cout << "ans: " << ans << endl ;
     
     return 0;
}

vector<int> read_test_from_file(string fname){
     ifstream file(fname);

     if(!file.is_open()){
          cerr<< "could not open the file" << endl;
          return {};
     }

     string line;
     vector<int> test;
     while(getline(file, line)){
          int n = stoi(line);
          test.push_back(n);
     }
     file.close();
     return test;
}