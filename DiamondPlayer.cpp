#include "DiamondPlayer.h"

#include <algorithm>
#include <limits>
#include <utility>

// ==================== DiamondSmartAI ====================

DiamondSmartAI::DiamondSmartAI(std::string name, char symbol)
    : bgf::Player<char>(
        std::move(name),
        symbol,
        bgf::PlayerType::AI)
{
}

char DiamondSmartAI::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondSmartAI::evaluate_board(
    const bgf::Board<char>& sim_board,
    int depth
) const
{
    bgf::Player<char> self(
        this->name, this->symbol, bgf::PlayerType::AI
    );

    bgf::Player<char> opponent(
        "Opponent", opponent_symbol(), bgf::PlayerType::HUMAN
    );

    if (sim_board.is_win(self))
        return 100 - depth;

    if (sim_board.is_win(opponent))
        return depth - 100;

    if (sim_board.is_draw(self))
        return 0;

    const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };

    int score = 0;

    for (int x = 0; x < 5; x++)
    {
        for (int y = 0; y < 5; y++)
        {
            for (int d = 0; d < 4; d++)
            {
                int dx = directions[d][0];
                int dy = directions[d][1];

                for (int length = 3; length <= 4; length++)
                {
                    int own = 0;
                    int empty = 0;
                    bool blocked = false;

                    for (int k = 0; k < length; k++)
                    {
                        int nx = x + k * dx;
                        int ny = y + k * dy;

                        if (nx < 0 || nx >= 5 ||
                            ny < 0 || ny >= 5)
                        {
                            blocked = true;
                            break;
                        }

                        char cell = sim_board.get_cell(nx, ny);

                        if (cell == this->symbol)
                            own++;
                        else if (cell == opponent_symbol())
                            blocked = true;
                        else
                            empty++;
                    }

                    if (!blocked)
                    {
                        int value = (length == 3) ? 2 : 3;

                        if (own == 1)
                            score += value;
                        else if (own == 2)
                            score += value * 4;
                        else if (own == 3 && length == 4)
                            score += value * 12;
                    }
                }
            }
        }
    }

    return score;
}

int DiamondSmartAI::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing,
    int alpha,
    int beta
) const
{
    const int MAX_DEPTH = 5;

    int current_score = evaluate_board(sim_board, depth);

    if (std::abs(current_score) >= 100 ||
        sim_board.is_draw(
            bgf::Player<char>(
                "Self", this->symbol, bgf::PlayerType::AI
            )
        ) ||
        depth >= MAX_DEPTH)
    {
        return current_score;
    }

    char current_symbol = is_maximizing
        ? this->symbol
        : opponent_symbol();

    std::vector<bgf::Move<char>> moves =
        sim_board.get_valid_moves(current_symbol);

    if (moves.empty())
        return current_score;

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : moves)
        {
            sim_board.update_board(move);

            int score = minimax(
                sim_board, depth + 1, false, alpha, beta
            );

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : moves)
        {
            sim_board.update_board(move);

            int score = minimax(
                sim_board, depth + 1, true, alpha, beta
            );

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }
}

std::optional<bgf::Move<char>>
DiamondSmartAI::choose_move()
{
    const bgf::Board<char>* original_board =
        this->get_board_ptr();

    if (!original_board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board =
        original_board->clone();

    if (!sim_board)
        return std::nullopt;

    auto moves = sim_board->get_valid_moves(this->symbol);

    if (moves.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move;

    for (const auto& move : moves)
    {
        sim_board->update_board(move);

        int score = minimax(
            *sim_board,
            1,
            false,
            std::numeric_limits<int>::min(),
            std::numeric_limits<int>::max()
        );

        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}