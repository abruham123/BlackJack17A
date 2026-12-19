# Blackjack — Project 2 Version 2

Chapter 13 classes plus Chapter 14 “more about classes” for Abraham Murillo’s CSC/CIS 17A Blackjack game.

Project 1 remains in `Project/`. Version 1 is on `main` from PR #12. This folder is Version 2.

## What Version 2 adds

- **Static members:** `Hand::objCount`, `Deck::objCount`, `GameConfig::DEFAULT_BJ_PAY`
- **Friend:** `operator<<` prints a `Hand` without making `cards` public
- **Copy constructors / assignment:** `Hand`, `Deck`, and `Player` (heap owners)
- **Three operators:** `Hand::operator[]`, `Hand::operator==`, friend `operator<<`
- **Aggregation:** `Table` holds `GameConfig`, `Deck`, `Dealer`, and `Player`

Rules stay the same as Project 1 / V1: hit / stand / double / split, dealer stands on 17, blackjack pays 3:2, no insurance, bankroll, W/L, binary save.

Version 2 does **not** add Chapter 15–16 items (inheritance, exceptions, templates, STL).

## Build and run

```bash
cd Project2
make
./blackjack
```

## Planned tag

`project2-v2.0.0` after this version is frozen. Version 1 stays on `main`.

## Docs in this folder

- `CHECKOFF.md` — Chapter 13 and 14 line map
- `UML.md` — class diagram with aggregation and operators
- `FLOWCHART.md` — `main` flow after the Table class
