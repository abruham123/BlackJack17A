# Project 2 V2 — UML class diagram

Chapter 13 checkoff item: UML. Version 2 adds aggregation, static members, copy constructors, and three operators.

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
        -int objCount$
        +Deck()
        +Deck(int n)
        +Deck(Deck other)
        +~Deck()
        +operator=(Deck other) Deck
        +fill()
        +shuffle()
        +deal() Card
        +getObjCount() int
    }

    class Hand {
        -Card* cards
        -int nCards
        -int maxCards
        -float wager
        -int objCount$
        +Hand()
        +Hand(int mx)
        +Hand(Hand other)
        +~Hand()
        +operator=(Hand other) Hand
        +operator[](int i) Card
        +operator==(Hand right) bool
        +getObjCount() int
        +getValue() int
    }

    class Dealer {
        -Hand hand
        +Dealer()
        +Dealer(int maxCards)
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
        +Player(Player other)
        +~Player()
        +operator=(Player other) Player
        +split(Card extra0, Card extra1) bool
        +doubleDown(int seat, Card c) bool
    }

    class GameConfig {
        -int nDecks
        -bool hitSoft17
        -float bjPay
        -float DEFAULT_BJ_PAY$
        +GameConfig()
        +GameConfig(int decks, bool hitSoft, float pay)
        +getDefaultBjPay() float
        +save(fstream out) bool
        +load(fstream in) bool
    }

    class PlayerRecord {
        -char name[32]
        -float bankroll
        -int games
        -int wins
        -int losses
        +save(fstream out) bool
        +load(fstream in) bool
    }

    class Table {
        -GameConfig cfg
        -Deck deck
        -Dealer dealer
        -Player player
        +Table()
        +Table(GameConfig config, int maxHands, int maxCards, float bank)
        +startRound(float bet)
        +dealOpening()
    }

    Deck "1" o-- "52..*" Card : shoe
    Hand "1" o-- "0..*" Card : cards
    Dealer "1" *-- "1" Hand : hand
    Player "1" o-- "1..*" Hand : seats
    Table "1" o-- "1" GameConfig
    Table "1" o-- "1" Deck
    Table "1" o-- "1" Dealer
    Table "1" o-- "1" Player
```

Friend: `ostream &operator<<(ostream &, const Hand &)` reads private `Hand` cards.

`main` builds a `Table`. The `Table` owns the aggregated `GameConfig`, `Deck`, `Dealer`, and `Player`.
