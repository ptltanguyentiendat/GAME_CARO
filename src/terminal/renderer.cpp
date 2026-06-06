#include "renderer.h"


#include <chrono>
#include <iostream>
#include <string>
#include <thread>

#include "../game/setup.h"
#include "../utils/config.h"


TerminalRenderer::TerminalRenderer() : I_Renderer() {
}


void TerminalRenderer::init(const RunConfig& config) {
    if (config.interactive) {
        std::cout << "Initializing Terminal Renderer...\n";
    }
}


void TerminalRenderer::clearScreen() {
    std::cout << "\033[2J\033[H";
}


void TerminalRenderer::showSelectMenu(SelectType selectType, int context) {
    switch (selectType) {
        case SelectType::TITLE_UI:
            std::cout << "=== TIC TAC TOE ===\n";
            break;
        case SelectType::SIZE_UI:
            std::cout << "Enter board size (" << BOARD_N_MIN << "-" << BOARD_N_MAX << "): ";
            break;
        case SelectType::GOAL_UI:
            std::cout << "Enter goal (3-" << context << "): ";
            break;
        case SelectType::GAME_MODE_UI:
            std::cout << "Select Game Mode:\n1. PVP\n2. PVE\n3. EVE\nSelect: ";
            break;
        case SelectType::BOT_LEVEL_UI:
        case SelectType::MUL_BOT_LEVEL_UI:
            std::cout << "Select Bot Level" << (context != NO_CONTEXT ? " for Bot " + std::to_string(context + 1) : "") << ":\n1. EASY\n2. MEDIUM\n3. HARD\nSelect: ";
            break;
        case SelectType::INVALID_UI:
        default:
            break;
    }
}


void TerminalRenderer::showInvalidSelect(SelectType selectType, int ) {
    switch (selectType) {
        case SelectType::SIZE_UI:
            std::cout << "Invalid input. Must be " << BOARD_N_MIN << "-" << BOARD_N_MAX << ".\n";
            break;
        case SelectType::GOAL_UI:
            std::cout << "Invalid input. Goal must be 3 or more and not exceed board size.\n";
            break;
        case SelectType::GAME_MODE_UI:
            std::cout << "Invalid input. Enter 1 (PVP), 2 (PVE), or 3 (EVE).\n";
            break;
        case SelectType::BOT_LEVEL_UI:
        case SelectType::MUL_BOT_LEVEL_UI:
            std::cout << "Invalid input. Enter 1 (EASY), 2 (MEDIUM), or 3 (HARD).\n";
            break;
        default:
            std::cout << "Invalid input. Please try again.\n";
            break;
    }
}


void TerminalRenderer::showValidSelect(SelectType selectType, int context) {
    switch (selectType) {
        case SelectType::SIZE_UI:
            std::cout << "Selected board size: " << context << "\n\n";
            break;
        case SelectType::GOAL_UI:
            std::cout << "Selected goal: " << context << "\n\n";
            break;
        case SelectType::GAME_MODE_UI: {
            const char* names[] = {"PVP", "PVE", "EVE"};
            int idx = context;
            if (idx >= 0 && idx <= 2)
                std::cout << "Selected mode: " << names[idx] << "\n\n";
            break;
        }
        case SelectType::BOT_LEVEL_UI:
        case SelectType::MUL_BOT_LEVEL_UI: {
            const char* names[] = {"EASY", "MEDIUM", "HARD"};
            int idx = context;
            if (idx >= 0 && idx <= 2)
                std::cout << "Selected bot level: " << names[idx] << "\n";
            break;
        }
        default:
            break;
    }
}


void TerminalRenderer::displayBoard(const char board[][BOARD_N_MAX], const int size) {
    std::cout << "   ";
    for (int j = 0; j < size; j++) {
        if (j < 10) std::cout << " " << j << " ";
        else std::cout << j << " ";
    }
    std::cout << "\n";
    for (int i = 0; i < size; i++) {
        if (i < 10) std::cout << " " << i << " ";
        else std::cout << i << " ";
        for (int j = 0; j < size; j++) {
            std::cout << "[" << board[i][j] << "]";
        }
        std::cout << "\n";
    }
}


void TerminalRenderer::showPlayer(int player, bool is_bot, const int size) {
    const char sym = (player == 0) ? 'X' : 'O';
    std::cout << "\n=== Player " << player + 1 << " (" << sym << ")" << (is_bot ? " - Bot" : "") << " ===\n";
    if (!is_bot) {
        if (size > 0) {
            std::cout << "Board: " << size << "x" << size << " | Enter row col: ";
        } else {
            std::cout << "Enter row col (space-separated): ";
        }
    }
}


void TerminalRenderer::showMove(const int row, const int col) {
    std::cout << "Placed at (" << row << ", " << col << ")\n";
}


void TerminalRenderer::showInvalidMove() {
    std::cout << "Invalid move! Cell occupied or out of range.\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));
}


void TerminalRenderer::showResult(const int winner, const bool is_bot, const WinLine* winLine) {
    std::cout << "\n=== GAME OVER ===\n";
    if (winner == DRAW_RESULT) {
        std::cout << "Result: DRAW!\n";
    } else {
        std::cout << "Result: Player " << winner + 1 << (is_bot ? " (Bot)" : "") << " wins!\n";
        if (winLine) {
            std::cout << "Winning line: ";
            for (auto p : winLine->cells) {
                std::cout << "(" << p.first << "," << p.second << ") ";
            }
            std::cout << "\n";
        }
    }
}


void TerminalRenderer::printResult(const GameResult& gameResult) {
    if (gameResult.winner == DRAW_RESULT) {
        std::cout << "Winner: -1, isBot: " << gameResult.isBot << ", turns: " << gameResult.turns << "\n";
    } else {
        std::cout << "Winner: " << gameResult.winner << ", isBot: " << gameResult.isBot << ", turns: " << gameResult.turns << "\n";
    }
}


void TerminalRenderer::close() {

    std::cout.flush();
}
