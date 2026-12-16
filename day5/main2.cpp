#include "puzzle2.h"
#include <fstream>

using namespace std;

typedef vector<string> comm_cont;

vector<string> read_test_from_file(string fname);

int main(){
    vector<string> test = read_test_from_file("test2");
    vector<string> f_test = read_test_from_file("final_test");

    ofstream logfile("debug2.log");

    long int res = solution(&logfile, test);
    cout << "result for test1: " << res << endl ;

    res = solution(&logfile, f_test);
    cout << "result of final test: " << res << endl ;
    
    logfile.close();
    return 0;
}

vector<string> read_test_from_file(string fname){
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

     return test[0];
}