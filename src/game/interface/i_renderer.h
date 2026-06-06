#pragma once

#include "../../utils/config.h"
#include "../logic.h"
#include "../setup.h"


class IRendererLifecycle {
public:
    virtual ~IRendererLifecycle() = default;

    virtual void init(const RunConfig& config) = 0;

    virtual void close() = 0;
};

class IMenuRenderer {
public:
    virtual ~IMenuRenderer() = default;
    virtual void showSelectMenu(SelectType selectType, int context = NO_CONTEXT) = 0;
    virtual void showInvalidSelect(SelectType selectType, int context = NO_CONTEXT) = 0;
    virtual void showValidSelect(SelectType selectType, int context = NO_CONTEXT) = 0;
};


class IBoardRenderer {
public:
    virtual ~IBoardRenderer() = default;

    virtual void clearScreen() = 0;

    virtual void displayBoard(const char board[][BOARD_N_MAX], const int size) = 0;

    virtual void showMove(const int row, const int col) = 0;

    virtual void showInvalidMove() = 0;

    virtual void showPlayer(const int player, const bool is_bot, const int size = 0) = 0;
};


class IGameResultRenderer {
public:
    virtual ~IGameResultRenderer() = default;

    virtual void showResult(const int winner, const bool is_bot, const WinLine* winLine = nullptr) = 0;

    virtual void printResult(const GameResult& gameResult) = 0;
};


class I_Renderer : public IRendererLifecycle,
                   public IMenuRenderer,
                   public IBoardRenderer,
                   public IGameResultRenderer {
public:
    I_Renderer() = default;
    ~I_Renderer() override = default;
};
