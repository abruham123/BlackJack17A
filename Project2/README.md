# Blackjack — Project 2 Version 1

Chapter 13 class rebuild of Abraham Murillo’s CSC/CIS 17A Blackjack game.

Project 1 remains in `Project/`. This folder is the object-oriented version.

## What Version 1 covers

- Classes: `Card`, `Deck`, `Hand`, `Dealer`, `Player`, `GameConfig`, `PlayerRecord`
- Private data, `.h` / `.cpp` split, inline getters
- Overloaded constructors and destructors
- Arrays of objects (`Card` shoe, `Hand` seats, `PlayerRecord recs[1]`)
- Same rules as Project 1: hit / stand / double / split, dealer stands on 17, blackjack pays 3:2, no insurance, bankroll, W/L, binary save

Version 1 does **not** add Chapter 14–16 items (friends, operators, inheritance, templates, STL). Those belong in later versions.

## Build and run

```bash
cd Project2
make
./blackjack
```

## Planned tag

`project2-v1.0.0` after this version is frozen.

## Docs in this folder

- `CHECKOFF.md` — Chapter 13 line map
- `UML.md` — class diagram
- `FLOWCHART.md` — `main` flow after the class split
