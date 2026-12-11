#include "DiamondBoard.h"

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, EMPTY)
{
}

bool DiamondBoard::is_valid_cell(int x, int y) const
{
    if (!in_bounds(x, y))
        return false;

    int row = x;

    if (row == 0 || row == 4)
        return y == 2;

    if (row == 1 || row == 3)
        return y >= 1 && y <= 3;

    return true;
}

bool DiamondBoard::update_board(
    const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!is_valid_cell(x, y))
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    if (board[x][y] != EMPTY)
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

bool DiamondBoard::has_winning_lines(char symbol) const
{
    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    std::vector<std::vector<std::pair<int,int>>> lines3;
    std::vector<std::vector<std::pair<int,int>>> lines4;

    for (int x = 0; x < 5; x++)
    {
        for (int y = 0; y < 5; y++)
        {
            if (board[x][y] != symbol)
                continue;

            for (int d = 0; d < 4; d++)
            {
                int dx = directions[d][0];
                int dy = directions[d][1];

                for (int len = 3; len <= 4; len++)
                {
                    std::vector<std::pair<int,int>> line;
                    bool valid = true;

                    for (int k = 0; k < len; k++)
                    {
                        int nx = x + k * dx;
                        int ny = y + k * dy;

                        if (!is_valid_cell(nx, ny) ||
                            board[nx][ny] != symbol)
                        {
                            valid = false;
                            break;
                        }

                        line.push_back({nx, ny});
                    }

                    if (valid)
                    {
                        if (len == 3)
                            lines3.push_back(line);
                        else
                            lines4.push_back(line);
                    }
                }
            }
        }
    }

    for (const auto& shortLine : lines3)
    {
        for (const auto& longLine : lines4)
        {
            int common = 0;

            for (const auto& a : shortLine)
            {
                for (const auto& b : longLine)
                {
                    if (a == b)
                        common++;
                }
            }

            if (common == 1)
            {
                bool sameDirection = false;

                auto getDirection = [](const auto& line)
                {
                    return std::make_pair(
                        line[1].first - line[0].first,
                        line[1].second - line[0].second
                    );
                };

                for (int d = 0; d < 4; d++)
                {
                    auto dir = getDirection(shortLine);

                    if (dir.first == directions[d][0] &&
                        dir.second == directions[d][1])
                    {
                        auto other = getDirection(longLine);

                        if (other == dir)
                            sameDirection = true;
                    }
                }

                if (!sameDirection)
                    return true;
            }
        }
    }

    return false;
}

bool DiamondBoard::is_win(
    const bgf::Player<char>& player) const
{
    return has_winning_lines(player.get_symbol());
}

bool DiamondBoard::is_draw(
    const bgf::Player<char>& player) const
{
    return n_moves == 13 &&
           !has_winning_lines('X') &&
           !has_winning_lines('O');
}

bool DiamondBoard::undo_move(
    const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!is_valid_cell(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = EMPTY;
    n_moves--;

    return true;
}

std::unique_ptr<bgf::Board<char>>
DiamondBoard::clone() const
{
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>>
DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    if (symbol != 'X' && symbol != 'O')
        return moves;

    for (int x = 0; x < 5; x++)
    {
        for (int y = 0; y < 5; y++)
        {
            if (is_valid_cell(x, y) &&
                board[x][y] == EMPTY)
            {
                moves.emplace_back(x, y, symbol);
            }
        }
    }

    return moves;
}

std::vector<std::vector<char>>
DiamondBoard::get_display_matrix() const
{
    std::vector<std::vector<char>> display = board;

    for (int x = 0; x < 5; x++)
    {
        for (int y = 0; y < 5; y++)
        {
            if (!is_valid_cell(x, y))
                display[x][y] = ' ';
        }
    }

    return display;
}