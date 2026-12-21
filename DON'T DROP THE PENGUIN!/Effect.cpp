
#include "Effect.h"
#include "DxLib.h"
#include <tchar.h>

Effect::Effect() : frames(0), paused(false) {}

void Effect::Trigger()
{
    frames = 20;
}

void Effect::Pause()
{
    paused = true;
}

void Effect::Resume()
{
    paused = false;
}

void Effect::Reset()
{
    frames = 0;
    paused = false;
}

void Effect::Draw()
{
    if (frames > 0)
    {
        DrawString(
            10,
            10,
            _T("ICE CRACK!"),
            GetColor(255, 255, 255)
        );

        // ポーズ中は残り時間を減らさない
        if (!paused)
        {
            frames--;
        }
    }
}
