
#include "Game.h"
#include <tchar.h>

// コンストラクタ
Game::Game()
    : scene(SCENE_TITLE),
    mode(0),
    cpuDifficulty(1),
    currentPlayer(0),
    menuSelect(0),
    pauseMenuSelect(0),
    winner(-1),
    turn(0),
    cpuTurn(false),
    pendingChance(false),
    pendingTile(-1),
    previousEnter(0),
    previousUp(0),
    previousDown(0),
    previousSpace(0),
    previousMouse(0),
    previousP(0),
    mouseX(0),
    mouseY(0),
    backgroundHandle(-1)
{
}

// 終了処理
Game::~Game()
{
    penguins[0].Release();

    if (backgroundHandle != -1)
    {
        DeleteGraph(backgroundHandle);
        backgroundHandle = -1;
    }
}

// 初期化
void Game::Init()
{
    backgroundHandle = LoadGraph(_T("images/background.png"));

    ice.Init();

    penguins[0].Init();

    penguins[0].SetPosition(15);
}

// 試合開始
void Game::StartMatch()
{
    ice.Init();

    // チャージ状態をリセット
    charge.Cancel();

    // エフェクトもリセット
    effect.Reset();

    // 通常の開始位置
    int startTile = 18;

    // CPU戦かつHARDの場合だけランダムにする
    if (mode == 1 && cpuDifficulty == 2)
    {
        do
        {
            startTile = GetRand(TILE_COUNT - 1);

        } while (!ice.IsTilePresent(startTile));
    }

    penguins[0].SetPosition(startTile);

    players[0].Reset();
    players[1].Reset();

    currentPlayer = 0;
    turn = 0;
    winner = -1;

    pendingChance = false;
    pendingTile = -1;

    pauseMenuSelect = 0;

    scene = SCENE_PLAY;
}

// 更新
void Game::Update()
{
    int enter = CheckHitKey(KEY_INPUT_RETURN);
    int up = CheckHitKey(KEY_INPUT_UP);
    int down = CheckHitKey(KEY_INPUT_DOWN);
    int space = CheckHitKey(KEY_INPUT_SPACE);
    int p = CheckHitKey(KEY_INPUT_P);

    int mouse = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;

    // プレイヤーのターン中にPキーでポーズ
    // CPUのターンではポーズできない
    if (scene == SCENE_PLAY &&
        !(mode == 1 && currentPlayer == 1) &&
        p && !previousP)
    {
        scene = SCENE_PAUSE;

        pauseMenuSelect = 0;

        // チャージ中ならゲージも停止
        charge.Pause();

        // エフェクトも停止
        effect.Pause();
    }

    switch (scene)
    {
    case SCENE_TITLE:
        HandleTitle();
        break;

    case SCENE_MODE:
        HandleMode();
        break;

    case SCENE_PLAY:
        HandlePlay();
        break;

    case SCENE_PAUSE:
        HandlePause();
        break;

    case SCENE_CHANCE_CHOICE:
    {
        int mx, my;
        GetMousePoint(&mx, &my);

        if (enter && !previousEnter)
        {
            players[currentPlayer].SetTicket(true);

            pendingChance = false;
            pendingTile = -1;

            currentPlayer = 1 - currentPlayer;
            turn++;

            scene = SCENE_PLAY;
        }
        else if (mouse && !previousMouse)
        {
            if (mx < 500)
            {
                players[currentPlayer].SetTicket(true);

                pendingChance = false;
                pendingTile = -1;

                currentPlayer = 1 - currentPlayer;
                turn++;

                scene = SCENE_PLAY;
            }
            else
            {
                pendingChance = false;
                pendingTile = -1;

                scene = SCENE_PLAY;
            }
        }

        break;
    }

    case SCENE_CHANCE_MISS:
        if ((enter && !previousEnter) ||
            (mouse && !previousMouse))
        {
            pendingChance = false;
            pendingTile = -1;

            currentPlayer = 1 - currentPlayer;
            turn++;

            scene = SCENE_PLAY;
        }
        break;

    case SCENE_GAMEOVER:
        if (enter && !previousEnter)
        {
            scene = SCENE_TITLE;
            menuSelect = 0;
        }
        break;
    }

    previousEnter = enter;
    previousUp = up;
    previousDown = down;
    previousSpace = space;
    previousMouse = mouse;
    previousP = p;
}

