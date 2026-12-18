/* 
 * File:   main.cpp
 * Author: Abraham Murillo
 * Date:   December 18, 2026
 * Purpose: Final problem 2 — sort rows by a chosen column
 *          Driver from the final. Reads Problem2.txt into a 10 by 16 array.
 */

//System Libraries
#include <iostream>
#include <fstream>
using namespace std;

//User Libraries
#include "Prob2Sort.h"

//Execution Begins Here
int main(int argc, char** argv) {
    //Keep the class main signature; this driver takes no arguments
    (void)argc;
    (void)argv;

    cout << "The start of Problem 2, the sorting problem" << endl;
    Prob2Sort<char> rc;
    bool ascending = true;
    ifstream infile;
    infile.open("Problem2.txt", ios::in);
    if (!infile) {
        cout << "Could not open Problem2.txt" << endl;
        return 1;
    }

    char *ch2 = new char[10 * 16];
    char *ch2p = ch2;
    while (infile.get(*ch2)) {
        cout << *ch2;
        ch2++;
    }
    infile.close();
    cout << endl;
    cout << "Sorting on which column" << endl;
    int column;
    cin >> column;

    char *zc = rc.sortArray(ch2p, 10, 16, column, ascending);
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 16; j++) {
            cout << zc[i * 16 + j];
        }
    }
    delete [] zc;
    delete [] ch2p;
    cout << endl;
    return 0;
}
