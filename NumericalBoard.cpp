#include "NumericalBoard.h"

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != 0)
        return false;

    if (number < 1 || number> 9 )
        return false;

    if (n_moves % 2 == 0 && number % 2 == 0)
        return false;

    if (n_moves % 2 != 0 && number % 2 != 0)
        return false;

    for (int i = 0 ; i < 3 ; i++ ) {

        for (int j = 0 ; j < 3 ; j++ ) {

            if ( board[i][j] == number)
                return false;

        }

    }

    board[x][y] = number;
    last_number = number;
    last_x = x;
    last_y = y;
    n_moves++;
    return true;

}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const
{

    if (last_x == -1 || last_y == -1)
        return false;

    if (player.get_symbol() == 1 && last_number % 2 == 0) {
        return false;
    }
    if (player.get_symbol() == 2 && last_number % 2 != 0) {
        return false;
    }

    if (board[last_x][0] + board[last_x][1] + board[last_x][2] == 15 &&
    board[last_x][0] != 0 && board[last_x][1] != 0 && board[last_x][2] != 0)
        return true;

    if (board[0][last_y] + board[1][last_y] + board[2][last_y] == 15 &&
    board[0][last_y] != 0 && board[1][last_y] != 0 && board[2][last_y] != 0)
        return true;

    if (last_x == last_y) {
        if (board[0][0] + board[1][1] + board[2][2] == 15 &&
    board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0)
            return true;
    }

    if (last_x + last_y == 2) {
        if (board[0][2] + board[1][1] + board[2][0] == 15 &&
    board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0)
            return true;
    }

    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const
{
    return n_moves == 9;
}

std::vector<bgf::Move<int>>
NumericalBoard::get_valid_moves(int symbol) const
{
    std::vector<bgf::Move<int>> moves;

    if (symbol != 1 && symbol != 2)
        return moves;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] != 0)
                continue;

            for (int number = 1; number <= 9; number++)
            {
                if (symbol == 1 && number % 2 == 0)
                    continue;

                if (symbol == 2 && number % 2 != 0)
                    continue;

                bool used = false;

                for (int r = 0; r < 3; r++)
                {
                    for (int c = 0; c < 3; c++)
                    {
                        if (board[r][c] == number)
                            used = true;
                    }
                }

                if (!used)
                {
                    moves.emplace_back(i, j, number);
                }
            }
        }
    }

    return moves;
}