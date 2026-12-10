#pragma once

class GameMenu
{
private:
    bool m_isOpen = false;
    bool m_prevEsc = false;
    bool m_prevEnter = false;

    // メニュー項目の選択番号
    int m_selectIndex = 0;

    // メニュー項目の数
    const int m_menuCount = 5;

    // 上下キーの入力状態
    bool m_prevUp = false;
    bool m_prevDown = false;


public:
    void Init();
    void Update();

    bool IsOpen() const
    {
        return m_isOpen;
    }
    // 現在選択しているメニュー番号を取得
    int GetSelectIndex() const
    {
        return m_selectIndex;
    }

};