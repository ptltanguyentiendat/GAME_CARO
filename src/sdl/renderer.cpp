#include "renderer.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "../game/setup.h"
#include "../utils/config.h"


struct Particle {
    float x, y, vx, vy;
    int life, maxLife;
    SDL_Color color;
};
static std::vector<Particle> g_particles;


static void spawnSparks(int cx, int cy, SDL_Color color, int count = 20) {
    for (int i = 0; i < count; i++) {
        float angle = (rand() % 360) * 3.14159f / 180.0f;
        float speed = 1.0f + (rand() % 300) / 100.0f;
        g_particles.push_back({
            (float)cx, (float)cy,
            cosf(angle) * speed, sinf(angle) * speed,
            30 + rand() % 30, 30 + rand() % 30,
            color
        });
    }
}


static void updateParticles() {
    for (auto& p : g_particles) {
        p.x += p.vx; p.y += p.vy;
        p.vy += 0.05f;
        p.life--;
    }
    g_particles.erase(std::remove_if(g_particles.begin(), g_particles.end(),
        [](const Particle& p) { return p.life <= 0; }), g_particles.end());
}


static TTF_Font* loadFont(const char* path, int size) {
    TTF_Font* f = TTF_OpenFont(path, size);
    if (!f) {
        f = TTF_OpenFont("assets/arial.ttf", size);
    }
    return f;
}


static void renderTextWithFont(SDL_Renderer* ren, TTF_Font* font, const std::string& text, int x, int y, SDL_Color color) {
    if (!font) return;
    SDL_Surface* surf = TTF_RenderText_Blended(font, text.c_str(), color);
    if (surf) {
        SDL_Texture* tex = SDL_CreateTextureFromSurface(ren, surf);
        SDL_Rect rect = {x, y, surf->w, surf->h};
        SDL_RenderCopy(ren, tex, nullptr, &rect);
        SDL_DestroyTexture(tex);
        SDL_FreeSurface(surf);
    }
}


static void renderTextCenterFont(SDL_Renderer* ren, TTF_Font* font, const std::string& text, int y, int screenWidth, SDL_Color color) {
    if (!font) return;
    SDL_Surface* surf = TTF_RenderText_Blended(font, text.c_str(), color);
    if (surf) {
        SDL_Texture* tex = SDL_CreateTextureFromSurface(ren, surf);
        SDL_Rect rect;
        rect.x = (screenWidth - surf->w) / 2;
        rect.y = y;
        rect.w = surf->w;
        rect.h = surf->h;
        SDL_RenderCopy(ren, tex, nullptr, &rect);
        SDL_DestroyTexture(tex);
        SDL_FreeSurface(surf);
    }
}


SDLRenderer::SDLRenderer() : I_Renderer() {
}


void SDLRenderer::init(const RunConfig& config) {
    renderWidth_ = std::max(1250, config.screenWidth);
    renderHeight_ = std::max(800, config.screenHeight);
    frameCount_ = 0;

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    TTF_Init();
    IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);

    window = SDL_CreateWindow(
        "Tic-tac-toe - Dragon vs Tiger",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        renderWidth_,
        renderHeight_,
        SDL_WINDOW_SHOWN);

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    fontTitle = loadFont("assets/arial.ttf", 36);
    fontNormal = loadFont("assets/arial.ttf", 24);
    fontSmall = loadFont("assets/arial.ttf", 18);

    texDragon = IMG_LoadTexture(renderer, "assets/dragon.png");
    texTiger = IMG_LoadTexture(renderer, "assets/tiger.png");

    sfxMove = Mix_LoadWAV("assets/move.wav");
}


void SDLRenderer::clearScreen() {

    SDL_SetRenderDrawColor(renderer, 25, 17, 32, 255);
    SDL_RenderClear(renderer);


    SDL_SetRenderDrawColor(renderer, 120, 90, 40, 40);
    SDL_Rect border = {20, 20, renderWidth_ - 40, renderHeight_ - 40};
    SDL_RenderDrawRect(renderer, &border);
    SDL_Rect border2 = {24, 24, renderWidth_ - 48, renderHeight_ - 48};
    SDL_RenderDrawRect(renderer, &border2);


    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 60);
    SDL_Rect vignette = {0, 0, renderWidth_, renderHeight_};
    SDL_RenderFillRect(renderer, &vignette);
}


