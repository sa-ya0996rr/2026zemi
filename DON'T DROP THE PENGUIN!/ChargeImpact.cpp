#include "ChargeImpact.h"
#include "DxLib.h"

// コンストラクタ
// メンバ変数の初期値を設定する
ChargeImpact::ChargeImpact()
    : running(false),   // ゲージが動作中かどうか（初期状態は停止）
    fastMode(false),    // 高速モードかどうか（初期状態は通常）
    paused(false),
    startTime(0),       // ゲージ開始時刻
    pauseStartTime(0),
    speed(1)            // ゲージの速度
{}
/*
コンストラクタってなに？
コンストラクタは、新しいものを作ったときに、最初の準備をしてくれるものだよ。

例えば、おもちゃのロボットを想像してみて！
ロボットを買ってきたとき、最初はこんな状態にしたいよね。

・電源はOFF
・体力は100
・動く速さは1

このように、ロボットを使い始める前に、最初の状態を決めておくよね。
プログラムでも同じことをするんだ。
それが コンストラクタ だよ！

今回のプログラムで見てみよう

ChargeImpact::ChargeImpact()
    : running(false),
      fastMode(false),
      startTime(0),
      speed(1)
{}

これは、チャージゲージを使い始める前に、最初の状態を決めているんだ。

例えば、
・running(false)   → ゲージは動いていない
・fastMode(false)  → 高速モードではない
・startTime(0)     → 開始時間は0
・speed(1)         → 速度は1

つまり、チャージゲージを使うための準備をしているんだね！

いつ動くの？
例えば、こんなコードを書いたとするよ。
ChargeImpact charge;

これは「ChargeImpactというものを新しく作ってね！」という意味。

すると、自動的にコンストラクタが動いて、最初の準備をしてくれるよ。

動く順番

① ChargeImpactを作る
② コンストラクタが自動で動く
③ 最初の状態が設定される
④ チャージゲージを使えるようになる！

今日覚えてほしいこと
コンストラクタとは、「新しいものを作ったときに、自動で最初の準備をしてくれるもの」
ロボットやゲームのキャラクターなどを作ったときに、最初の状態を決めておくためのものだよ。
まずは「コンストラクタ＝作ったときの初期設定をするもの」と覚えておけばOK！ 👍
＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝
⏭このコードに出てくる ChargeImpact::ChargeImpact() の「なぜ同じ名前が2回あるのか」

今回は.hと.cppで「同じ名前が2個ある理由」を、学校の先生と生徒に例えて説明するね。

① まず、2つの場所を見てみよう
   実は、ChargeImpact が書いてある場所は2つあるんだ。

   1つ目：ChargeImpact.h

    class ChargeImpact
    {
    public:
        ChargeImpact();
    };
   
   2つ目：ChargeImpact.cpp

    ChargeImpact::ChargeImpact()
        : running(false),
          fastMode(false),
          startTime(0),
          speed(1)
    {}

② それぞれ役割が違う！
   学校で例えると、
   ・.h ファイルは「先生が生徒に、これから何をするか教える場所」
   ・.cpp ファイルは「実際にその内容を実行する場所」
   というイメージだよ。

   もう少し詳しく説明するね。

   1つ目のChargeImpact()
   .h に書いてある ChargeImpact();
   これは「ChargeImpactというコンストラクタがありますよ！」と知らせているだけ。
   つまり、紹介しているだけなんだ。

   2つ目のChargeImpact()
   .cpp に書いてある ChargeImpact::ChargeImpact()
   ChargeImpact::ChargeImpact()
   {
   }
   こちらは、実際に何をするのかを書いている。
   つまり、仕事の内容を書いているんだ。

③ どうして2回書く必要があるの？
   例えば、友達にこう伝えるとするね。

     .h（先生）：「次は、掃除をするよ！」
   .cpp（生徒）：「ほうきで床を掃いて、机を拭くね！」

   最初に「掃除をする」ということを知らせておいて、別の場所に詳しい内容を書くんだ。
   C++でも同じように、何があるのかを知らせる場所と、実際の処理を書く場所を分けているんだよ。

④ 今日覚えてほしいこと
   ChargeImpact.h
   宣言（せんげん）
   「こういうコンストラクタがありますよ！」と知らせる。

   ChargeImpact.cpp
   定義（ていぎ）
   「実際にはこういう処理をします！」と中身を書く。

   つまり、同じコンストラクタを2個作っているわけじゃないんだよ！
   1つは紹介、もう1つは実際の中身。
   この違いが分かればバッチリ！
＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝
⏭ChargeImpact::ChargeImpact()の「ChargeImpact」が :: の左側と右側で、何が違うのかということ！

左と右の役割
実は、それぞれ役割が違うんだよ。

ChargeImpact
左側：クラスの名前
「どのクラスに所属している関数なのか」を表しているよ。

ChargeImpact()
右側：コンストラクタの名前
「どの関数を作っているのか」を表しているよ。

もっと簡単に例えると
学校で例えてみよう！

・左側の ChargeImpact → 何年何組の人なのか
・右側の ChargeImpact() → その人の名前

つまり、ChargeImpact::ChargeImpact() は、
「ChargeImpactクラスに所属しているChargeImpactというコンストラクタですよ！」という意味なんだ。

もう1つ覚えてほしいこと
実は :: は、C++では「スコープ解決演算子（スコープかいけつえんざんし）」という名前があるよ。

難しい名前だけど、今は :: ＝「このクラスの」と覚えておけば大丈夫！

ここまで理解できたら、かなり大きな一歩だよ！
＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝
❓左側：クラスの名前ってやつのクラスってのは、ソリューションエクスプローラーに入ってるファイルのことかな？

   惜しい！！
   でも、すごくいいところに気づいているよ！
   答えは、クラスはファイルのことではないよ！

① ファイルとクラスは別物
   Visual Studioのソリューションエクスプローラーにあるファイルを見てみよう。

   例えば、今回のプログラムには、
   ・ChargeImpact.h
   ・ChargeImpact.cpp

   という2つのファイルがあるよね。

   この2つのファイルに書かれているのが、ChargeImpact というクラスに関係するプログラムなんだ。

② クラスって何？
   クラスは、簡単に言うと 設計図 のことだよ！

   例えば、ロボットを作るとするね。
   ・   クラス 　 → ロボットの設計図
   ・オブジェクト → 設計図から実際に作ったロボット

   つまり、クラスは「どんな機能や情報を持つものを作るか」を決めるものなんだ。

③ 今回のプログラムで考えてみよう
   ChargeImpact.h の中に、こんなコードがあるはずだよ。

   class ChargeImpact
   {
   public:
       ChargeImpact();
   };

   この部分の class ChargeImpact が、クラスを作っているところなんだ！
   そして、ChargeImpact::ChargeImpact() は、
   「ChargeImpactというクラスに所属しているコンストラクタですよ」という意味になるよ。

④ 今日覚えてほしいこと

   　　名前　　　　　　　　　意味
   　ファイル　　　プログラムを保存する場所
   　　クラス　　　オブジェクトを作るための設計図
   オブジェクト　　クラスから作られた実際のもの

   ファイルの中にクラスが書かれていると考えればOK！
   ちなみに、ChargeImpact.h と ChargeImpact.cpp は、同じクラスに関係する内容を分けて書いているんだよ！ 👍

   =============================================================================================================
   テスト
   1．コンストラクタとは、どんなもの？
        A 最初の状態を設定するもの
        B 画面に絵を表示するもの
        C プログラムを終了するもの
        D ファイルを保存するもの
   

   2．次のコードを実行したとき、コンストラクタはいつ呼び出される？
      ChargeImpact charge;
        A ゲームを終了したとき
        B オブジェクトを作ったとき
        C 毎秒必ず呼び出される
        D 画面をクリックしたとき


   3．コンストラクタの名前について、正しいのはどれ？
        A 必ず「Start」という名前になる
        B 必ず「Stop」という名前になる
        C クラスと同じ名前になる
        D 自分で好きな名前を付けられる


   4．次のコードの左側の ChargeImpact は何を表している？
      ChargeImpact::ChargeImpact()
        A ファイルの名前
        B コンストラクタの戻り値
        C 所属しているクラスの名前
        D ゲージの速度


   5．次のコードの右側の ChargeImpact() は何を表している？
      ChargeImpact::ChargeImpact()
        A コンストラクタの名前
        B ファイルの名前
        C ゲージの速度
        D クラスの保存場所


   6．ChargeImpact.h に書いてある次のコードは、何をしている？
      ChargeImpact();
        A コンストラクタの実際の処理を書く
        B コンストラクタがあることを知らせる
        C ゲージを停止する
        D ゲージの速度を変更する


   7．C++で「クラス」とは、どんなものだったかな？
        A プログラムを保存するファイル
        B オブジェクトを作るための設計図
        C ゲームの画面そのもの
        D プログラムを動かすパソコン


   8．次の2つのファイルについて、正しい説明はどれかな？
      ・ChargeImpact.h
      ・ChargeImpact.cpp
        A hファイルには宣言、cppファイルには実際の処理を書く
        B hファイルには画像、cppファイルには音楽を保存する
        C 2つのファイルは必ず別々のクラスになる
        D 2つのファイルはまったく同じ役割


   9．次のコードの running(false) は何を意味している？
      ChargeImpact::ChargeImpact()
          : running(false)
      {}
        A ゲージが最初から動いている
        B ゲージが最初は停止している
        C ゲージの速度が0になる
        D ゲージの最大値が0になる


  10．（最終問題）
      次のコードにある :: は、どんな意味だったかな？
      ChargeImpact::ChargeImpact()
        A 足し算をする
        B クラスの中のもの・所属先を示す
        C プログラムを終了する
        D 変数を0にする

   答え
   第一問 A. 最初の状態を設定するもの だよ！
             コンストラクタは、オブジェクトを作ったときに自動で最初の準備をしてくれるものだったね！

   第二問 B. オブジェクトを作ったとき だよ！
             このコードは「ChargeImpactというオブジェクトを作ってね！」という意味だったね。

   第三門 C. クラスと同じ名前になる だよ！
             クラスの名前が ChargeImpact だから、コンストラクタの名前も ChargeImpact になるんだ！

   第四問 C. 所属しているクラスの名前 だよ！
             左側は「どのクラスに所属しているの？」を表しているんだ。

   第五問 A. コンストラクタの名前 だよ！
             左側 ChargeImpact → 所属しているクラスの名前
             右側 ChargeImpact() → コンストラクタの名前

　 第六問 B. コンストラクタがあることを知らせる だよ！
             これは「宣言（せんげん）」というよ。
             つまり、.h ファイルでは「こういうコンストラクタがありますよ！」と知らせているんだね。

   第七問 B. オブジェクトを作るための設計図 だよ！
             例えばロボットなら、
             ・　　クラス 　→ ロボットの設計図
             ・オブジェクト → 実際に作ったロボット
             という関係だったね！

   第八問 A. hファイルには宣言、cppファイルには実際の処理を書く だよ！
             例えば、

             === ChargeImpact.h ===
             ChargeImpact();
             「こういうコンストラクタがありますよ！」と知らせる。

             === ChargeImpact.cpp ===
             ChargeImpact::ChargeImpact()
             {
                 running = false;
              }

             実際に何をするのかを書く。
             この違いを覚えておこう！

   第九問 B. ゲージが最初は停止している だよ！
             
             running(false)
             running → ゲージが動いているかどうか
              false  → 動いていない

             だから、最初はゲージが停止している状態になるんだね！

   第十問 B. クラスの中のもの・所属先を示す だよ！
             ChargeImpact::ChargeImpact()
              :: は「このクラスの」という意味だったね！
             例えば、

             左側の ChargeImpact 　→ 所属しているクラス
             右側の ChargeImpact() → コンストラクタの名前

   間違えた問題　特に復習してほしい3つ
    第2問：コンストラクタが呼び出されるタイミング
    第3問：コンストラクタの名前
    第10問：:: の意味
   
   覚えること
    ・コンストラクタはいつ動く？
    ・オブジェクトを作ったとき
    ・コンストラクタの名前は？
    ・クラスと同じ名前
    ・ :: の意味は？
*/

