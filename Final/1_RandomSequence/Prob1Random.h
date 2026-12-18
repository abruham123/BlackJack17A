/* 
 * File:   Prob1Random.h
 * Author: Abraham Murillo
 * Date:   December 18, 2026
 * Purpose: Prob1Random class specification
 *          Draws a random value from a given set and keeps a frequency count.
 */

#ifndef PROB1RANDOM_H
#define PROB1RANDOM_H

class Prob1Random {
    private:
        char *set;     // The set of numbers to draw random numbers from
        char  nset;    // The number of variables in the sequence
        int  *freq;    // Frequency of all the random numbers returned
        int   numRand; // The total number of times the random number function is called

    public:
        Prob1Random(const char, const char *); // Constructor
        ~Prob1Random(void);                    // Destructor

        char  randFromSet(void);        // Returns a random number from the set
        int  *getFreq(void)    const;   // Returns the frequency histogram
        char *getSet(void)     const;   // Returns the set used
        int   getNumRand(void) const;   // Times randFromSet has been called
};

#endif /* PROB1RANDOM_H */
