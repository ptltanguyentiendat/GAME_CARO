#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "../utils/config.h"
#include "bot/bot.h"
#include "interface/i_interaction.h"
#include "interface/i_renderer.h"
#include "setup.h"


class IGameLogic {
public:
    virtual ~IGameLogic() = default;

    virtual void initBoard(char board[][BOARD_N_MAX], const int size) = 0;

    virtual bool isValidMove(const char board[][BOARD_N_MAX], const int size, const int row, const int col) = 0;

    virtual void makeMove(char board[][BOARD_N_MAX], const int row, const int col, const char symbol) = 0;

    virtual EndRule endRuleForGoal(const int goal) = 0;

    virtual bool checkWin(const char board[][BOARD_N_MAX], const int size, const char symbol, const int goal, EndRule rule) = 0;

    virtual bool checkDraw(const char board[][BOARD_N_MAX], const int size) = 0;

    virtual std::optional<WinLine> getWinLine(const char board[][BOARD_N_MAX], const int size, const char symbol, const int goal, EndRule rule) = 0;
};


class BotManager {
public:

    void createBots(GameMode mode, BotLevel levels[2], const char symbols[2]);

    bool isBot(int player, GameMode mode) const;

    pII getBotMove(int player, char board[][BOARD_N_MAX], int size, int goal);

private:
    std::vector<std::unique_ptr<Bot>> bots;
};


class Engine {
public:

    Engine(const RunConfig* _config,
           I_Renderer* _iRenderer,
           I_Interaction* _iInteraction,
           IGameLogic* _gameLogic);
    ~Engine() = default;

    void init();

    void startGame();

    GameResult playGame();

    void endGame(const GameResult& gameResult);

    void close();

private:
    const RunConfig* config;
    I_Renderer* iRenderer;
    I_Interaction* iInteraction;
    IGameLogic* gameLogic;
    BotManager botManager;
    GameSetup gameSetup;


    bool sanity_check();
};
