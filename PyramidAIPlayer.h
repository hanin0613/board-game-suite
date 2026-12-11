#ifndef PYRAMIDAIPLAYER_H
#define PYRAMIDAIPLAYER_H

#include "BoardGame_Framework.h"

class PyramidAIPlayer : public bgf::Player<char> {
public:
    PyramidAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

#endif