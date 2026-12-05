#include "BoardGame_Framework.h"
#include "NumericalBoard.h"
#include "NumericalUI.h"

#include <memory>

int main()
{
    auto board = std::make_shared<NumericalBoard>();

    auto ui = std::make_shared<NumericalUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);

    game.run();

    return 0;
}