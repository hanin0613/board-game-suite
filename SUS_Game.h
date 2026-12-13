#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <vector>
#include <array>
#include <optional>

class SUSBoard : public bgf::Board<char> {
    private:
    static constexpr char BLANK = ' ';
    std::array<int, 2> score{0, 0};
    int count_SUS(int r, int c) const;
    std::vector<bgf::Move<char>> move_history;
    std::vector<int> gained_history;

    public:
    SUSBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    int get_score(int index) const;
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
    public:
    SUSConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};


