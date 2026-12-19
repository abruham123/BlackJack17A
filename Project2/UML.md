# Project 2 V3 — UML class diagram

```mermaid
classDiagram
    class AbsPlayer {
        #char name[32]
        #string displayName
        +setName(char nm)
        +show()* void
        +getValue()* int
    }

    class Card {
        -unsigned char crdNum
        +suit() char
        +face() char
        +value() char
    }

    class Deck {
        -Card* card
        -int objCount$
        +Deck(Deck other)
        +deal() Card
    }

    class Hand {
        -Card* cards
        -int objCount$
        +Hand(Hand other)
        +operator[](int i) Card
        +operator==(Hand right) bool
    }

    class Player {
        -float bankroll
        -Hand* hands
        +Player(Player other)
        +checkBet(float bet)
        +show() void
        +getValue() int
    }

    class Dealer {
        +play(Deck deck, bool hitSoft17)
        +show() void
        +getValue() int
    }

    class GameConfig {
        -float DEFAULT_BJ_PAY$
        +save(fstream out) bool
        +load(fstream in) bool
    }

    class PlayerRecord {
        +save(fstream out) bool
        +load(fstream in) bool
    }

    class Table {
        -GameConfig cfg
        -Deck deck
        -Dealer dealer
        -Player player
    }

    class SimpleVector~T~ {
        -T* aptr
        +operator[](int sub) T
    }

    AbsPlayer <|-- Player
    Player <|-- Dealer
    Deck "1" o-- "52..*" Card
    Hand "1" o-- "0..*" Card
    Player "1" o-- "1..*" Hand
    Table "1" o-- "1" GameConfig
    Table "1" o-- "1" Deck
    Table "1" o-- "1" Dealer
    Table "1" o-- "1" Player
```

`main` stores table seats as `AbsPlayer *`. A `Player` and a `Dealer` both answer `show()` and `getValue()`.
