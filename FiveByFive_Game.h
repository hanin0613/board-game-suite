#pragma once
#include <array>
#include <vector>
#include <memory>
#include <string>
#include <optional>
#include "BoardGame_Framework.h"


class FiveByFiveBoard : public bgf::Board<char> {
private:
	static constexpr char BLANK = ' ';

public:
	int count_three_in_a_row(char sym) const;
	FiveByFiveBoard();
	bool update_board(const bgf::Move<char>& move) override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_lose(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
};

class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
public:
	FiveByFiveConsoleUI();
	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
	std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};


class FiveByFiveAIPlayer : public bgf::Player<char> {
private:
	int max_depth = 3;
	int evaluate(const FiveByFiveBoard& board) const;
	int minimax(FiveByFiveBoard& board, int depth, int alpha, int beta, bool is_maximizing) const;

public:
	FiveByFiveAIPlayer(const std::string& name, char symbol, int depth = 3);
	std::optional<bgf::Move<char>> choose_move() override;
};

