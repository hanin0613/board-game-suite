#include "MiserePlayer.h"

MisereAIPlayer::MisereAIPlayer(
    std::string name,
    char symbol)
    : bgf::Player<char>(
          std::move(name),
          symbol,
          bgf::PlayerType::AI)
{
}

char MisereAIPlayer::opponent_symbol() const
{
    return (symbol == 'X') ? 'O' : 'X';
}

int MisereAIPlayer::minimax(
    bgf::Board<char> &sim_board,
    int depth,
    bool is_maximizing) const
{
    bgf::Player<char> self_probe(
        name, symbol, bgf::PlayerType::AI);

    bgf::Player<char> opp_probe(
        "Opponent",
        opponent_symbol(),
        bgf::PlayerType::HUMAN);

    // AI loses if it creates three consecutive symbols
    if (sim_board.is_lose(self_probe))
        return -10 + depth;

    // Opponent loses if they create three consecutive symbols
    if (sim_board.is_lose(opp_probe))
        return 10 - depth;

    if (sim_board.is_draw(self_probe))
        return 0;

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        for (const auto &move :
             sim_board.get_valid_moves(symbol))
        {
            sim_board.update_board(move);

            int score = minimax(
                sim_board,
                depth + 1,
                false);

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
        }

        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();

        for (const auto &move :
             sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);

            int score = minimax(
                sim_board,
                depth + 1,
                true);

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
        }

        return best_score;
    }
}

std::optional<bgf::Move<char>>
MisereAIPlayer::choose_move()
{
    const bgf::Board<char> *board = get_board_ptr();

    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board =
        board->clone();

    if (!sim_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> candidates =
        sim_board->get_valid_moves(symbol);

    if (candidates.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move =
        std::nullopt;

    for (const auto &move : candidates)
    {
        sim_board->update_board(move);

        int score = minimax(
            *sim_board,
            0,
            false);

        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}