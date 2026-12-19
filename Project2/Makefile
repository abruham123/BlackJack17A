# Project 2 Version 2 — Chapter 14
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
OBJS = main.o Card.o Deck.o Hand.o Dealer.o Player.o GameConfig.o PlayerRecord.o Table.o

blackjack: $(OBJS)
	$(CXX) $(CXXFLAGS) -o blackjack $(OBJS)

main.o: main.cpp Card.h Deck.h Hand.h Dealer.h Player.h GameConfig.h PlayerRecord.h Table.h
Card.o: Card.cpp Card.h
Deck.o: Deck.cpp Deck.h Card.h
Hand.o: Hand.cpp Hand.h Card.h
Dealer.o: Dealer.cpp Dealer.h Hand.h Deck.h
Player.o: Player.cpp Player.h Hand.h
GameConfig.o: GameConfig.cpp GameConfig.h
PlayerRecord.o: PlayerRecord.cpp PlayerRecord.h
Table.o: Table.cpp Table.h GameConfig.h Deck.h Dealer.h Player.h

clean:
	rm -f $(OBJS) blackjack config.bin players.bin
