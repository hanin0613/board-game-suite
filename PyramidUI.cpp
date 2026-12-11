#include <iostream>
#include "PyramidUI.h"
using namespace std;
PyramidUI::PyramidUI() : bgf::ConsoleUI<char>(3) {
}

void PyramidUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const {

    cout << "\n";

    cout << "        " << (matrix[0][2] == '0' ? '.' : matrix[0][2]) << "\n";

    cout << "      ";
    for (int j = 1; j <= 3; j++) {
        cout << (matrix[1][j] == '0' ? '.' : matrix[1][j]) << " ";
    }

    cout << "\n    ";
    for (int j = 0; j < 5; j++) {
        cout << (matrix[2][j] == '0' ? '.' : matrix[2][j]) << " ";
    }

    cout << "\n\n";
}

std::optional<bgf::Move<char>> PyramidUI::get_human_move(
    const bgf::Player<char>& player) {

    int x, y;

    cout << player.get_name() << ", enter row: ";
    cin >> x;

    cout << "Enter column: ";
    cin >> y;

    return bgf::Move<char>(x, y, player.get_symbol());
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidUI::setup_players() {

    std::string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    std::shared_ptr<bgf::Player<char>> player1;

    if (type1 == bgf::PlayerType::HUMAN) {
        player1 = std::make_shared<bgf::Player<char>>(
            name1, 'X', type1
        );
    }
    else if (type1 == bgf::PlayerType::RANDOM) {
        player1 = std::make_shared<bgf::RandomPlayer<char>>(
            name1, 'X'
        );
    }
    else {
        player1 = std::make_shared<PyramidAIPlayer>(
            name1, 'X'
        );
    }

    std::string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    std::shared_ptr<bgf::Player<char>> player2;

    if (type2 == bgf::PlayerType::HUMAN) {
        player2 = std::make_shared<bgf::Player<char>>(
            name2, 'O', type2
        );
    }
    else if (type2 == bgf::PlayerType::RANDOM) {
        player2 = std::make_shared<bgf::RandomPlayer<char>>(
            name2, 'O'
        );
    }
    else {
        player2 = std::make_shared<PyramidAIPlayer>(
            name2, 'O'
        );
    }

    return {player1, player2};
}
