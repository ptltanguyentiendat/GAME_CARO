#pragma once

#include <SDL2/SDL.h>

#include "../game/interface/i_interaction.h"
#include "../game/setup.h"
#include "../utils/config.h"

class SDLInteraction : public I_Interaction {
   private:
    struct BoardLayout { int cellSize, offsetX, offsetY; };
    BoardLayout getBoardLayout() const;

    int screenWidth_ = 1250;
    int screenHeight_ = 800;
    int currentBoardSize_ = 3;


    bool waitForQuit(SDL_Event& e);

   public:
    SDLInteraction() = default;
    ~SDLInteraction() override;


    void init(const RunConfig& config) override;

    void pause(int timeout = 0) override;

    bool selectSize(int* size) override;

    bool selectGoal(int* goal, const int size) override;

    bool selectGameMode(GameMode* mode) override;

    bool selectBotLevel(BotLevel* levels, const int index) override;

    bool getPlayerMove(int* row, int* col) override;

    bool pollPlayerMove(int* row, int* col) override;

    void pollEvents() override;

    void close() override;
};
