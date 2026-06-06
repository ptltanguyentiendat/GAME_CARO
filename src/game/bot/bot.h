#pragma once


#include "../setup.h"


class Bot {
   protected:
    const BotLevel level;
    const char symbol;
    const char op_symbol;

   public:

    Bot(const BotLevel& _level, const char& _symbol);


    virtual ~Bot() = default;


    virtual pII getMove(char board[][BOARD_N_MAX], const int size, const int goal) = 0;
};
