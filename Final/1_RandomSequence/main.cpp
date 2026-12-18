/* 
 * File:   main.cpp
 * Author: Abraham Murillo
 * Date:   December 18, 2026
 * Purpose: Final problem 1 — random sequence frequency
 *          Draw 100,000 times from {19, 34, 57, 79, 126} and print the counts.
 */

//System Libraries
#include <iostream>
#include <cstdlib>   // srand, rand
#include <ctime>     // time
using namespace std;

//User Libraries
#include "Prob1Random.h"

//Execution Begins Here
int main(int argc, char** argv) {
    //Keep the class main signature; this driver takes no arguments
    (void)argc;
    (void)argv;

    //Seed the random number generator once
    srand(static_cast<unsigned int>(time(0)));

    //Set used by the exam driver
    char n = 5;
    char rndseq[] = {19, 34, 57, 79, 126};
    int  ntimes = 100000;

    Prob1Random a(n, rndseq);
    for (int i = 1; i <= ntimes; i++) {
        a.randFromSet();
    }

    int  *x = a.getFreq();
    char *y = a.getSet();
    for (int i = 0; i < n; i++) {
        cout << int(y[i]) << " occurred " << x[i] << " times" << endl;
    }
    cout << "The total number of random numbers is " << a.getNumRand() << endl;

    return 0;
}