void SDLRenderer::renderPresent() {

    updateParticles();


    for (auto& p : g_particles) {
        float t = 1.0f - (float)p.life / p.maxLife;
        SDL_SetRenderDrawColor(renderer, p.color.r, p.color.g, p.color.b, (Uint8)(p.color.a * (1.0f - t)));
        SDL_Rect r = {(int)p.x, (int)p.y, 4, 4};
        SDL_RenderFillRect(renderer, &r);
    }


    SDL_RenderPresent(renderer);
    frameCount_++;
}


void SDLRenderer::drawRect(int x, int y, int w, int h, SDL_Color color, bool filled) {
    SDL_Rect rect = {x, y, w, h};
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    if (filled) {
        SDL_RenderFillRect(renderer, &rect);
    } else {
        SDL_RenderDrawRect(renderer, &rect);
    }
}


void SDLRenderer::drawRoundedRect(int x, int y, int w, int h, int r, SDL_Color color, bool filled) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    if (filled) {

        SDL_Rect body = {x + r, y, w - 2*r, h};
        SDL_RenderFillRect(renderer, &body);
        SDL_Rect body2 = {x, y + r, w, h - 2*r};
        SDL_RenderFillRect(renderer, &body2);

        for (int i = 0; i < 4; i++) {
            int cx = (i < 2) ? x + r : x + w - r;
            int cy = (i % 2 == 0) ? y + r : y + h - r;
            SDL_Rect lineRect = {cx - r, cy, 2*r, 1};
            SDL_RenderFillRect(renderer, &lineRect);
            for (int dy = -r; dy <= r; dy++) {
                for (int dx = -r; dx <= r; dx++) {
                    if (dx*dx + dy*dy <= r*r) {
                        SDL_RenderDrawPoint(renderer, cx + dx, cy + dy);
                    }
                }
            }
        }
    } else {

        SDL_Rect rect = {x, y, w, h};
        SDL_RenderDrawRect(renderer, &rect);
    }
}


