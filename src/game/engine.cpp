#include "engine.h"

#include <chrono>
#include <format>
#include <sstream>
#include <thread>

#include "../utils/helper.h"
#include "../utils/logger.h"
#include "bot/bot_factory.h"
#include "logic.h"


void BotManager::createBots(GameMode mode, BotLevel levels[2], const char symbols[2]) {
    bots.clear();
    if (mode == GameMode::PVE) {
        bots.emplace_back(nullptr);
        bots.emplace_back(BotFactory::createBot(levels[1], symbols[1]));
    } else if (mode == GameMode::EVE) {
        bots.emplace_back(BotFactory::createBot(levels[0], symbols[0]));
        bots.emplace_back(BotFactory::createBot(levels[1], symbols[1]));
    }
}


bool BotManager::isBot(int player, GameMode mode) const {
    return mode == GameMode::EVE || (mode == GameMode::PVE && player == 1);
}


pII BotManager::getBotMove(int player, char board[][BOARD_N_MAX], int size, int goal) {
    if (static_cast<size_t>(player) >= bots.size() || !bots[player]) return {-1, -1};

    return measureExecutionTime(
        std::format("bot#{}->getMove()", player),
        [&]() { return bots[player]->getMove(board, size, goal); },
        TIME_ENABLED);
}


Engine::Engine(const RunConfig* _config,
               I_Renderer* _iRenderer,
               I_Interaction* _iInteraction,
               IGameLogic* _gameLogic) {
    config = _config;
    iRenderer = _iRenderer;
    iInteraction = _iInteraction;
    gameLogic = _gameLogic;
}


void Engine::init() {
    Logger::log("Engine initializing . . .");
    iRenderer->init(*config);
    iInteraction->init(*config);
    Logger::log("Engine initialized!");
}


bool Engine::sanity_check() {
    bool ok = true;
    if (!iRenderer) { Logger::log("Interface Renderer is not implemented!", Logger::Level::WARNING); ok = false; }
    if (!iInteraction) { Logger::log("Interface Interaction is not implemented!", Logger::Level::WARNING); ok = false; }
    if (!gameLogic) { Logger::log("Interface IGameLogic is not implemented!", Logger::Level::WARNING); ok = false; }
    return ok;
}


void Engine::startGame() {
    Logger::log("[Engine] Starting game . . .");
    if (!sanity_check()) { Logger::log("[Engine] Game stopped!", Logger::Level::ERROR); return; }

    if (config->interactive) {
        iRenderer->clearScreen();
        iRenderer->showSelectMenu(SelectType::TITLE_UI);
        iInteraction->pause();
    }

    bool isSlected;

    do {
        if (config->interactive) iRenderer->showSelectMenu(SelectType::SIZE_UI);
        isSlected = iInteraction->selectSize(&gameSetup.size);
        if (config->interactive && !isSlected) iRenderer->showInvalidSelect(SelectType::SIZE_UI, gameSetup.size);
    } while (!isSlected);
    if (config->interactive) iRenderer->showValidSelect(SelectType::SIZE_UI, gameSetup.size);
    Logger::log(std::format("user input 'size' = {}", gameSetup.size), Logger::Level::DEBUG);

    do {
        if (config->interactive) iRenderer->showSelectMenu(SelectType::GOAL_UI, gameSetup.size);
        isSlected = iInteraction->selectGoal(&gameSetup.goal, gameSetup.size);
        if (config->interactive && !isSlected) iRenderer->showInvalidSelect(SelectType::GOAL_UI, gameSetup.goal);
    } while (!isSlected);
    if (config->interactive) iRenderer->showValidSelect(SelectType::GOAL_UI, gameSetup.goal);
    Logger::log(std::format("user input 'goal' = {}", gameSetup.goal), Logger::Level::DEBUG);

    do {
        if (config->interactive) iRenderer->showSelectMenu(SelectType::GAME_MODE_UI);
        isSlected = iInteraction->selectGameMode(&gameSetup.mode);
        if (config->interactive && !isSlected) iRenderer->showInvalidSelect(SelectType::GAME_MODE_UI, (int)gameSetup.mode);
    } while (!isSlected);
    if (config->interactive) iRenderer->showValidSelect(SelectType::GAME_MODE_UI, (int)gameSetup.mode);
    Logger::log(std::format("user input 'game mode' = {}", modeToString((int)gameSetup.mode)), Logger::Level::DEBUG);

    if (gameSetup.mode == GameMode::PVE) {
        do {
            if (config->interactive) iRenderer->showSelectMenu(SelectType::BOT_LEVEL_UI);
            isSlected = iInteraction->selectBotLevel(gameSetup.levels, 1);
            if (config->interactive && !isSlected) iRenderer->showInvalidSelect(SelectType::BOT_LEVEL_UI, (int)gameSetup.levels[1]);
        } while (!isSlected);
        if (config->interactive) iRenderer->showValidSelect(SelectType::BOT_LEVEL_UI, (int)gameSetup.levels[1]);
        Logger::log(std::format("user input 'bot level' = {}", botToString((int)gameSetup.levels[1])), Logger::Level::DEBUG);
    }

    if (gameSetup.mode == GameMode::EVE) {
        do {
            if (config->interactive) iRenderer->showSelectMenu(SelectType::MUL_BOT_LEVEL_UI, 0);
            isSlected = iInteraction->selectBotLevel(gameSetup.levels, 0);
            if (config->interactive && !isSlected) iRenderer->showInvalidSelect(SelectType::MUL_BOT_LEVEL_UI, (int)gameSetup.levels[0]);
        } while (!isSlected);
        if (config->interactive) iRenderer->showValidSelect(SelectType::MUL_BOT_LEVEL_UI, (int)gameSetup.levels[0]);
        Logger::log(std::format("user input 'bot level[0]' = {}", botToString((int)gameSetup.levels[0])), Logger::Level::DEBUG);

        do {
            if (config->interactive) iRenderer->showSelectMenu(SelectType::MUL_BOT_LEVEL_UI, 1);
            isSlected = iInteraction->selectBotLevel(gameSetup.levels, 1);
            if (config->interactive && !isSlected) iRenderer->showInvalidSelect(SelectType::MUL_BOT_LEVEL_UI, (int)gameSetup.levels[1]);
        } while (!isSlected);
        if (config->interactive) iRenderer->showValidSelect(SelectType::MUL_BOT_LEVEL_UI, (int)gameSetup.levels[1]);
        Logger::log(std::format("user input 'bot level[1]' = {}", botToString((int)gameSetup.levels[1])), Logger::Level::DEBUG);
    }

    gameLogic->initBoard(gameSetup.board, gameSetup.size);
    Logger::log("Board initialized!");
    Logger::log("[Engine] Game started!");
}


