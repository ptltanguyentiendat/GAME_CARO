#include "interaction.h"

#include <iostream>
#include <algorithm>


SDLInteraction::~SDLInteraction() {
}


void SDLInteraction::init(const RunConfig& ) {
}


bool SDLInteraction::waitForQuit(SDL_Event& e) {
    if (e.type == SDL_QUIT) {
        throw QuitException();
    }
    if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) {
        throw QuitException();
    }
    return false;
}


void SDLInteraction::close() {
}


void SDLInteraction::pause(int timeout) {
    if (timeout > 0) {
        SDL_Delay(timeout);
        return;
    }

    bool waiting = true;
    SDL_Event event;
    while (waiting) {
        if (SDL_WaitEvent(&event)) {
            waitForQuit(event);
            if (event.type == SDL_KEYDOWN || event.type == SDL_MOUSEBUTTONDOWN) {
                waiting = false;
            }
        }
    }
}


void SDLInteraction::pollEvents() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        waitForQuit(e);
    }
}


bool SDLInteraction::selectSize(int* size) {
    int rw = std::max(1250, screenWidth_);
    int bw = 80, bh = 50, gapX = 20, gapY = 20;
    int cols = 5;
    int totalW = cols * bw + (cols-1) * gapX;
    int startX = (rw - totalW) / 2;
    int startY = 300;

    SDL_Event e;
    while (SDL_WaitEvent(&e)) {
        waitForQuit(e);
        if (e.type == SDL_KEYDOWN) {
            SDL_Keycode key = e.key.keysym.sym;
            if (key >= SDLK_1 && key <= SDLK_9) {
                int val = key - SDLK_1 + 1;
                if (val >= 3 && val <= 12) {
                    *size = val;
                    currentBoardSize_ = *size;
                    return true;
                }
            } else if (key >= SDLK_KP_1 && key <= SDLK_KP_9) {
                int val = key - SDLK_KP_1 + 1;
                if (val >= 3 && val <= 12) {
                    *size = val;
                    currentBoardSize_ = *size;
                    return true;
                }
            } else if (key == SDLK_0 || key == SDLK_KP_0) {
                *size = 10;
                currentBoardSize_ = *size;
                return true;
            }
        }
        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
            int mx = e.button.x, my = e.button.y;
            for (int i = 0; i < 10; i++) {
                int bx = startX + (i % cols) * (bw + gapX);
                int by = startY + (i / cols) * (bh + gapY);
                if (mx >= bx && mx <= bx + bw && my >= by && my <= by + bh) {
                    *size = i + 3;
                    currentBoardSize_ = *size;
                    return true;
                }
            }
        }
    }
    return false;
}


