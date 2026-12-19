/* 
 * File:   Player.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Player class specification. Derived from AbsPlayer.
 *          Bankroll, W/L, and an array of Hand objects for splits.
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "AbsPlayer.h"
#include "Hand.h"
using namespace std;

class Player : public AbsPlayer {
    private:
        float bankroll;
        Hand *hands;
        int nHands;
        int maxHands;
        int wins;
        int losses;
        int games;

        void copyHands(const Player &other);

    public:
        class InvalidBet {
            private:
                string msg;
            public:
                InvalidBet(string m) { msg = m; }
                string what() const { return msg; }
        };

        Player();
        Player(const char nm[], int mxHands, int mxCards, float bank);
        Player(const Player &other);
        virtual ~Player();
        Player &operator=(const Player &other);
        void clearHands();
        void startRound(float bet);
        void checkBet(float bet) const;
        bool canPlay() const;
        bool canDouble(int seat) const;
        bool canSplit(int seat) const;
        void hit(int seat, Card c);
        void stand();
        bool doubleDown(int seat, Card c);
        bool split(Card extra0, Card extra1);
        void addMoney(float amt);
        void setBankroll(float bank);
        void setStats(int g, int w, int l);
        void recordWin();
        void recordLoss();
        void recordGame();
        virtual void show() const;
        virtual int getValue() const;
        void showHand(int seat) const;
        float getBankroll() const { return bankroll; }
        int getNHands() const { return nHands; }
        int getMaxHands() const { return maxHands; }
        int getWins() const { return wins; }
        int getLosses() const { return losses; }
        int getGames() const { return games; }
        Hand &getHand(int seat);
        const Hand &getHand(int seat) const;
};

#endif /* PLAYER_H */
