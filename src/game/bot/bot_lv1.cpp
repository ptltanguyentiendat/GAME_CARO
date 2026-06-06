#include "bot_lv1.h"

#include <cmath>
#include <vector>

#include "../../utils/logger.h"

BotLevel1::BotLevel1(const BotLevel& _level, const char& _symbol)
    : Bot(_level, _symbol) {
}

pII BotLevel1::getMove(char board[][BOARD_N_MAX], const int size, const int ) {
    return random_pick(board, size);
}

pII BotLevel1::random_pick(char board[][BOARD_N_MAX], const int size) {
    std::vector<std::pair<int, int>> cells;
    std::vector<float> weights;
    float cx = (size - 1) / 2.0f;
    float cy = (size - 1) / 2.0f;
    float totalWeight = 0;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (board[i][j] == '-') {
                cells.push_back({i, j});
                float d = sqrtf((i - cx)*(i - cx) + (j - cy)*(j - cy));
                float w = 1.0f / (d * d + 0.5f);
                weights.push_back(w);
                totalWeight += w;
            }
        }
    }

    if (cells.empty()) return {-1, -1};

    std::uniform_real_distribution<float> dist(0.0f, totalWeight);
    float r = dist(generator);
    float cum = 0;
    for (size_t k = 0; k < cells.size(); k++) {
        cum += weights[k];
        if (r <= cum) return cells[k];
    }
    return cells.back();
}
