#ifndef PYRAMIDBOARD_PYRAMIDBOARD_H
#define PYRAMIDBOARD_PYRAMIDBOARD_H

#include "BoardGame_Framework.h"

class PyramidBoard : public bgf::Board<char> {
private:
    bool is_valid_cell(int x, int y) const;

public:
    PyramidBoard() : bgf::Board<char>(3, 5, '0')
    {
    }
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

#endif //PYRAMIDBOARD_PYRAMIDBOARD_H

