
#include "puzzle2.h"
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

string read_test_from_file(string fname);

int main(){
    string test = "vrvbvg";
    string test2 = "groovyyoyo";
    string test3 = "roygbvroygbvroygbv";
    string test4 = read_test_from_file("final_test_p2.txt");

    int res = solution(test);
    cout << "result: " << res << endl ;
    res = solution(test2);
    cout << "result: " << res << endl ;
    res = solution(test3);
    cout << "result: " << res << endl ;
    res = solution(test4);
    cout << "final result: " << res << endl ;

    return 0;
}

string read_test_from_file(string fname){
     ifstream file(fname);

     if(!file.is_open()){
          cerr<< "could not open the file" << endl;
          return {};
     }

     string line;
     string x;
     while(getline(file, line)){
          x = line;
     }
     file.close();
     return x;
}