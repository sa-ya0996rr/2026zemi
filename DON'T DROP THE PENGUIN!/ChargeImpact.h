
#pragma once

class ChargeImpact
{
public:
    ChargeImpact();

    void Start(bool fast);
    bool IsRunning() const;

    int Stop();
    int StopGauge();

    int GetGauge() const;
    int GetSpeed() const;

    // ポーズ関連
    void Pause();
    void Resume();
    void Cancel();

private:
    bool running;
    bool fastMode;
    bool paused;

    int startTime;
    int pauseStartTime;
    int speed;
};