void SDLRenderer::showSelectMenu(SelectType selectType, int context) {
    clearScreen();
    SDL_Color titleColor = {255, 215, 0, 255};
    SDL_Color textColor = {255, 255, 255, 255};

    switch (selectType) {
        case SelectType::TITLE_UI: {
            renderTextCenterFont(renderer, fontTitle, "=== LONG TRANH HO DAU ===", 100, renderWidth_, titleColor);


            float pulse = 0.5f + 0.5f * sinf(frameCount_ * 0.05f);
            SDL_Color pulseColor = {(Uint8)(255), (Uint8)(200 + 55 * pulse), (Uint8)(50 * pulse), 255};
            renderTextCenterFont(renderer, fontTitle, "Tic-tac-toe - Dragon vs Tiger", 160, renderWidth_, pulseColor);

            renderTextCenterFont(renderer, fontNormal, "Press SPACE or Click to start!", 400, renderWidth_, textColor);


            if (texDragon) {
                SDL_Rect rd = {renderWidth_/4 - 100, 250, 200, 200};
                SDL_RenderCopy(renderer, texDragon, nullptr, &rd);
            }
            if (texTiger) {
                SDL_Rect rt = {3*renderWidth_/4 - 100, 250, 200, 200};
                SDL_RenderCopy(renderer, texTiger, nullptr, &rt);
            }
            break;
        }
        case SelectType::SIZE_UI: {
            renderTextCenterFont(renderer, fontTitle, "SELECT BOARD SIZE", 80, renderWidth_, titleColor);
            renderTextCenterFont(renderer, fontSmall, "Select size - press number or click", 130, renderWidth_, textColor);


            int bw = 80, bh = 50, gapX = 20, gapY = 20;
            int cols = 5;
            int totalW = cols * bw + (cols-1) * gapX;
            int startX = (renderWidth_ - totalW) / 2;
            int startY = 300;
            for (int i = 0; i < 10; i++) {
                int bx = startX + (i % cols) * (bw + gapX);
                int by = startY + (i / cols) * (bh + gapY);
                SDL_Color btnColor = {200, 170, 50, 255};
                drawRoundedRect(bx, by, bw, bh, 8, btnColor, true);
                std::string t = std::to_string(i + 3);
                renderTextWithFont(renderer, fontNormal, t, bx + (bw - 20) / 2, by + 12, {255, 255, 255, 255});
            }
            break;
        }
        case SelectType::GOAL_UI: {
            renderTextCenterFont(renderer, fontTitle, "SELECT WIN CONDITION", 80, renderWidth_, titleColor);
            renderTextCenterFont(renderer, fontSmall, "Select goal - press number or click", 130, renderWidth_, textColor);


            int bw = 80, bh = 50, gapX = 20, gapY = 20;
            int cols = 5;
            int totalW = cols * bw + (cols-1) * gapX;
            int startX = (renderWidth_ - totalW) / 2;
            int startY = 300;
            for (int i = 0; i < 10; i++) {
                int bx = startX + (i % cols) * (bw + gapX);
                int by = startY + (i / cols) * (bh + gapY);
                SDL_Color btnColor = {200, 170, 50, 255};
                drawRoundedRect(bx, by, bw, bh, 8, btnColor, true);
                std::string t = std::to_string(i + 3);
                renderTextWithFont(renderer, fontNormal, t, bx + (bw - 20) / 2, by + 12, {255, 255, 255, 255});
            }
            break;
        }
        case SelectType::GAME_MODE_UI: {
            renderTextCenterFont(renderer, fontTitle, "SELECT GAME MODE", 80, renderWidth_, titleColor);
            renderTextCenterFont(renderer, fontSmall, "Press 1/2/3 or click", 130, renderWidth_, textColor);


            int bw = 130, bh = 60, gapX = 30;
            int totalW = 3 * bw + 2 * gapX;
            int startX = (renderWidth_ - totalW) / 2;
            int startY = 350;
            std::string labels[3] = {"PVP", "PVE", "EVE"};
            SDL_Color colors[3] = {
                {50, 200, 100, 255},
                {200, 150, 50, 255},
                {200, 50, 150, 255}
            };
            for (int i = 0; i < 3; i++) {
                int bx = startX + i * (bw + gapX);
                drawRoundedRect(bx, startY, bw, bh, 10, colors[i], true);
                int tw = 0;
                if (fontSmall) TTF_SizeText(fontSmall, labels[i].c_str(), &tw, nullptr);
                renderTextWithFont(renderer, fontSmall, labels[i], bx + (bw - tw) / 2, startY + 18, {255, 255, 255, 255});
            }
            break;
        }
        case SelectType::BOT_LEVEL_UI:
        case SelectType::MUL_BOT_LEVEL_UI: {
            std::string text2 = "SELECT BOT LEVEL";
            if (context != NO_CONTEXT) text2 += " - BOT " + std::to_string(context + 1);
            renderTextCenterFont(renderer, fontTitle, text2, 80, renderWidth_, titleColor);
            renderTextCenterFont(renderer, fontSmall, "Choose bot difficulty", 130, renderWidth_, textColor);


            int bw = 160, bh = 60, gapX = 40;
            int totalW = 3 * bw + 2 * gapX;
            int startX = (renderWidth_ - totalW) / 2;
            int startY = 350;
            std::string labels[3] = {"EASY", "MEDIUM", "HARD"};
            SDL_Color colors[3] = {
                {50, 200, 50, 255},
                {200, 150, 50, 255},
                {200, 50, 50, 255}
            };
            for (int i = 0; i < 3; i++) {
                int bx = startX + i * (bw + gapX);
                drawRoundedRect(bx, startY, bw, bh, 10, colors[i], true);
                renderTextWithFont(renderer, fontNormal, labels[i], bx + (bw - 80) / 2, startY + 16, {255, 255, 255, 255});
            }
            break;
        }
        default:
            break;
    }
    renderPresent();
}


