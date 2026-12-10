#include "FourByFourBoard.h"
#include "FourByFourUI.h"
#include <memory>

int main() {
    auto board = std::make_shared<FourByFourBoard>();
    auto ui = std::make_shared<FourByFourUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();

    return 0;
}