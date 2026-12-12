#include "Four-in-a-row_Game.h" 
#include <iostream>
#include <limits>

//===============FourInARowBoard=================

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
    }

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();
    if (col < 0 || col >= columns) {
        return false;
    }
    for (int i = rows - 1; i >= 0; i--) {
        if (board[i][col] == BLANK) {
            board[i][col] = sym;
            n_moves++;
            return true;
        }
    }
    return false;
}

bool FourInARowBoard::check_four(char symbol) const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] != symbol) {
                continue;
            }
            // horizontal
            if (j + 3 < columns && board[i][j + 1] == symbol && board[i][j + 2] == symbol && board[i][j + 3] == symbol) {
                return true;
            }
            // vertical
            if (i + 3 < rows && board[i + 1][j] == symbol && board[i + 2][j] == symbol && board[i + 3][j] == symbol) {
                return true;
            }
            // diagonal (down right)
            if (i + 3 < rows && j + 3 < columns && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol && board [i + 3][j + 3] == symbol) {
                return true;
            }
            // diagonal (down left)
            if (i + 3 < rows && j - 3 >= 0 && board[i + 1][j - 1] == symbol && board [i + 2][j- 2] == symbol && board[i + 3][j - 3] == symbol) {
                return true;
            }
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    return check_four(player.get_symbol());
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == rows * columns) && !is_win(player);
}

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) {
        return false;
    }
    for (int i = 0; i < rows; i++) {
        if (board[i][col] != BLANK) {
            board[i][col] = BLANK;
            n_moves--;
            return true;
        }
    }
    return false;
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int j = 0; j < columns; j++) {
        if (board[0][j] == BLANK) {
            moves.push_back(bgf::Move<char>(0, j, symbol));
        }
    }
    return moves;
}

// =================FourInARowConsoleUI====================

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
    }
std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter column (0 to 6): ";
    while (!(std::cin >> col) || col < 0 || col > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a column number between 0 and 6: ";
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}




int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto players = ui->setup_players();
    auto board = std::make_shared<FourInARowBoard>();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    return 0;
}