void SDLRenderer::showValidSelect(SelectType, int) {
}


void SDLRenderer::showInvalidSelect(SelectType, int) {
    SDL_Color red = {255, 50, 50, 255};
    renderTextCenterFont(renderer, fontNormal, "Invalid selection! Please try again.", renderHeight_/2, renderWidth_, red);
    renderPresent();
}


void SDLRenderer::displayBoard(const char board[][BOARD_N_MAX], const int size) {
    currentBoardSize_ = size;
    int areaW = renderWidth_ - 300;
    int areaH = renderHeight_ - 80;
    int cellSize = std::min(areaW, areaH) * 0.85 / size;
    int boardWidth = cellSize * size;
    int offsetX = (renderWidth_ - boardWidth) / 2;
    int offsetY = (renderHeight_ - boardWidth) / 2;


    SDL_SetRenderDrawColor(renderer, 100, 60, 20, 230);
    SDL_Rect boardOuter = {offsetX - 14, offsetY - 14, boardWidth + 28, boardWidth + 28};
    SDL_RenderFillRect(renderer, &boardOuter);

    SDL_SetRenderDrawColor(renderer, 60, 35, 10, 240);
    SDL_Rect boardBg = {offsetX - 8, offsetY - 8, boardWidth + 16, boardWidth + 16};
    SDL_RenderFillRect(renderer, &boardBg);

    SDL_SetRenderDrawColor(renderer, 42, 28, 12, 245);
    SDL_Rect boardInner = {offsetX - 4, offsetY - 4, boardWidth + 8, boardWidth + 8};
    SDL_RenderFillRect(renderer, &boardInner);


    float pulse = 0.7f + 0.3f * sinf(frameCount_ * 0.03f);
    SDL_Color gridColor = {(Uint8)(180 * pulse), (Uint8)(130 * pulse), (Uint8)(30 * pulse), 200};

    for (int i = 0; i <= size; i++) {
        drawRect(offsetX + i * cellSize, offsetY, 2, boardWidth, gridColor, true);
        drawRect(offsetX, offsetY + i * cellSize, boardWidth, 2, gridColor, true);
    }


    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int cx = offsetX + j * cellSize + cellSize/2;
            int cy = offsetY + i * cellSize + cellSize/2;
            if (board[i][j] == 'X') {

                SDL_Color xColor = {0, 220, 255, 255};
                int s = cellSize/3;
                int thick = std::max(3, cellSize/10);


                SDL_SetRenderDrawColor(renderer, 0, 30, 50, 100);
                for (int t = -thick/2; t <= thick/2; t++) {
                    SDL_RenderDrawLine(renderer, cx-s+t+3, cy-s+3, cx+s+t+3, cy+s+3);
                    SDL_RenderDrawLine(renderer, cx-s+t+3, cy+s+3, cx+s+t+3, cy-s+3);
                }


                int gt = thick + 3;
                SDL_SetRenderDrawColor(renderer, xColor.r, xColor.g, xColor.b, 80);
                for (int t = -gt/2; t <= gt/2; t++) {
                    SDL_RenderDrawLine(renderer, cx-s+t, cy-s, cx+s+t, cy+s);
                    SDL_RenderDrawLine(renderer, cx-s+t, cy+s, cx+s+t, cy-s);
                }


                SDL_SetRenderDrawColor(renderer, 80, 240, 255, 255);
                for (int t = -thick/2; t <= thick/2; t++) {
                    SDL_RenderDrawLine(renderer, cx-s+t, cy-s, cx+s+t, cy+s);
                    SDL_RenderDrawLine(renderer, cx-s+t, cy+s, cx+s+t, cy-s);
                }


                SDL_SetRenderDrawColor(renderer, 200, 255, 255, 255);
                SDL_RenderDrawPoint(renderer, cx, cy);
                SDL_RenderDrawPoint(renderer, cx+1, cy);
                SDL_RenderDrawPoint(renderer, cx-1, cy);
                SDL_RenderDrawPoint(renderer, cx, cy+1);
                SDL_RenderDrawPoint(renderer, cx, cy-1);

            } else if (board[i][j] == 'O') {

                int R = cellSize/3;
                int thick = std::max(3, cellSize/10);
                int outerR = R + thick/2;
                int innerR = R - thick/2;


                SDL_SetRenderDrawColor(renderer, 180, 10, 10, 255);

                for (int dy = -outerR; dy <= outerR; dy++) {
                    int row = cy + dy;
                    int outerHalf = (int)(sqrtf((float)(outerR*outerR - dy*dy)));
                    int left = cx - outerHalf;
                    int right = cx + outerHalf;

                    if (abs(dy) <= innerR) {

                        int innerHalf = (int)(sqrtf((float)(innerR*innerR - dy*dy)));
                        if (left <= cx - innerHalf - 1)
                            SDL_RenderDrawLine(renderer, left, row, cx - innerHalf - 1, row);
                        if (cx + innerHalf + 1 <= right)
                            SDL_RenderDrawLine(renderer, cx + innerHalf + 1, row, right, row);
                    } else {

                        SDL_RenderDrawLine(renderer, left, row, right, row);
                    }
                }
            }
        }
    }


    if (texDragon) {
        int dw = 150, dh = 150;
        int dx = 30;
        int dy = renderHeight_ - dh - 30;
        SDL_Rect rd = {dx, dy, dw, dh};
        SDL_RenderCopy(renderer, texDragon, nullptr, &rd);
    }
    if (texTiger) {
        int tw = 150, th = 150;
        int tx = renderWidth_ - tw - 30;
        int ty = renderHeight_ - th - 30;
        SDL_Rect rt = {tx, ty, tw, th};
        SDL_RenderCopy(renderer, texTiger, nullptr, &rt);
    }
}


