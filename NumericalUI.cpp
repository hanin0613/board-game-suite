#include "NumericalUI.h"

#include <iostream>
#include <limits>

NumericalUI::NumericalUI()
    : bgf::ConsoleUI<int>(3)
{
}

std::array<std::shared_ptr<bgf::Player<int>>, 2>
NumericalUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;

    std::string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    std::string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    // Create Player 1.
    if (type1 == bgf::PlayerType::RANDOM)
    {
        players[0] =
            std::make_shared<bgf::RandomPlayer<int>>(name1, 1);
    }
    else
    {
        players[0] =
            std::make_shared<NumericalPlayer>(name1, 1, type1);
    }

    // Create Player 2.
    if (type2 == bgf::PlayerType::RANDOM)
    {
        players[1] =
            std::make_shared<bgf::RandomPlayer<int>>(name2, 2);
    }
    else
    {
        players[1] =
            std::make_shared<NumericalPlayer>(name2, 2, type2);
    }

    return players;
}

std::optional<bgf::Move<int>>
NumericalUI::get_human_move(const bgf::Player<int> &player)
{
    int row, column, number;

    std::cout << "\n"
              << player.get_name()
              << ", enter row (0-2): ";

    if (!(std::cin >> row))
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    std::cout << "Enter column (0-2): ";

    if (!(std::cin >> column))
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    std::cout << "Enter number: ";

    if (!(std::cin >> number))
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<int>(row, column, number);
}