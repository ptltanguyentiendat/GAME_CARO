#pragma once

#include "../../utils/config.h"
#include "../setup.h"


class IInteractionLifecycle {
public:
    virtual ~IInteractionLifecycle() = default;

    virtual void init(const RunConfig& config) = 0;

    virtual void close() = 0;
};


class IMenuInput {
public:
    virtual ~IMenuInput() = default;

    virtual bool selectSize(int* size) = 0;

    virtual bool selectGoal(int* goal, const int size) = 0;

    virtual bool selectGameMode(GameMode* mode) = 0;

    virtual bool selectBotLevel(BotLevel* levels, const int index) = 0;
};


class IGameInput {
public:
    virtual ~IGameInput() = default;

    virtual void pause(int timeout = 0) = 0;

    virtual bool getPlayerMove(int* row, int* col) = 0;

    virtual bool pollPlayerMove(int* row, int* col) { return getPlayerMove(row, col); }

    virtual void pollEvents() {}
};


class I_Interaction : public IInteractionLifecycle,
                      public IMenuInput,
                      public IGameInput {
public:
    I_Interaction() = default;
    ~I_Interaction() override = default;
};