// タイトル画面
void Game::HandleTitle()
{
    int mx, my;
    GetMousePoint(&mx, &my);

    int mouse = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;

    bool mouseClick = mouse && !previousMouse;
    bool enterClick = CheckHitKey(KEY_INPUT_RETURN) && !previousEnter;

    if (CheckHitKey(KEY_INPUT_UP) && !previousUp)
    {
        menuSelect = (menuSelect + 2) % 3;
    }

    if (CheckHitKey(KEY_INPUT_DOWN) && !previousDown)
    {
        menuSelect = (menuSelect + 1) % 3;
    }

    for (int i = 0; i < 3; i++)
    {
        int top = 440 + i * 55;
        int bottom = 485 + i * 55;

        if (mx >= 350 && mx <= 650 &&
            my >= top && my <= bottom)
        {
            menuSelect = i;
        }
    }

    bool decide = enterClick;

    if (mouseClick)
    {
        int top = 440 + menuSelect * 55;
        int bottom = 485 + menuSelect * 55;

        if (mx >= 350 && mx <= 650 &&
            my >= top && my <= bottom)
        {
            decide = true;
        }
    }

    if (decide)
    {
        if (menuSelect == 0)
        {
            mode = 0;
            StartMatch();
        }
        else if (menuSelect == 1)
        {
            mode = 1;
            scene = SCENE_MODE;
            menuSelect = 0;
        }
    }
}

// CPU難易度選択
void Game::HandleMode()
{
    int mx, my;
    GetMousePoint(&mx, &my);

    int mouse = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;

    bool mouseClick = mouse && !previousMouse;
    bool enterClick = CheckHitKey(KEY_INPUT_RETURN) && !previousEnter;

    if (CheckHitKey(KEY_INPUT_UP) && !previousUp)
    {
        menuSelect = (menuSelect + 2) % 3;
    }

    if (CheckHitKey(KEY_INPUT_DOWN) && !previousDown)
    {
        menuSelect = (menuSelect + 1) % 3;
    }

    for (int i = 0; i < 3; i++)
    {
        int top = 350 + i * 60;
        int bottom = 395 + i * 60;

        if (mx >= 350 && mx <= 650 &&
            my >= top && my <= bottom)
        {
            menuSelect = i;
        }
    }

    bool decide = enterClick;

    if (mouseClick)
    {
        int top = 350 + menuSelect * 60;
        int bottom = 395 + menuSelect * 60;

        if (mx >= 350 && mx <= 650 &&
            my >= top && my <= bottom)
        {
            decide = true;
        }
    }

    if (decide)
    {
        if (menuSelect == 0)
        {
            cpuDifficulty = 0;
        }
        else if (menuSelect == 1)
        {
            cpuDifficulty = 1;
        }
        else
        {
            cpuDifficulty = 2;
        }

        StartMatch();
        menuSelect = 0;
    }
}

