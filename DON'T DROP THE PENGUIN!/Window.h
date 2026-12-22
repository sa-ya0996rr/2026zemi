#pragma once

#include "DxLib.h"
#include <tchar.h>
#include "Player.h"
#include "ChargeImpact.h"

class Window
{
public:
    void DrawTitle(int select);
    void DrawMode(int select);

    void DrawPlay(
        int current,
        int mode,
        Player players[2],
        int turn,
        ChargeImpact& charge
    );

    void DrawChanceChoice();
    void DrawChanceMiss();
    void DrawGameOver(int winner, int mode);

    void DrawBackground();
    void DrawPanel(int x1, int y1, int x2, int y2, int alpha);

private:
    void Center(int y, const TCHAR* text, int color);
};
