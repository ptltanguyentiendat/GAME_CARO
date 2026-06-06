#pragma once


#include <optional>

#include "setup.h"


struct WinLine {
    std::vector<std::pair<int, int>> cells;
};

namespace Logic {

void initBoard(char board[][BOARD_N_MAX], const int size);

bool isValidMove(const char board[][BOARD_N_MAX], const int size, const int row, const int col);

void makeMove(char board[][BOARD_N_MAX], const int row, const int col, const char symbol);


EndRule endRuleForGoal(const int goal);

bool isEmptyHead(const char board[][BOARD_N_MAX], const int size, int x, int y, const char symbol);


bool checkWin(char board[][BOARD_N_MAX], const int size, const char symbol, const int goal, EndRule rule = EndRule::OPEN_TWO);


bool checkDraw(char board[][BOARD_N_MAX], const int size);


std::optional<WinLine> getWinLine(
    const char board[][BOARD_N_MAX],
    const int size,
    const char symbol,
    const int goal,
    EndRule rule = EndRule::OPEN_TWO);

}