void SDLRenderer::showMove(const int , const int ) {
    if (sfxMove) {
        Mix_PlayChannel(-1, sfxMove, 0);
    }
    renderPresent();
}


void SDLRenderer::showInvalidMove() {
    SDL_Color red = {255, 50, 50, 255};
    renderTextCenterFont(renderer, fontNormal, "Invalid move! Choose an empty cell.", renderHeight_ - 50, renderWidth_, red);
    renderPresent();
}


void SDLRenderer::showPlayer(const int player, const bool is_bot, const int ) {
    currentPlayer_ = player;

    std::string name = (player == 0) ? "AZURE DRAGON" : "BLAZING TIGER";
    std::string symbol = (player == 0) ? "X" : "O";
    SDL_Color color = (player == 0)
        ? SDL_Color{0, 220, 255, 255}
        : SDL_Color{255, 30, 30, 255};

    std::string status;
    if (is_bot) {
        status = name + " (" + symbol + ") is thinking...";
    } else {
        status = name + " (" + symbol + ") - Your turn!";
    }


    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
    SDL_Rect bg = {0, renderHeight_ - 40, renderWidth_, 40};
    SDL_RenderFillRect(renderer, &bg);

    renderTextWithFont(renderer, fontNormal, status, 20, renderHeight_ - 35, color);
    renderPresent();
}


