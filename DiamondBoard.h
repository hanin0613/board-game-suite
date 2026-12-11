#ifndef DIAMOND_BOARD_H
#define DIAMOND_BOARD_H

#include "BoardGame_Framework.h"
#include <vector>
#include <memory>

class DiamondBoard : public bgf::Board<char>
{
private:
    static constexpr char EMPTY = ' ';

    bool is_valid_cell(int x, int y) const;
    bool has_winning_lines(char symbol) const;

public:
    DiamondBoard();

    bool update_board(
        const bgf::Move<char>& move
    ) override;

    bool is_win(
        const bgf::Player<char>& player
    ) const override;

    bool is_draw(
        const bgf::Player<char>& player
    ) const override;

    bool undo_move(
        const bgf::Move<char>& move
    ) override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>>
    get_valid_moves(char symbol) const override;

    std::vector<std::vector<char>>
    get_display_matrix() const override;
};

#endif