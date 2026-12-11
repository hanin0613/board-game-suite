#ifndef MISERE_TICTACTOE_MISEREPLAYER_H
#define MISERE_TICTACTOE_MISEREPLAYER_H

#include "BoardGame_Framework.h"
#include <string>
#include <optional>
#include <memory>
#include <vector>
#include <limits>
#include <algorithm>

class MisereAIPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const;

    int minimax(
        bgf::Board<char> &sim_board,
        int depth,
        bool is_maximizing) const;

public:
    MisereAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

#endif