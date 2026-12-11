#ifndef MISERE_TICTACTOE_MISEREUI_H
#define MISERE_TICTACTOE_MISEREUI_H

#include "BoardGame_Framework.h"
#include "MiserePlayer.h"
#include <array>
#include <memory>
#include <optional>

class MisereUI : public bgf::ConsoleUI<char>
{
public:
    MisereUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    std::optional<bgf::Move<char>>
    get_human_move(
        const bgf::Player<char> &player) override;
};

#endif