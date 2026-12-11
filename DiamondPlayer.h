#ifndef DIAMOND_PLAYER_H
#define DIAMOND_PLAYER_H

#include "BoardGame_Framework.h"
#include <string>
#include <optional>
#include <memory>
#include <vector>

class DiamondSmartAI : public bgf::Player<char>
{
private:
    char opponent_symbol() const;

    int evaluate_board(
        const bgf::Board<char>& sim_board,
        int depth
    ) const;

    int minimax(
        bgf::Board<char>& sim_board,
        int depth,
        bool is_maximizing,
        int alpha,
        int beta
    ) const;

public:
    DiamondSmartAI(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

#endif