# Project 2 V2 — main flowchart

```
start
  seed rand, money format
  build GameConfig with static 3:2 pay
  open config.bin and players.bin
  save GameConfig
  create Table (aggregates config, deck, dealer, player)
  shuffle shoe
  print static Hand and Deck object counts
  while play again:
      if bankroll <= 0: stop
      read bet
      if bet invalid: ask again
      Table starts the round and deals four cards
      show dealer up-card and player hand with friend <<
      copy-construct an opening Hand snapshot
      print first card with operator[]
      if natural blackjack:
          reveal dealer, settle
      else:
          player acts: hit / stand / double / split
          if any hand still alive: dealer draws to 17
          if player total == dealer total: print totals match
          settle each player hand
      print bankroll and W/L
  save PlayerRecord
  close files
end
```
