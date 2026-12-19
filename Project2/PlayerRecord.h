/* 
 * File:   PlayerRecord.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: PlayerRecord class specification. One binary save row.
 */

#ifndef PLAYERRECORD_H
#define PLAYERRECORD_H

#include <fstream>
using namespace std;

class PlayerRecord {
    private:
        char name[32];
        float bankroll;
        int games;
        int wins;
        int losses;

    public:
        PlayerRecord();
        PlayerRecord(const char nm[], float bank, int g, int w, int l);
        void setRecord(const char nm[], float bank, int g, int w, int l);
        const char *getName() const { return name; }   // inline
        float getBankroll() const { return bankroll; }
        int getGames() const { return games; }
        int getWins() const { return wins; }
        int getLosses() const { return losses; }
        bool save(fstream &out) const;
        bool load(fstream &in);
        void display() const;
};

#endif /* PLAYERRECORD_H */
