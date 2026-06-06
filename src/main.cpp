#include <iostream>
#include <memory>

#include "game/engine.h"
#include "game/interface/i_interaction.h"
#include "game/interface/i_renderer.h"
#include "game/logic.h"
#include "sdl/interaction.h"
#include "sdl/renderer.h"
#include "terminal/interaction.h"
#include "terminal/renderer.h"
#include "utils/config.h"
#include "utils/logger.h"

namespace {
    class LogicService : public IGameLogic {
    public:
        void initBoard(char board[][BOARD_N_MAX], const int size) override {
            Logic::initBoard(board, size);
        }
        bool isValidMove(const char board[][BOARD_N_MAX], const int size, const int row, const int col) override {
            return Logic::isValidMove(board, size, row, col);
        }
        void makeMove(char board[][BOARD_N_MAX], const int row, const int col, const char symbol) override {
            Logic::makeMove(board, row, col, symbol);
        }
        EndRule endRuleForGoal(const int goal) override {
            return Logic::endRuleForGoal(goal);
        }
        bool checkWin(const char board[][BOARD_N_MAX], const int size, const char symbol, const int goal, EndRule rule) override {
            return Logic::checkWin(const_cast<char(*)[BOARD_N_MAX]>(board), size, symbol, goal, rule);
        }
        bool checkDraw(const char board[][BOARD_N_MAX], const int size) override {
            return Logic::checkDraw(const_cast<char(*)[BOARD_N_MAX]>(board), size);
        }
        std::optional<WinLine> getWinLine(const char board[][BOARD_N_MAX], const int size, const char symbol, const int goal, EndRule rule) override {
            return Logic::getWinLine(const_cast<char(*)[BOARD_N_MAX]>(board), size, symbol, goal, rule);
        }
    };
}

int main(int argc, char* argv[]) {
    RunConfig config = parseArgs(argc, argv);

    if (config.is_help) {
        std::cout << configHelpStr();
        return 0;
    }

    Logger::init(config.judge_mode, config.to_file, config.log_file, config.verbose_flag);
    Logger::log("Logger initialized!");
    Logger::log(config.toString(), Logger::Level::DEBUG);

    std::unique_ptr<I_Renderer> iRenderer;
    std::unique_ptr<I_Interaction> iInteraction;
    LogicService gameLogic;

    if (!config.gui_flag || config.judge_mode) {
        iRenderer = std::make_unique<TerminalRenderer>();
        iInteraction = std::make_unique<TerminalInteraction>();
        Logger::log("Terminal mode initialized!");
    } else {
        iRenderer = std::make_unique<SDLRenderer>();
        iInteraction = std::make_unique<SDLInteraction>();
        Logger::log("SDL mode initialized!");
    }

    Engine engine(&config, iRenderer.get(), iInteraction.get(), &gameLogic);

    try {
        engine.init();
        engine.startGame();
        GameResult gameResult = engine.playGame();
        engine.endGame(gameResult);
    } catch (const QuitException& e) {
        Logger::log("Quit signal received. Cleaning up...", Logger::Level::WARNING);
    } catch (const NotImplementedException& e) {
        Logger::log("Some functions is not implemented. Cleaning up...", Logger::Level::WARNING);
    }

    engine.close();
    Logger::log("Logger closing . . .");
    Logger::close();

    return 0;
}
