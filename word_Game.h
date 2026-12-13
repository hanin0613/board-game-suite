#pragma once
#include "BoardGame_Framework.h"
#include <unordered_set>
#include <array>
#include <vector>
#include <memory>
#include <string>
#include <optional>
#include <unordered_set>


class wordBoard : public bgf::Board<char> {
private:
	static constexpr char BLANK = ' ';
	static std::unordered_set<std::string> dictionary;
	static void load_dictionary(const std::string& filename, std::unordered_set<std::string>& dict);
	bool is_valid_word(const std::string& word) const;

public:
	wordBoard();
	bool update_board(const bgf::Move<char>& move) override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_lose(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
	bool check_for_words() const;

};



class wordConsoleUI : public bgf::ConsoleUI<char> {
public:
	wordConsoleUI();
	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
	std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};



class wordAIPlayer : public bgf::Player<char> {
public:
	wordAIPlayer(const std::string& name, char symbol);
	std::optional<bgf::Move<char>> choose_move() override;
};