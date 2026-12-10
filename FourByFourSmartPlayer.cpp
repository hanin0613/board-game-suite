
#include "FourByFourSmartPlayer.h"

using Matrix = std::vector<std::vector<char>>;

bool check_win(const Matrix& board, char symbol) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 2; j++) {
            if (board[i][j] == symbol &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol)
                return true;
        }
    }

    for (int j = 0; j < 4; j++) {
        for (int i = 0; i < 2; i++) {
            if (board[i][j] == symbol &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol)
                return true;
        }
    }

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (board[i][j] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol)
                return true;

            if (board[i][j + 2] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j] == symbol)
                return true;
        }
    }

    return false;
}

int count_winning_moves(Matrix board, char symbol) {
    int count = 0;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (board[i][j] == symbol) {
                int dx[] = {-1, 1, 0, 0};
                int dy[] = {0, 0, -1, 1};

                for (int k = 0; k < 4; k++) {
                    int x = i + dx[k];
                    int y = j + dy[k];

                    if (x >= 0 && x < 4 && y >= 0 && y < 4 &&
                        board[x][y] == '\0') {

                        Matrix temp = board;
                        temp[i][j] = '\0';
                        temp[x][y] = symbol;

                        if (check_win(temp, symbol))
                            count++;
                    }
                }
            }
        }
    }

    return count;
}

FourByFourSmartPlayer::FourByFourSmartPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> FourByFourSmartPlayer::choose_move() {
    const auto* board =
        dynamic_cast<const FourByFourBoard*>(this->get_board_ptr());

    if (board == nullptr)
        return std::nullopt;

    auto moves = board->get_valid_moves(this->get_symbol());

    if (moves.empty())
        return std::nullopt;

    char symbol = this->get_symbol();
    char opponent = (symbol == 'O') ? 'X' : 'O';

    Matrix current = board->get_board_matrix();

    // First: choose a winning move
    for (const auto& move : moves) {
        Matrix temp = current;

        int from_x = move.get_from_x().value();
        int from_y = move.get_from_y().value();

        temp[from_x][from_y] = '\0';
        temp[move.get_x()][move.get_y()] = symbol;

        if (check_win(temp, symbol))
            return move;
    }

    // Second: choose a move that reduces opponent's winning chances
    int best_score = 100000;
    std::optional<bgf::Move<char>> best_move;

    for (const auto& move : moves) {
        Matrix temp = current;

        int from_x = move.get_from_x().value();
        int from_y = move.get_from_y().value();

        temp[from_x][from_y] = '\0';
        temp[move.get_x()][move.get_y()] = symbol;

        int score = count_winning_moves(temp, opponent);

        if (score < best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
