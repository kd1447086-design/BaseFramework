
#pragma once

// アイテムの情報
struct ItemData
{
    const char* name = "";
    int amount = 0;
    const char* description = "";
};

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

    // アイテムごとの情報
    ItemData m_items[m_itemCount] =
    {
        { "Potion", 5, "Restores a small amount of HP." },
        { "Hi-Potion", 2, "Restores a large amount of HP." },
        { "Ether", 3, "Restores MP." },
        { "Antidote", 4, "Cures poison." },
        { "Revival", 1, "Revives a fallen ally." }
    };


    // キー入力の前回状態
    bool m_prevUp = false;
    bool m_prevDown = false;
    bool m_prevF = false;
    bool m_prevBack = false;

public:

    // 初期化
    void Init();

    //解放
    void Release();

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
