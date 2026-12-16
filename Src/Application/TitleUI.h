#pragma once
#include <Windows.h>


class TitleUI
{
private:
    // メニュー項目数
    static const int m_menuCount = 3;

    // タイトル背景画像
    KdTexture m_backgroundTex;


    // 選択中の項目
    int m_selectIndex = 0;

    // 決定されたか
    bool m_isDecisionRequested = false;

    // 前回のキー入力状態
    bool m_prevUp = false;
    bool m_prevDown = false;
    bool m_prevF = false;

    // マウス位置
    POINT m_mousePos = { 0, 0 };
    // 前回のマウス位置
    POINT m_prevMousePos = { 0, 0 };


    // マウスの前回のクリック状態
    bool m_prevMouseClick = false;

    // マウスの現在のクリック状態
    bool m_mouseClick = false;

    // マウスがメニュー項目上にあるか
    bool m_isMouseOnMenu = false;

    bool m_ignoreInput = false;

public:
    void Init();
    void Update();
    void Draw();
    void Release();

    // 決定されたか取得
    bool IsDecisionRequested() const
    {
        return m_isDecisionRequested;
    }

    // 選択項目を取得
    int GetSelectIndex() const
    {
        return m_selectIndex;
    }

    // 決定状態をリセット
    void ResetDecisionRequest()
    {
        m_isDecisionRequested = false;
    }
};
