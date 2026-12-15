#pragma once

// キャラクターのステータス情報
struct CharacterStatus
{
    const char* name = "";

    int maxHP = 100;
    int currentHP = 100;

    int maxMP = 80;
    int currentMP = 80;

    int level = 1;
    int exp = 0;
    int nextExp = 100;

    int attack = 10;
    int defense = 10;
};


class StatusUI
{
private:
    // パーティーメンバーの人数
    static const int m_memberCount = 5;

    // キャラクターの立ち絵
    KdTexture m_characterTextures[m_memberCount];

    // 選択中のキャラクター番号
    int m_selectIndex = 0;
    // 詳細画面を開いているか
    bool m_isDetailOpen = false;
    // Status画面を閉じるかどうか
    bool m_isCloseRequested = false;


    // 現在パーティに参加している人数
    int m_activeMemberCount = 1;


    // キャラクターごとのステータス情報
    CharacterStatus m_characterStatus[m_memberCount] =
    {
        { "主人公", 100, 100, 80, 80, 10, 250, 500, 25, 15 },
        { "相棒", 80, 80, 120, 120, 8, 180, 300, 18, 20 },
        { "脳筋魔法使い", 120, 120, 50, 50, 12, 400, 600, 30, 12 },
        { "魔法使い", 100, 100, 100, 100, 10, 0, 500, 20, 15 },
        { "剣士", 150, 150, 60, 60, 10, 0, 500, 28, 18 }
    };

    // キー入力の前回状態
    bool m_prevUp = false;
    bool m_prevDown = false;
    bool m_prevF = false;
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
