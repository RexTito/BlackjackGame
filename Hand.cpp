#include "hand.h"
#include <iostream>
#include <bits/locale_facets_nonio.h>

hand::hand() {

}
void hand::clearhand() {
    m_hand.clear();
}
void hand::operator+=(const card& card) {
    m_hand.push_back(card);
}
card hand::displaycard(int i) {
   return m_hand.at(i);
}
int hand::getpoints() {
    int total = 0;
    int ace = 0;
    for (auto& card : m_hand) {
        int value = card.get_value();
        if (card.get_rank() == "Ace")
            ++ace;
        total += value;
    }
        while (total > 21 && ace > 0) {
            total -= 10;
            --ace;
        }
        return total;
}
bool hand::softhit() {
    int total = 0;
    int ace = 0;
    for (auto& card : m_hand) {
        total += card.get_value();
        if (card.get_rank() == "Ace") {
            ++ace;
        }
    }
    int remaining = ace;
    while (total > 21 && remaining> 0) {
        total -= 10;
        remaining--;
    }
    return (remaining > 0 && total <=21);
}