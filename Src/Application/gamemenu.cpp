#include"Src/Application/main.h"
#include "GameMenu.h"

// 初期化
void GameMenu::Init()
{
    m_isOpen = false;
    m_prevEsc = false;

}

// 更新
void GameMenu::Update()
{
    // Escキーの状態を取得
    bool escNow = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;

    // Escキーを押した瞬間だけ開閉
    if (escNow && !m_prevEsc)
    {
        m_isOpen = !m_isOpen;
    }

    m_prevEsc = escNow;

    // 上下キーの状態を取得
    bool upNow = (GetAsyncKeyState(VK_UP) & 0x8000) != 0;
    bool downNow = (GetAsyncKeyState(VK_DOWN) & 0x8000) != 0;

    // メニューが開いているときだけ選択を変更
    if (m_isOpen)
    {
        // 上キー
        if (upNow && !m_prevUp)
        {
            m_selectIndex--;

            if (m_selectIndex < 0)
            {
                m_selectIndex = m_menuCount - 1;
            }
        }

        // 下キー
        if (downNow && !m_prevDown)
        {
            m_selectIndex++;

            if (m_selectIndex >= m_menuCount)
            {
                m_selectIndex = 0;
            }
        }
    }

    // Enterキーの状態を取得
    bool enterNow = (GetAsyncKeyState(VK_RETURN) & 0x8000) != 0;

    // Enterキーを押した瞬間だけ反応
    if (m_isOpen && enterNow && !m_prevEnter)
    {
        // 「Back to Game」が選択されていたらメニューを閉じる
        if (m_selectIndex == 4)
        {
            m_isOpen = false;
        }
    }

    // Enterキーの状態を保存
    m_prevEnter = enterNow;


    // キーの状態を保存
    m_prevUp = upNow;
    m_prevDown = downNow;
}
