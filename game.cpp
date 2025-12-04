#include "game.h"
#include <iostream>

game::game():m_deck(),m_dealerhand(),m_playerhand() {
}
void game::displaycards(hand& hand, std::string title) {
    std::cout<<title<<"\n";
    for (int i=0; i < hand.cardcount(); ++i) {
        std::cout << hand.displaycard(i).get_card() << "\n";
    }
    std::cout << "\n";
}
hand game::getplayerhand(deck &deck, hand &playerhand) {
    bool done = false;
    while (!done) {
        std::cout<<"hit or stand? (h/s): ";
        char choice;
        std::cin >> choice;
        choice = static_cast<char>(std::tolower(choice));
        if (choice == 'h') {
            playerhand += deck.deal_card();
            displaycards(playerhand,"Your Cards:");
            if (playerhand.getpoints()>21) {
                done = true;
            }
        } else if (choice == 's') {
            done = true;
        } else {
            std::cout << "(please enter 'h' or 's')\n";
        }
    }
    return playerhand;
}
hand game::getdealerhand(deck &deck, hand &dealerhand) {
    while (true) {
        int points = dealerhand.getpoints();
        bool soft = dealerhand.softhit();
        if (points<17) {
            dealerhand += deck.deal_card();
        } else if (points==17&&soft) {
            dealerhand += deck.deal_card();
        } else {
            break;
        }
    }
    return dealerhand;
}
void game::displayround() {
    displaycards(m_dealerhand, "Dealer's Cards:");
    int playerpoints = m_playerhand.getpoints();
    int dealerpoints = m_dealerhand.getpoints();
    std::cout << "Your Points:\t " << playerpoints << "\n";
    std::cout << "Dealer's Points: " << dealerpoints << "\n";
    bool playerblackjack = (playerpoints==21 && m_playerhand.cardcount()==2);
    bool dealerblackjack = (dealerpoints==21 && m_dealerhand.cardcount()==2);
    if (playerpoints > 21 && dealerpoints <=21) {
        std::cout << "Sorry. You busted. You lose.\n\n";
    } else if (dealerpoints > 21 && playerpoints <= 21) {
        std::cout << "Yay! The dealer busted. You win!\n\n";
    } else if (dealerblackjack && !playerblackjack) {
        std::cout << "Dealer has Blackjack. You lose.\n\n";
    } else if (playerblackjack && !dealerblackjack) {
        std::cout << "Blackjack! You win!\n\n";
    } else if (playerblackjack && dealerblackjack) {
        std::cout << "Dang, dealer has blackjack too. You push.\n\n";
    } else if (playerpoints > dealerpoints) {
        std::cout << "Hooray! You win!\n\n";
    } else if (dealerpoints > playerpoints) {
        std::cout << "Sorry. You lose!\n\n";
    } else if (playerpoints==dealerpoints) {
        std::cout << "It's a tie! You push.\n\n";
    } else {
        std::cout << "I'm not sure what happened.\n\n";
    }
}

void game::playgame() {
    char again = 'y';
    while (again == 'y' ||again == 'Y') {
        m_dealerhand.clearhand();
        m_playerhand.clearhand();
        m_dealerhand += m_deck.deal_card();
        m_playerhand += m_deck.deal_card();
        m_dealerhand += m_deck.deal_card();
        m_playerhand += m_deck.deal_card();
        std::cout << "###########################\n";
        std::cout << "#  The Game of Blackjack  #\n";
        std::cout << "###########################\n\n";
        std::cout << "Dealer's Show Card: \n";
        std::cout << m_dealerhand.displaycard(0).get_card() << "\n\n";
        displaycards(m_playerhand, "Your Cards:");
        bool playerblackjack = (m_playerhand.getpoints() == 21 && m_playerhand.cardcount() == 2);
        bool dealerblackjack = (m_dealerhand.getpoints() == 21 && m_dealerhand.cardcount() == 2);
        if (playerblackjack || dealerblackjack) {
            displayround();
        } else {
            getplayerhand(m_deck, m_playerhand);
            if (m_playerhand.getpoints()<=21) {
                getdealerhand(m_deck, m_dealerhand);
            }
            displayround();
        }
        std::cout << "play another round? (y/n): ";
        std::cin >> again;
        std::cout << "\n";
        m_deck.shuffle();
    }
    std::cout << "Thanks for playing!\n";
}

