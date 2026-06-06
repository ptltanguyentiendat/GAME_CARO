#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>

#include "../game/interface/i_renderer.h"
#include "../game/logic.h"

class SDLRenderer : public I_Renderer {
   private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    SDL_Texture* texDragon = nullptr;
    SDL_Texture* texTiger = nullptr;

    TTF_Font* fontTitle = nullptr;
    TTF_Font* fontNormal = nullptr;
    TTF_Font* fontSmall = nullptr;

    Mix_Chunk* sfxMove = nullptr;

    int renderWidth_ = 1250;
    int renderHeight_ = 800;
    int currentBoardSize_ = 3;
    int currentPlayer_ = 0;
    uint32_t frameCount_ = 0;


    void renderPresent();


    void drawRect(int x, int y, int w, int h, SDL_Color color, bool filled);


    void drawRoundedRect(int x, int y, int w, int h, int r, SDL_Color color, bool filled);

   public:
    SDLRenderer();
    ~SDLRenderer() override = default;


    void init(const RunConfig& config) override;


    void clearScreen() override;


    void showSelectMenu(SelectType selectType, int context = NO_CONTEXT) override;


    void showInvalidSelect(SelectType selectType, int context = NO_CONTEXT) override;


    void showValidSelect(SelectType selectType, int context = NO_CONTEXT) override;


    void displayBoard(const char board[][BOARD_N_MAX], const int size) override;


    void showMove(const int row, const int col) override;

    void showInvalidMove() override;

    void showPlayer(const int player, const bool is_bot, const int size = 0) override;

    void showResult(const int winner, const bool is_bot, const WinLine* winLine = nullptr) override;

    void printResult(const GameResult& gameResult) override;

    void close() override;
};
