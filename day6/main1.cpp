#include "puzzle1.h"


int main(){

    return 0;
}

vector<comm_cont> read_test_from_file(string fname){
     ifstream file(fname);

     if(!file.is_open()){
          cerr<< "could not open the file" << endl;
          return {};
     }

     string line;
     vector<comm_cont> test;
     while(getline(file, line)){
        string comm_seq = line;
        size_t start_pos = 0;
        size_t end_pos = 0;
        comm_cont cont;
        while((start_pos = comm_seq.find('[', end_pos)) != string::npos){
            end_pos = comm_seq.find(']', start_pos);
            string comm = comm_seq.substr(start_pos, end_pos - start_pos + 1);
            cont.push_back(comm);
            cout << "pushing in cont: " << comm << endl ;
        }
          test.push_back(cont);
     }
     file.close();

     return test;
}