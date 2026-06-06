#pragma once


#include "../setup.h"
#include "bot_lv2.h"


class BotLevel3 : public BotLevel2 {
   protected:

    pII hard_level(char board[][BOARD_N_MAX], const int size, const int goal);

   public:

    BotLevel3(const BotLevel& _level, const char& _symbol);


    pII getMove(char board[][BOARD_N_MAX], const int size, const int goal) override;
};
