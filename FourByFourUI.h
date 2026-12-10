#ifndef FOURBYFOURGAME_FOURBYFOURUI_H
#define FOURBYFOURGAME_FOURBYFOURUI_H

#include "BoardGame_Framework.h"

class FourByFourUI : public bgf::ConsoleUI<char> {
public:
    FourByFourUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player
    ) override;
};

#endif