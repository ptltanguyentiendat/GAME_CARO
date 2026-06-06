#include "bot_lv3.h"


#include <algorithm>
#include "../../utils/logger.h"
#include "../logic.h"


BotLevel3::BotLevel3(const BotLevel& _level, const char& _symbol)
    : BotLevel2(_level, _symbol) {
}


namespace {


    const int MAX_DEPTH = 4;
    const int SCORE_WIN = 10000000;


    EndRule getRule(int goal) {
        return Logic::endRuleForGoal(goal);
    }


    int getScore(int count, int blocks, int goal) {
        if (blocks >= 2) return 0;

        if (count >= goal) return SCORE_WIN;
        if (count == goal - 1) return 100000;
        if (count == goal - 2) return 5000;
        if (count == goal - 3) return 500;
        if (count == 1) return 10;

        return 0;
    }


    std::vector<std::pair<int, int>> getCandidateMoves(const char board[][BOARD_N_MAX], int size) {
        std::vector<std::pair<int, int>> candidates;
        float cx = (size - 1) / 2.0f;
        float cy = (size - 1) / 2.0f;
        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                if (board[i][j] != '-') continue;

                bool has_neighbor = false;
                for (int dx = -2; dx <= 2 && !has_neighbor; ++dx) {
                    for (int dy = -2; dy <= 2; ++dy) {
                        if (dx == 0 && dy == 0) continue;
                        int ni = i + dx;
                        int nj = j + dy;
                        if (ni >= 0 && ni < size && nj >= 0 && nj < size && board[ni][nj] != '-') {
                            candidates.push_back({i, j});
                            has_neighbor = true;
                            break;
                        }
                    }
                }
            }
        }


        std::sort(candidates.begin(), candidates.end(),
            [cx, cy](const std::pair<int,int>& a, const std::pair<int,int>& b) {
                float da = (a.first - cx)*(a.first - cx) + (a.second - cy)*(a.second - cy);
                float db = (b.first - cx)*(b.first - cx) + (b.second - cy)*(b.second - cy);
                return da < db;
            });
        return candidates;
    }


    int evaluateBoard(const char board[][BOARD_N_MAX], int size, int goal, char botSymbol, char ) {
        int botScore = 0;
        int playerScore = 0;

        int dx[4] = {0, 1, 1, 1};
        int dy[4] = {1, 0, 1, -1};

        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                if (board[i][j] == '-') continue;

                char symbol = board[i][j];

                for (int d = 0; d < 4; ++d) {
                    int prev_i = i - dx[d];
                    int prev_j = j - dy[d];


                    if (prev_i >= 0 && prev_i < size && prev_j >= 0 && prev_j < size && board[prev_i][prev_j] == symbol) {
                        continue;
                    }

                    int count = 1;
                    int blocks = 0;


                    if (prev_i >= 0 && prev_i < size && prev_j >= 0 && prev_j < size) {
                        if (board[prev_i][prev_j] != '-') blocks++;
                    }


                    int next_i = i + dx[d];
                    int next_j = j + dy[d];
                    while (next_i >= 0 && next_i < size && next_j >= 0 && next_j < size && board[next_i][next_j] == symbol) {
                        count++;
                        next_i += dx[d];
                        next_j += dy[d];
                    }

                    if (next_i >= 0 && next_i < size && next_j >= 0 && next_j < size) {
                        if (board[next_i][next_j] != '-') blocks++;
                    }

                    int score = getScore(count, blocks, goal);
                    if (symbol == botSymbol) {
                        botScore += score;
                    } else {
                        playerScore += score;
                    }
                }
            }
        }


        int centerBonus = 0;
        float cx = (size - 1) / 2.0f;
        float cy = (size - 1) / 2.0f;
        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                if (board[i][j] == botSymbol) {
                    float d = sqrtf((i - cx)*(i - cx) + (j - cy)*(j - cy));
                    centerBonus += (int)(10.0f / (d + 1.0f));
                }
            }
        }
        return (botScore * 2) - (playerScore * 2) + centerBonus;
    }


    int minimax(char board[][BOARD_N_MAX], int size, int goal, char botSymbol, char playerSymbol, int depth, bool isMaximizing, int alpha, int beta) {
        EndRule rule = getRule(goal);
        if (Logic::checkWin(board, size, botSymbol, goal, rule)) return SCORE_WIN - depth;
        if (Logic::checkWin(board, size, playerSymbol, goal, rule)) return depth - SCORE_WIN;
        if (Logic::checkDraw(board, size)) return 0;

        if (depth >= MAX_DEPTH) {
            return evaluateBoard(board, size, goal, botSymbol, playerSymbol);
        }

        std::vector<std::pair<int, int>> candidates = getCandidateMoves(board, size);

        if (isMaximizing) {
            int best_score = -SCORE_WIN * 2;
            for (auto move : candidates) {
                board[move.first][move.second] = botSymbol;
                int score = minimax(board, size, goal, botSymbol, playerSymbol, depth + 1, false, alpha, beta);
                board[move.first][move.second] = '-';

                best_score = std::max(best_score, score);
                alpha = std::max(alpha, best_score);
                if (beta <= alpha) break;
            }
            return best_score;
        }
        else {
            int best_score = SCORE_WIN * 2;
            for (auto move : candidates) {
                board[move.first][move.second] = playerSymbol;
                int score = minimax(board, size, goal, botSymbol, playerSymbol, depth + 1, true, alpha, beta);
                board[move.first][move.second] = '-';

                best_score = std::min(best_score, score);
                beta = std::min(beta, best_score);
                if (beta <= alpha) break;
            }
            return best_score;
        }
    }
}


pII BotLevel3::getMove(char board[][BOARD_N_MAX], const int size, const int goal) {
    char botSymbol = this->symbol;
    char playerSymbol = this->op_symbol;
    EndRule rule = Logic::endRuleForGoal(goal);

    auto tryMove = [&](char symbol) -> pII {
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                if (Logic::isValidMove(board, size, i, j)) {
                    Logic::makeMove(board, i, j, symbol);
                    if (Logic::checkWin(board, size, symbol, goal, rule)) {
                        board[i][j] = '-';
                        return {i, j};
                    }
                    board[i][j] = '-';
                }
            }
        }
        return {-1, -1};
    };

    pII winMove = tryMove(botSymbol);
    if (winMove.first != -1) return winMove;

    pII blockMove = tryMove(playerSymbol);
    if (blockMove.first != -1) return blockMove;

    pII bestMove = hard_level(board, size, goal);

    if (bestMove.first == -1 && bestMove.second == -1) {
        return BotLevel2::simple_heuristic(board, size, goal, botSymbol, playerSymbol);
    }

    return bestMove;
}


pII BotLevel3::hard_level(char board[][BOARD_N_MAX], const int size, const int goal) {
    char botSymbol = this->symbol;
    char playerSymbol = (botSymbol == 'X') ? 'O' : 'X';


    std::vector<pII> candidates = getCandidateMoves(board, size);

    if (candidates.empty()) {
        return {-1, -1};
    }

    int best_score = -SCORE_WIN * 2;
    pII best_move = {-1, -1};
    int alpha = -SCORE_WIN * 2;
    int beta = SCORE_WIN * 2;

    for (pII move : candidates) {
        board[move.first][move.second] = botSymbol;
        int score = minimax(board, size, goal, botSymbol, playerSymbol, 1, false, alpha, beta);
        board[move.first][move.second] = '-';

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = std::max(alpha, best_score);
    }

    return best_move;
}
