#include "PyramidBoard.h"

bool PyramidBoard::is_valid_cell(int x, int y) const {

    if (x == 0 && y == 2) {
        return true;
    }

    if (x == 1 && y >= 1 && y <= 3) {
        return true;
    }

    if (x == 2 && y >= 0 && y <= 4) {
        return true;
    }

    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char> &move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (symbol != 'X' && symbol != 'O')
        return false;

    if (!in_bounds(x, y))
        return false;

    if (!is_valid_cell(x, y))
        return false;

    if (board[x][y] != '0')
        return false;

    board[x][y] = symbol;

    n_moves++;

    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char> &player) const {
    char symbol = player.get_symbol();

    if (board[1][1] == symbol &&
    board[1][2] == symbol &&
    board[1][3] == symbol) {
        return true;
    }

    if (board[2][0] == symbol &&
    board[2][1] == symbol &&
    board[2][2] == symbol) {
        return true;
    }

    if (board[2][1] == symbol &&
    board[2][2] == symbol &&
    board[2][3] == symbol) {
        return true;
    }

    if (board[2][2] == symbol &&
    board[2][3] == symbol &&
    board[2][4] == symbol) {
        return true;
    }

    if (board[0][2] == symbol &&
    board[1][2] == symbol &&
    board[2][2] == symbol) {
        return true;
    }

    if (board[0][2] == symbol &&
    board[1][3] == symbol &&
    board[2][4] == symbol) {
        return true;
    }

    if (board[0][2] == symbol &&
    board[1][1] == symbol &&
    board[2][0] == symbol) {
        return true;
    }

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int x = 0; x < 3; x++) {
        for (int y = 0; y < 5; y++) {
            if (is_valid_cell(x, y) && board[x][y] == '0') {
                moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }
    }

    return moves;
}
bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || !is_valid_cell(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = '0';
    n_moves--;

    return true;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    auto copy = std::make_unique<PyramidBoard>();

    copy->board = board;
    copy->n_moves = n_moves;

    return copy;
}