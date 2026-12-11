#ifndef DIAMOND_UI_H
#define DIAMOND_UI_H

#include "BoardGame_Framework.h"
#include "DiamondPlayer.h"

#include <array>
#include <memory>
#include <optional>

class DiamondUI : public bgf::ConsoleUI<char>
{
public:
    DiamondUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    std::optional<bgf::Move<char>>
    get_human_move(
        const bgf::Player<char>& player
    ) override;
};

#endif