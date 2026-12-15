#pragma once

//キャラクターステータス情報
struct CharacterStatus
{
    const char* name;

    int maxHP;
    int currentHP;

    int maxMP;
    int currentMP;

    int level;
    int exp;
    int nextExp;

    int attack;
    int defense;

};

class StatusUI
{
private:

    // 選択中のキャラクター番号
    int m_selectIndex = 0;
    // 詳細画面を開いているか
    bool m_isDetailOpen = false;
    // Status画面を閉じるかどうか
    bool m_isCloseRequested = false;

    //パーティメンバーの人数
    static const int m_memberCount = 5;

    //キャラのステータス
    CharacterStatus m_characterStatus[m_memberCount];

    // キャラクターの立ち絵
    KdTexture m_characterTextures[5];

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