// チャージゲージを開始する
// fastがtrueの場合は高速モード、falseの場合は通常モード
void ChargeImpact::Start(bool fast)
{
    running = true;             // ゲージを動作状態にする
    fastMode = fast;            // モードを保存する
    paused = false;

    startTime = GetNowCount();  // 現在の時間を開始時刻として記録する
    pauseStartTime = 0;

    // モードに応じてゲージの速度を設定する
    speed = fast ? 3 : 2;
}

// ゲージが動作中かどうかを取得する
bool ChargeImpact::IsRunning() const
{
    return running;
}

// 現在のゲージの値を取得する
int ChargeImpact::GetGauge() const
{
    // ゲージが停止している場合は0を返す
    if (!running)
    {
        return 0;
    }

    // ポーズ中なら停止した時刻を使う
    int currentTime = paused
        ? pauseStartTime
        : GetNowCount();

    // 開始時刻からの経過時間を計算する
    // speedを掛けることでゲージの動く速さを調整する
    int elapsed = (currentTime - startTime) * speed;

    // 2000を周期としてゲージの動きを繰り返す
    int phase = elapsed % 2000;

    // 前半1000まではゲージが増加する
    // 後半1000からはゲージが減少する
    return (phase < 1000)
        ? phase
        : 1000 - phase;
}