void SDLRenderer::showResult(const int winner, const bool , const WinLine* winLine) {

    for (int flash = 0; flash < 3; flash++) {

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 30);
        SDL_Rect rect = {0, 0, renderWidth_, renderHeight_};
        SDL_RenderFillRect(renderer, &rect);


        if (winLine && currentBoardSize_ > 0) {
            int cellSize = std::min(renderWidth_ - 300, renderHeight_ - 80) * 0.85 / currentBoardSize_;
            int boardWidth = cellSize * currentBoardSize_;
            int offsetX = (renderWidth_ - boardWidth) / 2;
            int offsetY = (renderHeight_ - boardWidth) / 2;


            uint8_t alpha = (flash % 2 == 0) ? 180 : 80;
            uint8_t lineAlpha = (flash % 2 == 0) ? 220 : 120;
            SDL_Color hl = {(winner == 0) ? (Uint8)0 : (Uint8)255,
                           (winner == 0) ? (Uint8)255 : (Uint8)30,
                           (winner == 0) ? (Uint8)255 : (Uint8)30, alpha};
            SDL_Color lineColor = {(winner == 0) ? (Uint8)0 : (Uint8)255,
                                  (winner == 0) ? (Uint8)255 : (Uint8)30,
                                  (winner == 0) ? (Uint8)255 : (Uint8)30, lineAlpha};

            for (auto p : winLine->cells) {
                drawRect(offsetX + p.second * cellSize, offsetY + p.first * cellSize,
                        cellSize, cellSize, hl, true);
                spawnSparks(offsetX + p.second * cellSize + cellSize/2,
                           offsetY + p.first * cellSize + cellSize/2,
                           hl, 10);
            }


            if (winLine->cells.size() >= 2) {
                auto first = winLine->cells.front();
                auto last = winLine->cells.back();
                int x1 = offsetX + first.second * cellSize + cellSize/2;
                int y1 = offsetY + first.first * cellSize + cellSize/2;
                int x2 = offsetX + last.second * cellSize + cellSize/2;
                int y2 = offsetY + last.first * cellSize + cellSize/2;

                SDL_SetRenderDrawColor(renderer, lineColor.r, lineColor.g, lineColor.b, lineColor.a);

                for (int thick = -4; thick <= 4; thick++) {
                    SDL_RenderDrawLine(renderer, x1 + (int)(thick * cosf(atan2f(y2-y1, x2-x1) + 3.14159f/2)),
                                                   y1 + (int)(thick * sinf(atan2f(y2-y1, x2-x1) + 3.14159f/2)),
                                                   x2 + (int)(thick * cosf(atan2f(y2-y1, x2-x1) + 3.14159f/2)),
                                                   y2 + (int)(thick * sinf(atan2f(y2-y1, x2-x1) + 3.14159f/2)));
                }
            }
        }


        std::string text;
        SDL_Color color;
        if (winner == DRAW_RESULT) {
            text = "DRAW! NO ONE WINS!";
            color = {200, 200, 200, 255};
        } else if (winner == 0) {
            text = "AZURE DRAGON WINS!";
            color = {0, 220, 255, 255};
        } else {
            text = "BLAZING TIGER WINS!";
            color = {255, 30, 30, 255};
        }

        renderTextCenterFont(renderer, fontTitle, text, renderHeight_/3, renderWidth_, color);
        renderPresent();
        SDL_Delay(300);
    }


    std::string subtext;
    if (winner == DRAW_RESULT) {
        subtext = "A great battle with no victor!";
    } else if (winner == 0) {
        subtext = "Azure Dragon's might - Unmatched!";
    } else {
        subtext = "Blazing Tiger's fury - Unstoppable!";
    }
    SDL_Color white = {255, 255, 255, 255};
    renderTextCenterFont(renderer, fontSmall, subtext, renderHeight_/3 + 50, renderWidth_, white);
    renderTextCenterFont(renderer, fontNormal, "Press SPACE or Click to continue", renderHeight_ - 100, renderWidth_, white);
    renderPresent();
}


void SDLRenderer::printResult(const GameResult& gameResult) {
    if (gameResult.winner == DRAW_RESULT) {
        std::cout << "Winner: -1, isBot: " << gameResult.isBot << ", turns: " << gameResult.turns << "\n";
    } else {
        std::cout << "Winner: " << gameResult.winner << ", isBot: " << gameResult.isBot << ", turns: " << gameResult.turns << "\n";
    }
}


void SDLRenderer::close() {

    if (texDragon) SDL_DestroyTexture(texDragon);
    if (texTiger) SDL_DestroyTexture(texTiger);

    if (fontTitle) TTF_CloseFont(fontTitle);
    if (fontNormal) TTF_CloseFont(fontNormal);
    if (fontSmall) TTF_CloseFont(fontSmall);

    if (sfxMove) Mix_FreeChunk(sfxMove);
    Mix_CloseAudio();
    IMG_Quit();
    TTF_Quit();

    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();

    g_particles.clear();
}
