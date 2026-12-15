#pragma once
#pragma once

class GameClearUI
{
private:
    // メニュー項目の数
    static const int m_menuCount = 2;

    // 現在選択している項目
    int m_selectIndex = 0;

    // 決定されたか
    bool m_isDecisionRequested = false;

    // キー入力の前回状態
    bool m_prevUp = false;
    bool m_prevDown = false;
    bool m_prevF = false;

    // 背景テクスチャ
    KdTexture m_backgroundTex;

public:
    void Init();
    void Update();
    void Draw();
    void Release();

    bool IsDecisionRequested() const
    {
        return m_isDecisionRequested;
    }

    int GetSelectIndex() const
    {
        return m_selectIndex;
    }

    void ResetDecisionRequest()
    {
        m_isDecisionRequested = false;
    }
};
