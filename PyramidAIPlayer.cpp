#include "PyramidAIPlayer.h"
#include <limits>

namespace {

int minimax(
    const bgf::Board<char>& board,
    char currentSymbol,
    char aiSymbol,
    char opponentSymbol,
    int depth
) {
    bgf::Player<char> aiPlayer(
        "AI", aiSymbol, bgf::PlayerType::AI
    );

    bgf::Player<char> opponent(
        "Opponent", opponentSymbol, bgf::PlayerType::HUMAN
    );

    if (board.is_win(aiPlayer))
        return 10 - depth;

    if (board.is_win(opponent))
        return depth - 10;

    std::vector<bgf::Move<char>> moves =
        board.get_valid_moves(currentSymbol);

    if (moves.empty())
        return 0;

    bool maximizing = (currentSymbol == aiSymbol);

    int bestScore;

    if (maximizing)
        bestScore = std::numeric_limits<int>::min();
    else
        bestScore = std::numeric_limits<int>::max();

    for (const auto& move : moves) {

        auto testBoard = board.clone();

        if (testBoard == nullptr)
            continue;

        if (!testBoard->update_board(move))
            continue;

        char nextSymbol = (currentSymbol == aiSymbol)
                              ? opponentSymbol
                              : aiSymbol;

        int score = minimax(
            *testBoard,
            nextSymbol,
            aiSymbol,
            opponentSymbol,
            depth + 1
        );

        if (maximizing) {
            if (score > bestScore)
                bestScore = score;
        }
        else {
            if (score < bestScore)
                bestScore = score;
        }
    }

    return bestScore;
}

}

PyramidAIPlayer::PyramidAIPlayer(
    std::string name, char symbol
)
    : bgf::Player<char>(
        name, symbol, bgf::PlayerType::AI
    ) {
}

std::optional<bgf::Move<char>>
PyramidAIPlayer::choose_move() {

    const bgf::Board<char>* currentBoard = get_board_ptr();

    if (currentBoard == nullptr)
        return std::nullopt;

    char opponentSymbol = (symbol == 'X') ? 'O' : 'X';

    std::vector<bgf::Move<char>> moves =
        currentBoard->get_valid_moves(symbol);

    if (moves.empty())
        return std::nullopt;

    int bestScore = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> bestMove;

    for (const auto& move : moves) {

        auto testBoard = currentBoard->clone();

        if (testBoard == nullptr)
            continue;

        if (!testBoard->update_board(move))
            continue;

        int score = minimax(
            *testBoard,
            opponentSymbol,
            symbol,
            opponentSymbol,
            1
        );

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}