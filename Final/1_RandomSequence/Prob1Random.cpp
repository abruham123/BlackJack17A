/* 
 * File:   Prob1Random.cpp
 * Author: Abraham Murillo
 * Date:   December 18, 2026
 * Purpose: Prob1Random class implementation
 *          Copies the set onto the heap, draws with rand(), and tallies each hit.
 */

//System Libraries
#include <cstdlib>   // rand()

//User Libraries
#include "Prob1Random.h"

// Constructor - copy the set and start every frequency at 0
Prob1Random::Prob1Random(const char n, const char *seq) {
    nset    = (n > 0) ? n : 0;
    numRand = 0;

    if (nset > 0) {
        set  = new char[nset];   // heap copy so the caller's array can go away
        freq = new int[nset];
        for (int i = 0; i < nset; i++) {
            set[i]  = seq[i];
            freq[i] = 0;
        }
    } else {
        set  = nullptr;
        freq = nullptr;
    }
}

// Destructor - free both arrays allocated with new[]
Prob1Random::~Prob1Random() {
    delete [] set;
    delete [] freq;
}

// randFromSet - pick one index, count it, and return that set value
char Prob1Random::randFromSet() {
    int index = rand() % nset;  // uniform index into the set
    freq[index]++;
    numRand++;
    return set[index];
}

// getFreq - pointer to the histogram; caller does not own it
int *Prob1Random::getFreq() const {
    return freq;
}

// getSet - pointer to the set that was copied in the constructor
char *Prob1Random::getSet() const {
    return set;
}

// getNumRand - how many times randFromSet has been called
int Prob1Random::getNumRand() const {
    return numRand;
}
