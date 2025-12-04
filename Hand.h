
#ifndef MA3_HAND_H
#define MA3_HAND_H
#include <vector>
#include <string>
#include "card.h"

class hand {
private:
    std::vector<card> m_hand;
public:
    hand();
    void clearhand();
    void operator+=(const card& card);
    card displaycard(int);
    int getpoints();
    int cardcount() {
        return static_cast<int>(m_hand.size());
    }
    bool softhit();
};


#endif //MA3_HAND_H