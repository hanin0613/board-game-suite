#include "NumericalPlayer.h"

#include <vector>

NumericalPlayer::NumericalPlayer(
    std::string name,
    int symbol,
    bgf::PlayerType type)
    : bgf::Player<int>(name, symbol, type)
{
}

std::optional<bgf::Move<int>>
NumericalPlayer::choose_move()
{
    const bgf::Board<int> *current_board = get_board_ptr();

    if (current_board == nullptr)
        return std::nullopt;

    std::vector<bgf::Move<int>> valid_moves =
        current_board->get_valid_moves(get_symbol());

    if (valid_moves.empty())
        return std::nullopt;

    const auto &matrix = current_board->get_board_matrix();

    int best_index = 0;
    int best_score = -1;

    for (int i = 0; i < static_cast<int>(valid_moves.size()); i++)
    {
        int x = valid_moves[i].get_x();
        int y = valid_moves[i].get_y();
        int number = valid_moves[i].get_symbol();

        int score = 0;

        // Check whether this move completes a winning row.
        if (matrix[x][0] != 0 &&
            matrix[x][1] != 0 &&
            matrix[x][2] != 0)
        {
            if (matrix[x][0] + matrix[x][1] +
                    matrix[x][2] ==
                15)
                score = 100;
        }

        // Check whether this move completes a winning column.
        int column_sum =
            matrix[0][y] + matrix[1][y] + matrix[2][y];

        int column_count = 0;

        for (int r = 0; r < 3; r++)
        {
            if (matrix[r][y] != 0)
                column_count++;
        }

        if (column_count == 2 && column_sum + number == 15)
            score = 100;

        // Check the main diagonal.
        if (x == y)
        {
            int sum =
                matrix[0][0] + matrix[1][1] + matrix[2][2];

            int count = 0;

            for (int k = 0; k < 3; k++)
            {
                if (matrix[k][k] != 0)
                    count++;
            }

            if (count == 2 && sum + number == 15)
                score = 100;
        }

        // Check the other diagonal.
        if (x + y == 2)
        {
            int sum =
                matrix[0][2] + matrix[1][1] + matrix[2][0];

            int count = 0;

            if (matrix[0][2] != 0)
                count++;
            if (matrix[1][1] != 0)
                count++;
            if (matrix[2][0] != 0)
                count++;

            if (count == 2 && sum + number == 15)
                score = 100;
        }

        // Prefer the center if no winning move exists.
        if (score < 100 && x == 1 && y == 1)
            score = 10;

        // Prefer corners after the center.
        else if (score < 100 &&
                 (x == 0 || x == 2) &&
                 (y == 0 || y == 2))
            score = 5;

        if (score > best_score)
        {
            best_score = score;
            best_index = i;
        }
    }

    return valid_moves[best_index];
}