bool SDLInteraction::selectGoal(int* goal, const int size) {
    int rw = std::max(1250, screenWidth_);
    int bw = 80, bh = 50, gapX = 20, gapY = 20;
    int cols = 5;
    int totalW = cols * bw + (cols-1) * gapX;
    int startX = (rw - totalW) / 2;
    int startY = 300;

    SDL_Event e;
    while (SDL_WaitEvent(&e)) {
        waitForQuit(e);
        if (e.type == SDL_KEYDOWN) {
            SDL_Keycode key = e.key.keysym.sym;
            if (key >= SDLK_1 && key <= SDLK_9) {
                int val = key - SDLK_1 + 1;
                if (val >= 3 && val <= size) {
                    *goal = val;
                    return true;
                }
            } else if (key >= SDLK_KP_1 && key <= SDLK_KP_9) {
                int val = key - SDLK_KP_1 + 1;
                if (val >= 3 && val <= size) {
                    *goal = val;
                    return true;
                }
            } else if (key == SDLK_0 || key == SDLK_KP_0) {
                if (10 <= size) {
                    *goal = 10;
                    return true;
                }
            }
        }
        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
            int mx = e.button.x, my = e.button.y;
            for (int i = 0; i < 10; i++) {
                int bx = startX + (i % cols) * (bw + gapX);
                int by = startY + (i / cols) * (bh + gapY);
                if (mx >= bx && mx <= bx + bw && my >= by && my <= by + bh) {
                    int val = i + 3;
                    if (val <= size) {
                        *goal = val;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}


bool SDLInteraction::selectGameMode(GameMode* mode) {
    int rw = std::max(1250, screenWidth_);
    int bw = 160, bh = 60, gapX = 40;
    int totalW = 3 * bw + 2 * gapX;
    int startX = (rw - totalW) / 2;
    int startY = 350;

    SDL_Event e;
    while (SDL_WaitEvent(&e)) {
        waitForQuit(e);
        if (e.type == SDL_KEYDOWN) {
            SDL_Keycode key = e.key.keysym.sym;
            if (key == SDLK_1 || key == SDLK_KP_1) {
                *mode = GameMode::PVP;
                return true;
            } else if (key == SDLK_2 || key == SDLK_KP_2) {
                *mode = GameMode::PVE;
                return true;
            } else if (key == SDLK_3 || key == SDLK_KP_3) {
                *mode = GameMode::EVE;
                return true;
            }
        }
        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
            int mx = e.button.x, my = e.button.y;
            for (int i = 0; i < 3; i++) {
                int bx = startX + i * (bw + gapX);
                if (mx >= bx && mx <= bx + bw && my >= startY && my <= startY + bh) {
                    if (i == 0) *mode = GameMode::PVP;
                    else if (i == 1) *mode = GameMode::PVE;
                    else *mode = GameMode::EVE;
                    return true;
                }
            }
        }
    }
    return false;
}


bool SDLInteraction::selectBotLevel(BotLevel* levels, const int index) {
    int rw = std::max(1250, screenWidth_);
    int bw = 160, bh = 60, gapX = 40;
    int totalW = 3 * bw + 2 * gapX;
    int startX = (rw - totalW) / 2;
    int startY = 350;

    SDL_Event e;
    while (SDL_WaitEvent(&e)) {
        waitForQuit(e);
        if (e.type == SDL_KEYDOWN) {
            SDL_Keycode key = e.key.keysym.sym;
            if (key == SDLK_1 || key == SDLK_KP_1) {
                levels[index] = BotLevel::EASY;
                return true;
            } else if (key == SDLK_2 || key == SDLK_KP_2) {
                levels[index] = BotLevel::MEDIUM;
                return true;
            } else if (key == SDLK_3 || key == SDLK_KP_3) {
                levels[index] = BotLevel::HARD;
                return true;
            }
        }
        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
            int mx = e.button.x, my = e.button.y;
            for (int i = 0; i < 3; i++) {
                int bx = startX + i * (bw + gapX);
                if (mx >= bx && mx <= bx + bw && my >= startY && my <= startY + bh) {
                    if (i == 0) levels[index] = BotLevel::EASY;
                    else if (i == 1) levels[index] = BotLevel::MEDIUM;
                    else levels[index] = BotLevel::HARD;
                    return true;
                }
            }
        }
    }
    return false;
}


SDLInteraction::BoardLayout SDLInteraction::getBoardLayout() const {
    int rw = std::max(1250, screenWidth_);
    int rh = std::max(800, screenHeight_);
    int areaW = rw - 300, areaH = rh - 80;
    int cellSize = std::min(areaW, areaH) * 0.85 / currentBoardSize_;
    int boardWidth = cellSize * currentBoardSize_;
    int offsetX = (rw - boardWidth) / 2;
    int offsetY = (rh - boardWidth) / 2;
    return {cellSize, offsetX, offsetY};
}


bool SDLInteraction::getPlayerMove(int* row, int* col) {
    SDL_Event e;
    while (SDL_WaitEvent(&e)) {
        waitForQuit(e);
        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
            auto [cellSize, offsetX, offsetY] = getBoardLayout();

            *col = (e.button.x - offsetX) / cellSize;
            *row = (e.button.y - offsetY) / cellSize;

            if (*row >= 0 && *row < currentBoardSize_ && *col >= 0 && *col < currentBoardSize_) {
                return true;
            }
            return false;
        }
    }
    return false;
}


bool SDLInteraction::pollPlayerMove(int* row, int* col) {
    SDL_Event e;
    while (SDL_WaitEvent(&e)) {
        waitForQuit(e);
        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
            auto [cellSize, offsetX, offsetY] = getBoardLayout();

            *col = (e.button.x - offsetX) / cellSize;
            *row = (e.button.y - offsetY) / cellSize;

            if (*row >= 0 && *row < currentBoardSize_ && *col >= 0 && *col < currentBoardSize_) {
                return true;
            }
            return false;
        }
    }
    return false;
}
