#include "BoardGame_Framework.h"
#include "DiamondBoard.h"
#include "DiamondUI.h"

#include <memory>

int main()
{
    auto board = std::make_shared<DiamondBoard>();

    auto ui = std::make_shared<DiamondUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(
        board,
        players,
        ui
    );

    game.run();

    return 0;
}