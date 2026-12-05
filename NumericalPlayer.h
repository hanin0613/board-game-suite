#ifndef NUMERICALPLAYER_H
#define NUMERICALPLAYER_H

#include "BoardGame_Framework.h"

class NumericalPlayer : public bgf::Player<int>
{
public:
    NumericalPlayer(
        std::string name,
        int symbol,
        bgf::PlayerType type);

    std::optional<bgf::Move<int>> choose_move() override;
};

#endif