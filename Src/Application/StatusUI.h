#pragma once

class StatusUI
{
private:

    // 選択中のキャラクター番号
    int m_selectIndex = 0;
    // 詳細画面を開いているか
    bool m_isDetailOpen = false;
    // Status画面を閉じるかどうか
    bool m_isCloseRequested = false;



    // パーティーメンバーの人数
    static const int m_memberCount = 3;

    // キャラクター名
    const char* m_memberNames[m_memberCount] =
    {
        "Character 1",
        "Character 2",
        "Character 3"
    };

    // キャラクターの立ち絵
    KdTexture m_characterTextures[5];


    // 最大HP
    int m_maxHP[m_memberCount] = { 100, 80, 120 };

    // 現在HP
    int m_currentHP[m_memberCount] = { 100, 80, 120 };

    // 最大MP
    int m_maxMP[m_memberCount] = { 80, 120, 50 };

    // 現在MP
    int m_currentMP[m_memberCount] = { 80, 120, 50 };

    // キャラクターのレベル
    int m_level[m_memberCount] = { 10, 8, 12 };

    // 現在の経験値
    int m_exp[m_memberCount] = { 250, 180, 400 };

    // 次のレベルまでに必要な経験値
    int m_nextExp[m_memberCount] = { 500, 300, 600 };

    // 攻撃力
    int m_attack[m_memberCount] = { 25, 18, 30 };

    // 防御力
    int m_defense[m_memberCount] = { 15, 20, 12 };



    // キー入力の前回状態
    bool m_prevUp = false;
    bool m_prevDown = false;
    bool m_prevEnter = false;
    // Backspaceキーの前回状態
    bool m_prevBack = false;

public:

    // 初期化
    void Init();

    // 更新
    void Update();

    // 描画
    void Draw();

    // テクスチャの解放
    void Release();


    // 選択中のキャラクター番号を取得
    int GetSelectIndex() const
    {
        return m_selectIndex;
    }

    // 詳細画面を開いているか取得
    bool IsDetailOpen() const
    {
        return m_isDetailOpen;
    }

    // Status画面を閉じる要求を取得
    bool IsCloseRequested() const
    {
        return m_isCloseRequested;
    }

    // 閉じる要求を解除
    void ResetCloseRequest()
    {
        m_isCloseRequested = false;
    }

    void Reset();


};
