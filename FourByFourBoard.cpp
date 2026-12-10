#include "FourByFourBoard.h"
#include <cmath>

FourByFourBoard::FourByFourBoard() : Board<char>(4, 4) {

        board[0][0] = 'O';
        board[0][1] = 'X';
        board[0][2] = 'O';
        board[0][3] = 'X';

        board[3][0] = 'X';
        board[3][1] = 'O';
        board[3][2] = 'X';
        board[3][3] = 'O';
}
bool FourByFourBoard::has_legal_move(char symbol) const {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (board[i][j] == symbol) {

                if (i < 3 && board[i+1][j] == '\0') return true;
                if (j > 0 && board[i][j-1] == '\0') return true;
                if (j < 3 && board[i][j+1] == '\0') return true;
                if (i > 0 && board[i-1][j] == '\0') return true;

            }
        }
    }

    return false;
}

bool FourByFourBoard::update_board(const Move<char>& move)
{

    if (!move.has_origin()) {
        return false;
    }

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();

    int to_x = move.get_x();
    int to_y = move.get_y();

    if ( from_x > 3 || from_x < 0 || from_y > 3 || from_y < 0 || to_x > 3 || to_x < 0 || to_y > 3 || to_y < 0 ) {
        return false;
    }

    if (board[from_x][from_y] == '\0') {
        return false;
    }

    if (board[from_x][from_y] != move.get_symbol()) {
        return false;
    }

    if (board[to_x][to_y] != '\0') {
        return false;
    }

   if (abs(to_x - from_x) + abs(to_y - from_y) != 1) {
       return false;
   }

    board[from_x][from_y] = '\0';
    board[to_x][to_y] = move.get_symbol();

    n_moves ++ ;
    return true ;

}

bool FourByFourBoard::is_win(const Player<char> &player) const {
    char symbol = player.get_symbol();

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 2; j++) {
            if (board[i][j] == symbol && board[i][j+1] == symbol && board[i][j+2] == symbol ) {
                return true;
            }
        }
    }

    for (int j = 0; j < 4; j++) {
        for (int i = 0; i < 2; i++) {
            if (board[i][j] == symbol && board[i+1][j] == symbol && board[i+2][j] == symbol ) {
                return true;
            }
        }
    }

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (board[i][j] == symbol && board[i+1][j+1] == symbol && board[i+2][j+2] == symbol) {
                return true;
                }
        }
    }

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (board[i][j+2] == symbol && board[i+1][j+1] == symbol && board[i+2][j] == symbol) {
                return true;
                }
        }
    }

    return false ;
}

bool FourByFourBoard::is_lose(const Player<char>& player) const {
    return !has_legal_move(player.get_symbol());
}

bool FourByFourBoard::is_draw(const Player<char> &player) const {
    return false;
}
std::vector<Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            if (board[i][j] == symbol) {

                if (i > 0 && board[i - 1][j] == '\0') {
                    moves.push_back(Move<char>(i - 1, j, symbol, std::make_pair(i, j)));
                }

                if (i < 3 && board[i + 1][j] == '\0') {
                    moves.push_back(Move<char>(i + 1, j, symbol, std::make_pair(i, j)));
                }

                if (j > 0 && board[i][j - 1] == '\0') {
                    moves.push_back(Move<char>(i, j - 1, symbol, std::make_pair(i, j)));
                }

                if (j < 3 && board[i][j + 1] == '\0') {
                    moves.push_back(Move<char>(i, j + 1, symbol, std::make_pair(i, j)));
                }
            }
        }
    }

    return moves;
}