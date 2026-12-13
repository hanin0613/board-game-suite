#include "word_game.h"
#include "BoardGame_Framework.h"
#include <fstream>
#include <cstdlib>
#include <unordered_set>



wordBoard::wordBoard() :bgf::Board<char>(3, 3, BLANK) {
	if (dictionary.empty()) {
		load_dictionary("dictionary.txt", dictionary);
	}
}

std::unordered_set<std::string> wordBoard::dictionary;

void wordBoard::load_dictionary(const std::string& filename, std::unordered_set<std::string>& dict) {
	std::ifstream file(filename);
	std::string word;
	while (file >> word) {
		for (auto& c : word) {
			c = std::toupper(c);
		}
		dict.insert(word);
	}
}

bool wordBoard::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char sym = std::toupper(move.get_symbol());
	if (!in_bounds(x, y) || board[x][y] != BLANK || !std::isalpha(sym)) {
		return false;
	}
	board[x][y] = sym;
	++n_moves;
	return true;
}

bool wordBoard::is_valid_word(const std::string& word) const {
	std::string upper_word = word;
	for (auto& c : upper_word) {
		c = std::toupper(c);
	}
	return dictionary.find(upper_word) != dictionary.end();
}

bool wordBoard::check_for_words() const {
	for (int r = 0; r < rows; ++r) {
		std::string row_word = { board[r][0], board[r][1], board[r][2] };
		if (is_valid_word(row_word)) return true;
	}

	for (int c = 0; c < columns; ++c) {
		std::string col_word = { board[0][c], board[1][c], board[2][c] };
		if (is_valid_word(col_word)) return true;
	}

	std::string diag1_word = { board[0][0], board[1][1], board[2][2] };
	std::string diag2_word = { board[0][2], board[1][1], board[2][0] };
	if (is_valid_word(diag1_word) || is_valid_word(diag2_word)) return true;

	return false;
}

bool wordBoard::is_win(const bgf::Player<char>& player) const {
	if ((check_for_words() && player.get_symbol() == 'X' && n_moves % 2 == 1) ||
		(check_for_words() && player.get_symbol() == 'O' && n_moves % 2 == 0)) {

		return true;
	}

	return false;
}

bool wordBoard::is_lose(const bgf::Player<char>& player) const {
	if ((check_for_words() && player.get_symbol() == 'X' && n_moves % 2 == 0) ||
		(check_for_words() && player.get_symbol() == 'O' && n_moves % 2 == 1)) {

		return true;
	}
	return false;
}

bool wordBoard::is_draw(const bgf::Player<char>& player) const {
	if (n_moves == 9 && !check_for_words()) {
		return true;
	}
	return false;
}

std::vector<bgf::Move<char>> wordBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	for (int i = 0; i < rows; ++i) {
		for (int j = 0; j < columns; ++j) {
			if (board[i][j] == BLANK) {
				moves.emplace_back(i, j, char(rand() % 26 + 'A'));
			}
		}
	}
	return moves;
}

std::unique_ptr<bgf::Board<char>> wordBoard::clone() const {
	return std::make_unique<wordBoard>(*this);
}



wordConsoleUI::wordConsoleUI() : bgf::ConsoleUI<char>() {}

std::optional<bgf::Move<char>> wordConsoleUI::get_human_move(const bgf::Player<char>& player) {
	int x, y;
	char symbol = player.get_symbol();
	std::cout << player.get_name() << "'s turn (" << symbol << "). Enter row and column (0-2) and character: ";
	while (true) {
		if (std::cin >> x >> y >> symbol && x >= 0 && x < 3 && y >= 0 && y < 3) {
			return bgf::Move<char>(x, y, symbol);
		}
		else {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid input. Please enter row and column (0-2) and character: ";
		}
	}
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> wordConsoleUI::setup_players() {
	auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);
		switch (type) {
		case bgf::PlayerType::RANDOM:
			return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
		case bgf::PlayerType::HUMAN:
			return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
		case bgf::PlayerType::AI:
			return std::make_shared<wordAIPlayer>(name, symbol);
		default:
			return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
		}
		};
	return {
		create_player("Player X", 'X'),
		create_player("Player O", 'O')
	};
}



wordAIPlayer::wordAIPlayer(const std::string& name, char symbol)
	: bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> wordAIPlayer::choose_move() {
	const auto* board_ptr = get_board_ptr();
	if (!board_ptr) return std::nullopt;

	const auto* w_board = dynamic_cast<const wordBoard*>(board_ptr);
	if (!w_board) return std::nullopt;

	for (int r = 0; r < 3; ++r) {
		for (int c = 0; c < 3; ++c) {
			if (w_board->get_cell(r, c) == ' ') {  
				for (char ch = 'A'; ch <= 'Z'; ++ch) {
					auto next_b = w_board->clone();
					auto* sim = dynamic_cast<wordBoard*>(next_b.get());
					bgf::Move<char> test_move(r, c, ch);
					if (sim && sim->update_board(test_move) && sim->check_for_words()) {
						return test_move; 
					}
				}
			}
		}
	}

	std::vector<bgf::Move<char>> safe_moves;
	for (int r = 0; r < 3; ++r) {
		for (int c = 0; c < 3; ++c) {
			if (w_board->get_cell(r, c) == ' ') {
				for (char ch : {'E', 'A', 'O', 'T', 'S', 'R', 'N', 'L'}) {
					auto next_b = w_board->clone();
					auto* sim = dynamic_cast<wordBoard*>(next_b.get());
					bgf::Move<char> test_move(r, c, ch);
					if (sim && sim->update_board(test_move)) {
						bool opp_can_win = false;
						for (int r2 = 0; r2 < 3 && !opp_can_win; ++r2) {
							for (int c2 = 0; c2 < 3 && !opp_can_win; ++c2) {
								if (sim->get_cell(r2, c2) == ' ') {
									for (char ch2 = 'A'; ch2 <= 'Z'; ++ch2) {
										auto next_b2 = sim->clone();
										auto* sim2 = dynamic_cast<wordBoard*>(next_b2.get());
										if (sim2 && sim2->update_board(bgf::Move<char>(r2, c2, ch2)) && sim2->check_for_words()) {
											opp_can_win = true;
											break;
										}
									}
								}
							}
						}
						if (!opp_can_win) {
							safe_moves.push_back(test_move);
						}
					}
				}
			}
		}
	}

	if (!safe_moves.empty()) {
		return safe_moves[std::rand() % safe_moves.size()];
	}

	auto fallback = w_board->get_valid_moves(get_symbol());
	if (!fallback.empty()) return fallback[0];
	return std::nullopt;
}