// ゲーム中
void Game::HandlePlay()
{
    cpuTurn = (mode == 1 && currentPlayer == 1);

    // CPUのターン
    if (cpuTurn)
    {
        int tile = cpu.ChooseTile(ice, penguins, cpuDifficulty);

        if (tile < 0)
        {
            winner = 0;
            scene = SCENE_GAMEOVER;
            return;
        }

        if (ice.IsChance(tile))
        {
            ice.RemoveTile(tile);
            players[1].SetTicket(true);

            if (CheckUnsafeLastLine())
            {
                return;
            }
        }

        int power = cpu.RollPower(cpuDifficulty);

        ice.ApplyDamage(tile, power);

        if (CheckUnsafeLastLine())
        {
            return;
        }

        ice.ResolveCollapse(penguins);

        effect.Trigger();

        CheckGameOver();

        if (scene != SCENE_GAMEOVER)
        {
            currentPlayer = 0;
            turn++;
        }

        return;
    }

    int mx, my;
    GetMousePoint(&mx, &my);

    int tile = ice.HitTest(mx, my);

    // 氷をクリックしてチャージ開始
    if ((GetMouseInput() & MOUSE_INPUT_LEFT) &&
        !previousMouse &&
        tile >= 0)
    {
        if (penguins[0].IsOnTile(tile, ice) ||
            penguins[1].IsOnTile(tile, ice))
        {
            return;
        }

        pendingTile = tile;

        charge.Start(false);
    }

    // チャージ中
    if (charge.IsRunning())
    {
        if (CheckHitKey(KEY_INPUT_SPACE) && !previousSpace)
        {
            if (pendingTile >= 0 &&
                ice.IsChance(pendingTile))
            {
                int gauge = charge.StopGauge();

                HandleChanceResult(gauge);
            }
            else
            {
                int power = charge.Stop();

                HandleChargeResult(power, power >= 100);
            }
        }
    }
    else
    {
        // チャンス氷の出現
        if (turn > 0 &&
            !ice.HasChanceIce() &&
            GetRand(99) < 20)
        {
            // ice.SpawnChanceIce();
        }
    }
}

// ポーズ画面
void Game::HandlePause()
{
    int mx, my;
    GetMousePoint(&mx, &my);

    int mouse = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;

    bool mouseClick = mouse && !previousMouse;
    bool enterClick = CheckHitKey(KEY_INPUT_RETURN) && !previousEnter;

    // 上下キーで選択
    if (CheckHitKey(KEY_INPUT_UP) && !previousUp)
    {
        pauseMenuSelect = (pauseMenuSelect + 2) % 3;
    }

    if (CheckHitKey(KEY_INPUT_DOWN) && !previousDown)
    {
        pauseMenuSelect = (pauseMenuSelect + 1) % 3;
    }

    // マウス位置で選択
    for (int i = 0; i < 3; i++)
    {
        int top = 350 + i * 60;
        int bottom = 395 + i * 60;

        if (mx >= 350 && mx <= 650 &&
            my >= top && my <= bottom)
        {
            pauseMenuSelect = i;
        }
    }

    bool decide = enterClick;

    // マウスクリックで決定
    if (mouseClick)
    {
        int top = 350 + pauseMenuSelect * 60;
        int bottom = 395 + pauseMenuSelect * 60;

        if (mx >= 350 && mx <= 650 &&
            my >= top && my <= bottom)
        {
            decide = true;
        }
    }

    if (!decide)
    {
        return;
    }

    // 続ける
    if (pauseMenuSelect == 0)
    {
        charge.Resume();
        effect.Resume();

        scene = SCENE_PLAY;
    }
    // リスタート
    else if (pauseMenuSelect == 1)
    {
        StartMatch();
    }
    // タイトル
    else
    {
        charge.Cancel();
        effect.Reset();

        scene = SCENE_TITLE;
        menuSelect = 0;
        pauseMenuSelect = 0;
    }
}

// 通常氷のチャージ結果
void Game::HandleChargeResult(int power, bool perfect)
{
    if (pendingTile < 0)
    {
        return;
    }

    ice.ApplyDamage(pendingTile, power);

    if (CheckUnsafeLastLine())
    {
        pendingTile = -1;
        return;
    }

    ice.ResolveCollapse(penguins);

    effect.Trigger();

    CheckGameOver();

    if (scene != SCENE_GAMEOVER)
    {
        currentPlayer = 1 - currentPlayer;
        turn++;
    }

    pendingTile = -1;
}

// チャンス氷のチャージ結果
void Game::HandleChanceResult(int gauge)
{
    if (pendingTile < 0)
    {
        return;
    }

    ice.RemoveTile(pendingTile);

    if (CheckUnsafeLastLine())
    {
        pendingTile = -1;
        return;
    }

    ice.ResolveCollapse(penguins);

    effect.Trigger();

    CheckGameOver();

    if (scene == SCENE_GAMEOVER)
    {
        pendingTile = -1;
        return;
    }

    if (gauge >= 950)
    {
        pendingChance = true;

        scene = SCENE_CHANCE_CHOICE;
    }
    else
    {
        pendingChance = true;

        scene = SCENE_CHANCE_MISS;
    }
}

