# Project 2 V3 — main pseudocode

```
main
    seed random numbers
    open save files or throw FileError
    if config.bin has data, load GameConfig
    else save default GameConfig
    load every PlayerRecord from players.bin into a vector
    copy that history into a SimpleVector
    if a last session exists, start from its bankroll and W/L
    create Table
    shuffle Deck
    while player wants another hand and bankroll > 0
        read bet
        if the bet is not a number, clear cin and continue
        try Player.checkBet
        catch InvalidBet, print what(), continue
        Table deals the opening cards
        if either side has blackjack, settle
        else
            player chooses hit, stand, double, or split
            if any player hand is still alive, dealer plays to 17
            settle each player hand
        show both seats through AbsPlayer pointers
    append this session record
    close files
end
```
