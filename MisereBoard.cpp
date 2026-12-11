#include "MisereBoard.h"

MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK)
{
}

bool MisereBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != BLANK)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    ++n_moves;

    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = BLANK;
    --n_moves;

    return true;
}

bool MisereBoard::is_lose(
    const bgf::Player<char> &player) const
{
    char symbol = player.get_symbol();

    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol)
            return true;

        if (board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol)
            return true;
    }

    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol)
        return true;

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
        return true;

    return false;
}

bool MisereBoard::is_win(
    const bgf::Player<char> &player) const
{
    return false;
}

bool MisereBoard::is_draw(
    const bgf::Player<char> &player) const
{
    return n_moves == 9;
}

std::unique_ptr<bgf::Board<char>>
MisereBoard::clone() const
{
    return std::make_unique<MisereBoard>(*this);
}

std::vector<bgf::Move<char>>
MisereBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    if (symbol != 'X' && symbol != 'O')
        return moves;

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}