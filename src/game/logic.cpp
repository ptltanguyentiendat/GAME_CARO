#include "logic.h"


#include "../utils/logger.h"


void Logic::initBoard(char board[][BOARD_N_MAX], const int size) {
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            board[i][j] = '-';
        }
    }
}


bool Logic::isValidMove(const char board[][BOARD_N_MAX], const int size, const int row, const int col) {
    if(row < 0 || row >= size || col < 0 || col >= size)
       return false;
    if(board[row][col] != '-')
       return false;
    return true;
}


void Logic::makeMove(char board[][BOARD_N_MAX], const int row, const int col, const char symbol) {
    board[row][col] = symbol;
}


EndRule Logic::endRuleForGoal(const int goal) {
    return (goal <= 3) ? EndRule::NONE : EndRule::OPEN_TWO;
}


bool Logic::isEmptyHead(const char board[][BOARD_N_MAX], const int size, int x, int y, const char ) {
    if(x < 0 || x >= size || y < 0 || y >= size)
       return false;
    if(board[x][y] == '-')
       return true;
    return false;
}


bool Logic::checkWin(char board[][BOARD_N_MAX], const int size, const char symbol, const int goal, EndRule rule) {

    int dRow[] = {0, 1, 1, 1};
    int dCol[] = {1, 0, 1, -1};
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            if (board[i][j] != symbol)
                continue;

            for (int k = 0; k < 4; k++)
            {

                int prev_i = i - dRow[k];
                int prev_j = j - dCol[k];
                if (prev_i >= 0 && prev_i < size && prev_j >= 0 && prev_j < size && board[prev_i][prev_j] == symbol) {
                    continue;
                }


                int count = 1;
                int next_i = i + dRow[k];
                int next_j = j + dCol[k];

                while (next_i >= 0 && next_i < size && next_j >= 0 && next_j < size && board[next_i][next_j] == symbol) {
                    count++;
                    next_i += dRow[k];
                    next_j += dCol[k];
                }

                if (count < goal)
                    continue;

                int head1_x = prev_i;
                int head1_y = prev_j;

                int head2_x = next_i;
                int head2_y = next_j;

                bool head1 = isEmptyHead(board, size, head1_x, head1_y, symbol);
                bool head2 = isEmptyHead(board, size, head2_x, head2_y, symbol);

                if (rule == EndRule::NONE)
                    {
                        return true;
                    }
                    else if (rule == EndRule::OPEN_ONE)
                    {
                        if (head1 || head2)
                        {
                            return true;
                        }
                    }
                    else
                    {
                        if (head1 && head2)
                        {
                            return true;
                        }
                    }
            }
        }
    }
    return false;
}


bool Logic::checkDraw(char board[][BOARD_N_MAX], const int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
           if (board[i][j] == '-')
              return false;
        }
    }
    return true;
}


std::optional<WinLine> Logic::getWinLine(
    const char board[][BOARD_N_MAX],
    const int size,
    const char symbol,
    const int goal,
    EndRule rule) {


    int dRow[] = {0, 1, 1, 1};
    int dCol[] = {1, 0, 1, -1};

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (board[i][j] != symbol) continue;

            for (int k = 0; k < 4; k++) {
                int prev_i = i - dRow[k];
                int prev_j = j - dCol[k];
                if (prev_i >= 0 && prev_i < size && prev_j >= 0 && prev_j < size && board[prev_i][prev_j] == symbol) {
                    continue;
                }

                int count = 1;
                int next_i = i + dRow[k];
                int next_j = j + dCol[k];

                while (next_i >= 0 && next_i < size && next_j >= 0 && next_j < size && board[next_i][next_j] == symbol) {
                    count++;
                    next_i += dRow[k];
                    next_j += dCol[k];
                }

                if (count >= goal) {
                    bool isHead1Open = isEmptyHead(board, size, prev_i, prev_j, symbol);
                    bool isHead2Open = isEmptyHead(board, size, next_i, next_j, symbol);

                    bool isWin = false;

                    if (rule == EndRule::NONE) {
                        isWin = true;
                    }
                    else if (rule == EndRule::OPEN_ONE) {
                        isWin = (isHead1Open || isHead2Open);
                    }
                    else {
                        isWin = (isHead1Open && isHead2Open);
                    }

                    if (isWin) {
                        WinLine winLine;
                        for (int step = 0; step < count; step++) {
                            winLine.cells.push_back({i + step * dRow[k], j + step * dCol[k]});
                        }
                        return winLine;
                    }
                }
            }
        }
    }
    return std::nullopt;
}
