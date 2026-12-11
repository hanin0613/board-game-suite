#ifndef PYRAMIDUI_H
#define PYRAMIDUI_H

#include "BoardGame_Framework.h"
#include "PyramidAIPlayer.h"

class PyramidUI : public bgf::ConsoleUI<char> {
public:
    PyramidUI();

    void display_board_matrix(
        const std::vector<std::vector<char>>& matrix) const override;

    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;
};
#endif