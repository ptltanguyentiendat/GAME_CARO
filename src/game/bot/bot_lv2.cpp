#include "bot_lv2.h"


#include <cmath>

#include "../../utils/logger.h"
#include "../logic.h"


namespace {


    int evaluateThreat(char board[][BOARD_N_MAX], int size, int goal, int row, int col, char symbol) {
        int dx[4] = {0, 1, 1, 1};
        int dy[4] = {1, 0, 1, -1};

        int maxScore = 0;

        for (int d = 0; d < 4; d++) {
            int count = 1;
            int openEnds = 0;


            int ni = row + dx[d];
            int nj = col + dy[d];
            while (ni >= 0 && ni < size && nj >= 0 && nj < size && board[ni][nj] == symbol) {
                count++;
                ni += dx[d];
                nj += dy[d];
            }
            if (ni >= 0 && ni < size && nj >= 0 && nj < size && board[ni][nj] == '-') openEnds++;


            ni = row - dx[d];
            nj = col - dy[d];
            while (ni >= 0 && ni < size && nj >= 0 && nj < size && board[ni][nj] == symbol) {
                count++;
                ni -= dx[d];
                nj -= dy[d];
            }
            if (ni >= 0 && ni < size && nj >= 0 && nj < size && board[ni][nj] == '-') openEnds++;

            if (count >= goal) return 5000000;
            if (openEnds == 0) continue;

            int score = 0;
            if (count == goal - 1) {
                score = (openEnds >= 2) ? 200000 : 100000;
            } else if (count == goal - 2) {
                score = (openEnds >= 2) ? 20000 : 10000;
            } else if (count == goal - 3) {
                score = 1000;
            } else {
                score = count * 5;
            }

            if (score > maxScore) maxScore = score;
        }

        return maxScore;
    }

}


BotLevel2::BotLevel2(const BotLevel& _level, const char& _symbol)
    : BotLevel1(_level, _symbol) {
}


pII BotLevel2::getMove(char board[][BOARD_N_MAX], const int size, const int goal) {
    return simple_heuristic(board, size, goal, this->symbol, this->op_symbol);
}


pII BotLevel2::simple_heuristic(char board[][BOARD_N_MAX], const int size, const int goal, const char botSymbol, const char playerSymbol) {
    EndRule rule = Logic::endRuleForGoal(goal);

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (Logic::isValidMove(board, size, i, j)) {
                Logic::makeMove(board, i, j, botSymbol);

                if (Logic::checkWin(board, size, botSymbol, goal, rule)) {
                    board[i][j] = '-';
                    return {i, j};
                }

                board[i][j] = '-';
            }
        }
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (Logic::isValidMove(board, size, i, j)) {
                Logic::makeMove(board, i, j, playerSymbol);

                if (Logic::checkWin(board, size, playerSymbol, goal, rule)) {
                    board[i][j] = '-';
                    return {i, j};
                }

                board[i][j] = '-';
            }
        }
    }


    {
        int bestScore = -1;
        pII bestMove = {-1, -1};

        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                if (!Logic::isValidMove(board, size, i, j)) continue;

                board[i][j] = botSymbol;
                int attackScore = evaluateThreat(board, size, goal, i, j, botSymbol);
                board[i][j] = '-';

                board[i][j] = playerSymbol;
                int defenseScore = evaluateThreat(board, size, goal, i, j, playerSymbol);
                board[i][j] = '-';

                int total = attackScore * 3 + defenseScore * 2;
                if (total > bestScore) {
                    bestScore = total;
                    bestMove = {i, j};
                }
            }
        }

        if (bestScore > 0) return bestMove;
    }


    return random_pick(board, size);
}
