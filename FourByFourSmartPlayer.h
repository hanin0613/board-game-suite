#ifndef FOURBYFOURGAME_FOURBYFOURSMARTPLAYER_H
#define FOURBYFOURGAME_FOURBYFOURSMARTPLAYER_H

#include "BoardGame_Framework.h"
#include "FourByFourBoard.h"

class FourByFourSmartPlayer : public bgf::Player<char> {
public:
    FourByFourSmartPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

#endif