// ゲームオーバー判定
void Game::CheckGameOver()
{
    if (penguins[0].HasFallen(ice))
    {
        winner = 1 - currentPlayer;
        scene = SCENE_GAMEOVER;
    }
}

// 描画
void Game::Draw()
{
    if (scene == SCENE_TITLE)
    {
        window.DrawTitle(menuSelect);
    }
    else if (scene == SCENE_MODE)
    {
        window.DrawMode(menuSelect);
    }
    else if (scene == SCENE_PLAY ||
        scene == SCENE_PAUSE ||
        scene == SCENE_CHANCE_CHOICE ||
        scene == SCENE_CHANCE_MISS)
    {
        window.DrawBackground();

        static int blurredBackgroundHandle = -1;
        static bool blurLoaded = false;

        if (!blurLoaded)
        {
            blurredBackgroundHandle = LoadGraph(_T("images/background.png"));

            if (blurredBackgroundHandle != -1)
            {
                GraphFilter(
                    blurredBackgroundHandle,
                    DX_GRAPH_FILTER_GAUSS,
                    16,
                    700
                );
            }

            blurLoaded = true;
        }

        if (blurredBackgroundHandle != -1)
        {
            DrawExtendGraph(
                0, 0,
                1000, 800,
                blurredBackgroundHandle,
                TRUE
            );
        }

        ice.Draw(charge.IsRunning() ? pendingTile : -1);

        penguins[0].Draw(ice, 0);

        window.DrawPlay(
            currentPlayer,
            mode,
            players,
            turn,
            charge
        );

        if (scene == SCENE_CHANCE_CHOICE)
        {
            window.DrawChanceChoice();
        }

        if (scene == SCENE_CHANCE_MISS)
        {
            window.DrawChanceMiss();
        }

        // ポーズ画面
        if (scene == SCENE_PAUSE)
        {
            int white = GetColor(255, 255, 255);
            int black = GetColor(0, 0, 0);
            int yellow = GetColor(255, 220, 0);
            int gray = GetColor(100, 100, 100);

            // 画面全体を暗くする
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 180);
            DrawBox(
                0, 0,
                1000, 800,
                black,
                TRUE
            );
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

            // ポーズ画面のパネル
            DrawBox(
                300, 230,
                700, 570,
                gray,
                TRUE
            );

            DrawBox(
                300, 230,
                700, 570,
                white,
                FALSE
            );

            // タイトル
            SetFontSize(40);
            DrawString(
                435, 260,
                _T("PAUSE"),
                white
            );

            // メニュー
            const TCHAR* pauseItems[3] =
            {
                _T("続ける"),
                _T("リスタート"),
                _T("タイトル")
            };

            SetFontSize(28);

            for (int i = 0; i < 3; i++)
            {
                int top = 350 + i * 60;
                int bottom = 395 + i * 60;

                int color = (i == pauseMenuSelect)
                    ? yellow
                    : white;

                if (i == pauseMenuSelect)
                {
                    DrawBox(
                        350, top,
                        650, bottom,
                        GetColor(60, 60, 60),
                        TRUE
                    );
                }

                int textWidth = GetDrawStringWidth(
                    pauseItems[i],
                    _tcslen(pauseItems[i])
                );

                DrawString(
                    500 - textWidth / 2,
                    top + 5,
                    pauseItems[i],
                    color
                );
            }
        }
    }
    else
    {
        window.DrawGameOver(winner, mode);
    }

    effect.Draw();
}

// 危険な最後の一列を判定
bool Game::CheckUnsafeLastLine()
{
    if (!ice.IsUnsafeLastLine())
    {
        return false;
    }

    ice.RemoveAllTiles();

    ice.ResolveCollapse(penguins);

    effect.Trigger();

    CheckGameOver();

    return true;
}
