#include "FourByFourUI.h"
#include "FourByFourSmartPlayer.h"

FourByFourUI::FourByFourUI() : bgf::ConsoleUI<char>(4) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::string name1 = prompt_player_name("Player 1");

    std::cout << "\nChoose opponent:\n";
    std::cout << "1. Human\n";
    std::cout << "2. Random Computer\n";
    std::cout << "3. Smart AI\n";
    std::cout << "Your choice: ";

    int choice;
    std::cin >> choice;

    players[0] = std::make_shared<bgf::Player<char>>(
        name1, 'O', bgf::PlayerType::HUMAN
    );

    if (choice == 3) {
        players[1] = std::make_shared<FourByFourSmartPlayer>(
            "Smart AI", 'X'
        );
    }
    else if (choice == 2) {
        players[1] = std::make_shared<bgf::RandomPlayer<char>>(
            "Random Computer", 'X'
        );
    }
    else {
        std::string name2 = prompt_player_name("Player 2");

        players[1] = std::make_shared<bgf::Player<char>>(
            name2, 'X', bgf::PlayerType::HUMAN
        );
    }

    return players;
}

std::optional<bgf::Move<char>>
FourByFourUI::get_human_move(const bgf::Player<char>& player) {
    int from_row, from_col;
    int to_row, to_col;

    std::cout << player.get_name() << " ("
              << player.get_symbol() << ")\n";

    std::cout << "Enter the row of the token: ";
    std::cin >> from_row;

    std::cout << "Enter the column of the token: ";
    std::cin >> from_col;

    std::cout << "Enter the destination row: ";
    std::cin >> to_row;

    std::cout << "Enter the destination column: ";
    std::cin >> to_col;

    return bgf::Move<char>(
        to_row, to_col, player.get_symbol(),
        std::make_pair(from_row, from_col)
    );
}