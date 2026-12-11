#include "FiveByFive_Game.h"
#include <iostream>
#include <limits>

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, BLANK) {}

int FiveByFiveBoard::count_three_in_a_row(char sym) const {
	int count = 0;

	for (int r = 0; r < 5; r++) {
		for (int c = 0; c <= 2; c++) {
			if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym) {
				count++;
			}
		}
	}

	for (int r = 0; r <= 2; r++) {
		for (int c = 0; c < 5; c++) {
			if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym) {
				count++;
			}
		}
	}

	for (int r = 0; r <= 2; r++) {
		for (int c = 0; c <= 2; c++) {
			if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym) {
				count++;
			}
		}
	}

	for (int r = 0; r <= 2; r++) {
		for (int c = 2; c < 5; c++) {
			if (board[r][c] == sym && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym) {
				count++;
			}
		}
	}

	return count;
}


bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char sym = move.get_symbol();

	if (!in_bounds(x, y) || board[x][y] != BLANK) {
		return false;
	}

	board[x][y] = sym;
	++n_moves;
	return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
	if (n_moves < 24) return false;
	char sym = player.get_symbol();
	char opp_sym = (sym == 'X') ? 'O' : 'X';
	int my_score = count_three_in_a_row(sym);
	int opp_score = count_three_in_a_row(opp_sym);
	return my_score > opp_score;
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
	if (n_moves < 24) return false;
	char sym = player.get_symbol();
	char opp_sym = (sym == 'X') ? 'O' : 'X';
	int my_score = count_three_in_a_row(sym);
	int opp_score = count_three_in_a_row(opp_sym);
	return opp_score > my_score;
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
	if (n_moves < 24) return false;
	char sym = player.get_symbol();
	char opp_sym = (sym == 'X') ? 'O' : 'X';
	int my_score = count_three_in_a_row(sym);
	int opp_score = count_three_in_a_row(opp_sym);
	return my_score == opp_score;
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	moves.reserve(25 - n_moves);
	for (int r = 0; r < 5; ++r) {
		for (int c = 0; c < 5; ++c) {
			if (board[r][c] == BLANK) {
				moves.emplace_back(r, c, symbol);
			}
		}
	}
	return moves;
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
	return std::make_unique<FiveByFiveBoard>(*this);
}





FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(5) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
	auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);

		switch (type) {
		case bgf::PlayerType::RANDOM:
			return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
		case bgf::PlayerType::HUMAN:
			return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
		case bgf::PlayerType::AI:
			return std::make_shared<FiveByFiveAIPlayer>(name, symbol, 3);
		default:
			return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
		}
		};

	return {
		create_player("Player X", 'X'),
		create_player("Player O", 'O')
	};
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
	int x, y;
	std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter x and y (0 to 4): ";

	while (!(std::cin >> x >> y) || x < 0 || x >= 5 || y < 0 || y >= 5) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
	}

	return bgf::Move<char>(x, y, player.get_symbol());
}



FiveByFiveAIPlayer::FiveByFiveAIPlayer(const std::string& name, char symbol, int depth)
	: bgf::Player<char>(name, symbol, bgf::PlayerType::AI), max_depth(depth) {}

int FiveByFiveAIPlayer::evaluate(const FiveByFiveBoard& board) const {
	char ai_sym = get_symbol();
	char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

	int score = (board.count_three_in_a_row(ai_sym) - board.count_three_in_a_row(opp_sym)) * 10;

	for (int r = 1; r <= 3; ++r) {
		for (int c = 1; c <= 3; ++c) {
			char cell = board.get_cell(r, c);
			if (cell == ai_sym) score += 1;
			else if (cell == opp_sym) score -= 1;
		}
	}
	return score;
}

int FiveByFiveAIPlayer::minimax(FiveByFiveBoard& board, int depth, int alpha, int beta, bool is_maximizing) const {
	if (depth == 0 || board.get_n_moves() == 24) {
		return evaluate(board);
	}

	char ai_sym = get_symbol();
	char opp_sym = (ai_sym == 'X') ? 'O' : 'X';
	char curr_sym = is_maximizing ? ai_sym : opp_sym;

	auto moves = board.get_valid_moves(curr_sym);
	if (moves.empty()) {
		return evaluate(board);
	}

	if (is_maximizing) {
		int best = -100000;
		for (const auto& m : moves) {
			auto next_b = board.clone();
			auto* sim = dynamic_cast<FiveByFiveBoard*>(next_b.get());
			if (!sim) continue;

			sim->update_board(m);
			int val = minimax(*sim, depth - 1, alpha, beta, false);
			best = std::max(best, val);
			alpha = std::max(alpha, best);
			if (beta <= alpha) break;
		}
		return best;
	}
	else {
		int best = 100000;
		for (const auto& m : moves) {
			auto next_b = board.clone();
			auto* sim = dynamic_cast<FiveByFiveBoard*>(next_b.get());
			if (!sim) continue;

			sim->update_board(m);
			int val = minimax(*sim, depth - 1, alpha, beta, true);
			best = std::min(best, val);
			beta = std::min(beta, best);
			if (beta <= alpha) break;
		}
		return best;
	}
}

std::optional<bgf::Move<char>> FiveByFiveAIPlayer::choose_move() {
	const auto* board_ptr = get_board_ptr();
	if (!board_ptr) return std::nullopt;

	auto moves = board_ptr->get_valid_moves(get_symbol());
	if (moves.empty()) return std::nullopt;

	int best_score = -100000;
	bgf::Move<char> best_move = moves[0];

	for (const auto& m : moves) {
		auto next_b = board_ptr->clone();
		auto* sim = dynamic_cast<FiveByFiveBoard*>(next_b.get());
		if (!sim) continue;

		sim->update_board(m);
		int score = minimax(*sim, max_depth - 1, -100000, 100000, false);
		if (score > best_score) {
			best_score = score;
			best_move = m;
		}
	}

	return best_move;
}
