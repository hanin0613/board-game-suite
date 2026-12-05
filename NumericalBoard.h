#ifndef CS213_ASSIGNMENT3_NUMERICALTICTACTOE_NUMERICALBOARD_H
#define CS213_ASSIGNMENT3_NUMERICALTICTACTOE_NUMERICALBOARD_H

#include "BoardGame_Framework.h"
#include <vector>

class NumericalBoard : public bgf::Board<int>
{
    int last_number = 0;
    int last_x = -1;
    int last_y = -1;

public:

    NumericalBoard() : bgf::Board<int>(3, 3) {}
    bool update_board(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    std::vector<bgf::Move<int>>
   get_valid_moves(int symbol) const override;

};

#endif //CS213_ASSIGNMENT3_NUMERICALTICTACTOE_NUMERICALBOARD_H
