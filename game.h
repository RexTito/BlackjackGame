#ifndef MA3_GAME_H
#define MA3_GAME_H
#include "deck.h"
#include "hand.h"

class game {
private:
    deck m_deck;
    hand m_dealerhand;
    hand m_playerhand;

public:
    game();
    hand getplayerhand(deck& deck, hand& playerhand);
    hand getdealerhand(deck& deck, hand& dealerhand);
    void displaycards(hand& hand,std::string);
    void displayround();
    void playgame();
};


#endif //MA3_GAME_H