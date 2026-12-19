# Project 2 V1 — UML class diagram

Chapter 13 checkoff item: UML.

```mermaid
classDiagram
    class Card {
        -unsigned char crdNum
        +Card()
        +Card(unsigned char n)
        +suit() char
        +face() char
        +value() char
        +getCrdNm() unsigned char
        +setCrdNm(unsigned char n)
    }

    class Deck {
        -int nCards
        -int nShufle
        -int nDelt
        -Card* card
        +Deck()
        +Deck(int n)
        +~Deck()
        +fill()
        +shuffle()
        +deal() Card
        +display(int perLine)
    }

    class Hand {
        -Card* cards
        -int nCards
        -int maxCards
        -float wager
        +Hand()
        +Hand(int mx)
        +~Hand()
        +addCard(Card c)
        +getValue() int
        +isPair() bool
        +isSoft() bool
        +isBust() bool
    }

    class Dealer {
        -Hand hand
        +Dealer()
        +Dealer(int maxCards)
        +~Dealer()
        +play(Deck deck, bool hitSoft17)
        +hasBlackjack() bool
    }

    class Player {
        -char name[32]
        -string displayName
        -float bankroll
        -Hand* hands
        -int nHands
        -int maxHands
        -int wins
        -int losses
        -int games
        +Player()
        +Player(char nm, int mxHands, int mxCards, float bank)
        +~Player()
        +startRound(float bet)
        +split(Card extra0, Card extra1) bool
        +doubleDown(int seat, Card c) bool
    }

    class GameConfig {
        -int nDecks
        -bool hitSoft17
        -float bjPay
        +GameConfig()
        +GameConfig(int decks, bool hitSoft, float pay)
        +save(fstream out) bool
        +load(fstream in) bool
    }

    class PlayerRecord {
        -char name[32]
        -float bankroll
        -int games
        -int wins
        -int losses
        +PlayerRecord()
        +PlayerRecord(char nm, float bank, int g, int w, int l)
        +save(fstream out) bool
        +load(fstream in) bool
    }

    Deck "1" o-- "52..*" Card : shoe
    Hand "1" o-- "0..*" Card : cards
    Dealer "1" *-- "1" Hand : hand
    Player "1" o-- "1..*" Hand : seats
```

`main` creates `GameConfig`, `Deck`, `Dealer`, `Player`, and a `PlayerRecord` array.