// 実際のゲージ値を取得して停止する
int ChargeImpact::StopGauge()
{
    // すでに停止している場合は0を返す
    if (!running)
    {
        return 0;
    }

    // ポーズ中なら停止した時刻を使う
    int currentTime = paused
        ? pauseStartTime
        : GetNowCount();

    // 現在までの経過時間を計算する
    int elapsed = (GetNowCount() - startTime) * speed;

    // ゲージの繰り返し周期を計算する
    int phase = elapsed % 2000;

    // 現在のゲージ値を計算する
    // 0から1000まで増加し、その後0まで減少する
    int gauge = (phase < 1000)
        ? phase
        : 1000 - phase;

    // ゲージの動作を停止する
    running = false;
    paused = false;

    // 停止した時点のゲージ値を返す
    return gauge;
}

// 通常氷用：ゲージの値に応じて4段階のダメージを返す
int ChargeImpact::Stop()
{
    // ゲージを停止し、その時点の値を取得する
    int gauge = StopGauge();

    // ゲージが900以上の場合、最大ダメージ100
    if (gauge >= 900)
    {
        return 100;
    }

    // ゲージが700以上の場合、ダメージ75
    if (gauge >= 700)
    {
        return 75;
    }

    // ゲージが450以上の場合、ダメージ50
    if (gauge >= 450)
    {
        return 50;
    }

    // ゲージが450未満の場合、ダメージ20
    return 20;
}

