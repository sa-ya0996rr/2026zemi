
#pragma once

class Effect
{
public:
    Effect();

    void Trigger();
    void Draw();

    void Pause();
    void Resume();
    void Reset();

private:
    int frames;
    bool paused;
};
