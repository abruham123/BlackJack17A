/* 
 * File:   Card.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Card class specification. One card stores an index 0-51.
 *          suit / face / value are computed from that index, same map
 *          as Project 1.
 */

#ifndef CARD_H
#define CARD_H

class Card {
    private:
        unsigned char crdNum;  // 0-51 within one 52-card cycle

    public:
        Card();                       // default: Ace of Spades index 0
        Card(unsigned char n);        // construct from a deck index
        char suit() const;
        char face() const;
        char value() const;           // hard pip value; Ace stored as 1
        unsigned char getCrdNm() const { return crdNum; }  // inline getter
        void setCrdNm(unsigned char n);
};

#endif /* CARD_H */
