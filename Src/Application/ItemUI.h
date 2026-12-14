#pragma once

class ItemUI
{
private:

    // アイテムの数
    static const int m_itemCount = 5;

    // 選択中のアイテム番号
    int m_selectIndex = 0;

    // 詳細画面を開いているか
    bool m_isDetailOpen = false;

    // Item画面を閉じるかどうか
    bool m_isCloseRequested = false;

    // アイテム名
    const char* m_itemNames[m_itemCount] =
    {
        "Potion",
        "Hi-Potion",
        "Ether",
        "Antidote",
        "Revival"
    };

    // アイテムの所持数
    int m_itemAmounts[m_itemCount] = { 5, 2, 3, 4, 1 };

    // アイテムの説明
    const char* m_itemDescriptions[m_itemCount] =
    {
        "Restores a small amount of HP.",
        "Restores a large amount of HP.",
        "Restores MP.",
        "Cures poison.",
        "Revives a fallen ally."
    };

    // キー入力の前回状態
    bool m_prevUp = false;
    bool m_prevDown = false;
    bool m_prevEnter = false;
    bool m_prevBack = false;

public:

    // 初期化
    void Init();

    // 更新
    void Update();

    // 描画
    void Draw();

    // Item画面を閉じる要求を取得
    bool IsCloseRequested() const
    {
        return m_isCloseRequested;
    }

    // 閉じる要求を解除
    void ResetCloseRequest()
    {
        m_isCloseRequested = false;
    }

    // 状態をリセット
    void Reset();
};
