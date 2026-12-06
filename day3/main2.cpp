
#include "puzzle1.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

vector<string> read_test_from_file(string fname);

int main(){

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