// 現在設定されているゲージの速度を取得する
int ChargeImpact::GetSpeed() const
{
    return speed;
}

// チャージを一時停止する
void ChargeImpact::Pause()
{
    if (running && !paused)
    {
        pauseStartTime = GetNowCount();
        paused = true;
    }
}

// チャージを再開する
void ChargeImpact::Resume()
{
    if (running && paused)
    {
        int pauseDuration = GetNowCount() - pauseStartTime;

        startTime += pauseDuration;
        paused = false;
        pauseStartTime = 0;
    }
}

// チャージを完全にリセットする
void ChargeImpact::Cancel()
{
    running = false;
    paused = false;

    startTime = 0;
    pauseStartTime = 0;
}

/*
処理の仕組み
このプログラムは、時間経過によってゲージが増減するチャージシステムです。
・Start()：チャージゲージを開始する。
・GetGauge()：現在のゲージの値を取得する。
・StopGauge()：現在のゲージ値を取得して停止する。
・Stop()：ゲージの値に応じてダメージを決定する。
・IsRunning()：ゲージが動作中か確認する。
・GetSpeed()：ゲージの速度を取得する。

ダメージの判定表

ゲージの値　ダメージ
900～1000     100
700～899      75
450～699      50
0～449        20

ポイント： speed = fast ? 3 : 2; によって、通常モードでは速度2、高速モードでは速度3でゲージが動く仕組みになっている
*/