#pragma once
#include "StatusUI.h"
#include "ItemUI.h"
#include "QuestUI.h"


class GameMenu
{
private:
    // メニューの開閉状態
    bool m_isOpen = false;

    // キー入力の前回状態
    bool m_prevMenuKey = false;
    bool m_prevF = false;
    bool m_prevUp = false;
    bool m_prevDown = false;

    // メニュー項目の選択番号
    int m_selectIndex = 0;
    // 現在表示している画面番号
    int m_pageIndex = -1;


    // メニュー項目の数
    static const int m_menuCount = 5;

    // ステータス画面
    StatusUI m_statusUI;
    // アイテム画面
    ItemUI m_itemUI;
    // クエスト画面
    QuestUI m_questUI;



public:
    void Init();
    void Update();
    void Draw();

    // リソースの解放
    void Release();


    // メニューが開いているか取得
    bool IsOpen() const
    {
        return m_isOpen;
    }

    // 現在選択しているメニュー番号を取得
    int GetSelectIndex() const
    {
        return m_selectIndex;
    }
    // 現在の画面番号を取得
    int GetPageIndex() const
    {
        return m_pageIndex;
    }

};