GameResult Engine::playGame() {
    Logger::log("[Engine] Playing game . . .");
    GameResult gameResult = GameResult(-1, false, 0);
    if (!sanity_check()) { Logger::log("[Engine] Game stopped!", Logger::Level::ERROR); return gameResult; }

    int row, col;
    bool is_running = true;
    const char symbols[2] = {'X', 'O'};

    botManager.createBots(gameSetup.mode, gameSetup.levels, symbols);

    int player = 0;
    while (is_running) {
        if (config->interactive) iRenderer->clearScreen();
        if (config->interactive) iRenderer->displayBoard(gameSetup.board, gameSetup.size);
        if (config->interactive) iRenderer->showPlayer(player, botManager.isBot(player, gameSetup.mode), gameSetup.size);

        if (botManager.isBot(player, gameSetup.mode)) {
            if (config->interactive) {
                iInteraction->pollEvents();
                std::uniform_int_distribution<int> dist(1000, 2000);
                std::this_thread::sleep_for(std::chrono::milliseconds(dist(generator)));
            }

            pII point = botManager.getBotMove(player, gameSetup.board, gameSetup.size, gameSetup.goal);
            row = point.first;
            col = point.second;
        } else {
            if (config->interactive) {
                bool has_move = iInteraction->pollPlayerMove(&row, &col);
                if (!has_move) { continue; }
            } else {
                try {
                    bool ok = iInteraction->getPlayerMove(&row, &col);
                    if (!ok) continue;
                } catch (const QuitException&) {
                    break;
                }
            }

            if (!gameLogic->isValidMove(gameSetup.board, gameSetup.size, row, col)) {
                if (config->interactive) iRenderer->showInvalidMove();
                continue;
            }
        }

        gameLogic->makeMove(gameSetup.board, row, col, symbols[player]);
        if (config->interactive) { iRenderer->displayBoard(gameSetup.board, gameSetup.size); iRenderer->showMove(row, col); }

        gameResult.turns += 1;

        std::stringstream ss;
        ss << "player " << player + 1 << " make move to (" << row << ", " << col << ")";
        Logger::log(ss.str(), Logger::Level::DEBUG);

        EndRule endRule = gameLogic->endRuleForGoal(gameSetup.goal);
        if (gameLogic->checkWin(gameSetup.board, gameSetup.size, symbols[player], gameSetup.goal, endRule)) {
            gameResult.winner = player;
            gameResult.isBot = botManager.isBot(player, gameSetup.mode);
            is_running = false;
        } else if (gameLogic->checkDraw(gameSetup.board, gameSetup.size)) {
            gameResult.winner = -1;
            gameResult.isBot = false;
            is_running = false;
        }

        player = (player + 1) % 2;
    }

    Logger::log("[Engine] Game done!");
    return gameResult;
}


void Engine::endGame(const GameResult& gameResult) {
    Logger::log("[Engine] Ending game . . .");
    if (!sanity_check()) return;

    if (config->interactive) {
        iRenderer->clearScreen();
        iRenderer->displayBoard(gameSetup.board, gameSetup.size);

        char symbol = (gameResult.winner == 0) ? 'X' : 'O';
        EndRule endRule2 = gameLogic->endRuleForGoal(gameSetup.goal);
        auto winLine = gameLogic->getWinLine(gameSetup.board, gameSetup.size, symbol, gameSetup.goal, endRule2);

        if (winLine) {
            std::string s = "[WinLine] cells: ";
            for (auto [r, c] : winLine->cells) s += std::format("({}, {}) ", r, c);
            Logger::log(s, Logger::Level::DEBUG);
        } else {
            Logger::log("[WinLine] none", Logger::Level::DEBUG);
        }

        iRenderer->showResult(gameResult.winner, gameResult.isBot, winLine ? &(*winLine) : nullptr);
        iInteraction->pause();
    } else if (config->judge_mode) {
        iRenderer->printResult(gameResult);
    }

    std::stringstream ss;
    ss << "after " << gameResult.turns << " turns";
    Logger::log(ss.str(), Logger::Level::DEBUG);
    ss.str(std::string()); ss.clear();
    ss << "game end with result: ";
    if (gameResult.winner == -1) ss << "draw";
    else ss << "player " << gameResult.winner + 1 << " (" << (gameResult.isBot ? "bot" : "human") << ") win!";
    Logger::log(ss.str(), Logger::Level::DEBUG);
    Logger::log("[Engine] Game ended!");
}


void Engine::close() {
    Logger::log("Engine closing . . .");
    iRenderer->close();
    iInteraction->close();
    Logger::log("Engine closed!");
}
