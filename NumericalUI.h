#ifndef NUMERICALUI_H
#define NUMERICALUI_H

#include "BoardGame_Framework.h"
#include "NumericalPlayer.h"

class NumericalUI : public bgf::ConsoleUI<int>
{
public:
    NumericalUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2>
    setup_players() override;

    std::optional<bgf::Move<int>>
    get_human_move(const bgf::Player<int> &player) override;
};

#endif