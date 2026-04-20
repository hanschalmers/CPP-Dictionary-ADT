//-----------------------------------------------------------------------------
// Hans Chalmers
// hchalmer
// 2026 Winter CSE101 PA8
// Words.c
// Reads distinct words from an input file then indirectly sorts them by 
// index using List ADT and prints formatted output to output file
//-----------------------------------------------------------------------------

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <cctype>
#include "Dictionary.h"

using namespace std; 

// lower()
// Converts all strings in word to lower case.
void lower(string& word){
    for (char& c : word){
        c = tolower((unsigned char)c);
    }
}

int main(int argc, char * argv[]){
    
    // check command line for correct number of arguments
    if( argc != 3 ){
        cerr << "Usage: " << argv[0] << "<input file> <output file>\n"; 
        exit(EXIT_FAILURE);
    }
    
    ifstream infile;
    ofstream outfile;
    
    // open files for reading and writing 
    infile.open(argv[1]);
    outfile.open(argv[2]);

    if( !infile ){
        cerr << "Unable to Open file \n" << argv[1] << "\n";
        exit(EXIT_FAILURE);
    }
    if( !outfile){
        cerr << "Unable to Open file \n" << argv[2] << "\n";
        exit(EXIT_FAILURE);
    }

    Dictionary D;

    string line;
    string token;
    int insertionNumber = 0; 

    string delim = " \t\n\r\\\"\',<.>/?;:[{]}|`~!@#$%^&*()-_=+0123456789";

    // parse input file into dictionary ----------------------------------------------
    while(getline(infile, line)){

        for (char& c : line){
            if (delim.find(c) != string::npos){
                c = ' ';
            }
        }

        stringstream ss(line);

        while(ss >> token){
            //lower(token);

            if (!D.contains(token)){
                D.setValue(token, insertionNumber);
                insertionNumber++; 
            }
        }

    }

    // print dictionary ----------------------------------------------------------------
    bool first = true;
    outfile << "("; 
    for (D.begin(); D.hasCurrent(); D.next()){
        if (!first){ outfile << ", "; }
        outfile << D.currentVal() ;
        first = false; 
    
    }
    outfile << ")\n\n";
    
    for (D.begin(); D.hasCurrent(); D.next()){
        outfile << D.currentKey() << endl;
    }

    return(0);
}
