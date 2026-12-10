
#ifndef CS213_ASSIGNMENT3_NUMERICALTICTACTOE_FOURBYFOURBOARD_H
#define CS213_ASSIGNMENT3_NUMERICALTICTACTOE_FOURBYFOURBOARD_H

#include "BoardGame_Framework.h"

using namespace bgf;

class FourByFourBoard : public Board<char> {
    bool has_legal_move(char symbol) const;
public:
    FourByFourBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};

#endif //CS213_ASSIGNMENT3_NUMERICALTICTACTOE_FOURBYFOURBOARD_H