#include "SUS_Game.h"
#include <cctype>
#include <iostream>
#include <limits>

//=================SUSBoard===================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    score = {0, 0};
}

int SUSBoard::count_SUS(int r, int c) const {
    int count = 0;
    auto check_line = [&](int r1, int c1, int r2, int c2, int r3, int c3) {
        if (board[r1][c1] == 'S' && board[r2][c2] == 'U' && board[r3][c3] == 'S') {
            if ((r == r1 && c == c1) || (r == r2 && c == c2) || (r == r3 && c == c3)) {
                count++;
            }
        }
    };
    for (int i = 0; i < 3; i++) {
        check_line(i, 0, i, 1, i, 2);
        check_line(0, i, 1, i, 2, i);
    }
    check_line(0, 0, 1, 1, 2, 2);
    check_line(0, 2, 1, 1, 2, 0);
    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char ch = static_cast<char>(
        std::toupper(static_cast<unsigned char>(move.get_symbol()))
    );
    if (!in_bounds(r, c)) {
        return false;
    }
    if (board[r][c] != BLANK) {
        return false;
    }
    if (ch != 'S' && ch != 'U') {
        return false;
    }
    board[r][c] = ch;
    int gained = count_SUS(r, c);
    int player_index = n_moves % 2;
    score[player_index] += gained;
    move_history.push_back(move);
    gained_history.push_back(gained);
    n_moves++;
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    if (n_moves == 0 || move_history.empty() || gained_history.empty()) {
        return false;
    }
    int r = move.get_x();
    int c = move.get_y();
    char ch = static_cast<char>(
        std::toupper(static_cast<unsigned char>(move.get_symbol()))
    );
    bgf::Move<char> last = move_history.back();
    if (last.get_x() != r || last.get_y() != c || last.get_symbol() != ch) {
        return false;
    }
    int player_index = (n_moves - 1) % 2;
    score[player_index] -= gained_history.back();
    board[r][c] = BLANK;
    move_history.pop_back();
    gained_history.pop_back();
    n_moves--;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) {
        return false;
    }
    char symbol = static_cast<char>(
        std::toupper(static_cast<unsigned char>(player.get_symbol()))
    );
    int index = (symbol == 'S') ? 0 : 1;
    return score[index] > score[1 - index];
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 9) {
        return false;
    }
    char symbol = static_cast<char>(
        std::toupper(static_cast<unsigned char>(player.get_symbol()))
    );
    int index = (symbol == 'S') ? 0 : 1;
    return score[index] < score[1 - index];
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves >= 9 && score[0] == score[1];
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    char ch = static_cast<char>(
        std::toupper(static_cast<unsigned char>(symbol))
    );
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, ch);
            }
        }
    }
    return moves;
}

int SUSBoard::get_score(int index) const {
    if (index < 0 || index >= 2) {
        return 0;
    }
    return score[index];
}

//=========================SUSConsole===================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (S)");
    bgf::PlayerType type1 = prompt_player_type("Player 1 (S)");
    std::string name2 = prompt_player_name("Player 2 (U)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (U)");
    std::shared_ptr<bgf::Player<char>> p1 =
        (type1 == bgf::PlayerType::RANDOM)
            ? std::static_pointer_cast<bgf::Player<char>>(
                  std::make_shared<bgf::RandomPlayer<char>>(name1, 'S')
              )
            : std::make_shared<bgf::Player<char>>(name1, 'S', type1);
    std::shared_ptr<bgf::Player<char>> p2 =
        (type2 == bgf::PlayerType::RANDOM)
            ? std::static_pointer_cast<bgf::Player<char>>(
                  std::make_shared<bgf::RandomPlayer<char>>(name2, 'U')
              )
            : std::make_shared<bgf::Player<char>>(name2, 'U', type2);
    return {p1, p2};
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {
    int r = 0;
    int c = 0;
    while (true) {
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and col (0-2): ";
        if (std::cin >> r >> c) {
            if (r < 0 || r >= 3 || c < 0 || c >= 3) {
                std::cout << "Out of bounds, please enter numbers between 0 and 2.\n";
                continue;
            }
            return bgf::Move<char>(r, c, player.get_symbol());
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input, please enter two numbers.\n";
    }
}




int main() {
    auto board = std::make_shared<SUSBoard>();
    auto ui = std::make_shared<SUSConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    if (const auto* sus_board = dynamic_cast<const SUSBoard*>(&engine.get_board())) {
    std::cout << "Final Score -> "
              << players[0]->get_name() << " (S): " << sus_board->get_score(0)
              << " | "
              << players[1]->get_name() << " (U): " << sus_board->get_score(1)
              << "\n";
    }
    return 0;
}