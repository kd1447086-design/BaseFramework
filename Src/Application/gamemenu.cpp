#include "main.h"
#include "GameMenu.h"
#include "ItemUI.h"

// 初期化
void GameMenu::Init()
{
    m_isOpen = false;
    m_prevMenuKey = false;
    m_prevF = false;
    m_prevUp = false;
    m_prevDown = false;
    m_selectIndex = 0;
    m_pageIndex = -1;

    m_statusUI.Init();
    m_itemUI.Init();
    m_questUI.Init();



}

// 更新
void GameMenu::Update()
{
    // Tabキーの状態を取得
    bool menuKeyNow = (GetAsyncKeyState(VK_TAB) & 0x8000) != 0;

    // Tabキーを押した瞬間だけ開閉
    if (menuKeyNow && !m_prevMenuKey)
    {
        m_isOpen = !m_isOpen;

        // メニューを閉じたらメインメニューに戻す
        if (!m_isOpen)
        {
            m_pageIndex = -1;
            m_statusUI.Reset();
            m_itemUI.Reset();
            m_questUI.Reset();

        }
    }


    m_prevMenuKey = menuKeyNow;

    // 上下キーの状態を取得
    bool upNow = (GetAsyncKeyState('W') & 0x8000) != 0;
    bool downNow = (GetAsyncKeyState('S') & 0x8000) != 0;

    // Status画面を開いている場合
    if (m_isOpen && m_pageIndex == 0)
    {
        m_statusUI.Update();

        // Status画面から戻る要求があった場合
        if (m_statusUI.IsCloseRequested())
        {
            m_pageIndex = -1;
            m_statusUI.ResetCloseRequest();
            m_prevF = false;

        }

        m_prevUp = upNow;
        m_prevDown = downNow;
        m_prevF = (GetAsyncKeyState('F') & 0x0001) != 0;

        return;
    }

    // アイテム画面の更新
    if (m_isOpen && m_pageIndex == 1)
    {
        m_itemUI.Update();

        if (m_itemUI.IsCloseRequested())
        {
            m_pageIndex = -1;
            m_itemUI.ResetCloseRequest();
            m_prevF = false;
        }

        m_prevUp = (GetAsyncKeyState('W') & 0x8000) != 0;
        m_prevDown = (GetAsyncKeyState('S') & 0x8000) != 0;

        m_prevF = (GetAsyncKeyState('F') & 0x0001) != 0;


        return;
    }

    // クエスト画面の更新
    if (m_isOpen && m_pageIndex == 3)
    {
        m_questUI.Update();

        // クエスト画面から戻る要求があった場合
        if (m_questUI.IsCloseRequested())
        {
            m_pageIndex = -1;
            m_questUI.ResetCloseRequest();
            m_prevF = false;
        }

        m_prevUp = (GetAsyncKeyState('W') & 0x8000) != 0;
        m_prevDown = (GetAsyncKeyState('S') & 0x8000) != 0;
        m_prevF = (GetAsyncKeyState('F') & 0x8000) != 0;

        return;
    }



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

    // Fキーの状態を取得
    bool fNow = (GetAsyncKeyState('F') & 0x0001) != 0;

    // Fキーを押した瞬間だけ反応
    if (m_isOpen && fNow && !m_prevF)
    {
        // 選択中の項目を画面番号に設定
        if (m_selectIndex >= 0 && m_selectIndex <= 3)
        {
            m_pageIndex = m_selectIndex;

            if (m_pageIndex == 0)
            {
                m_statusUI.Reset();
            }

            if (m_pageIndex == 1)
            {
                m_itemUI.Reset();
            }


        }

        // 「Back to Game」が選択されていたらメニューを閉じる
        else if (m_selectIndex == 4)
        {
            m_isOpen = false;
            m_pageIndex = -1;
            m_statusUI.Reset();
            m_itemUI.Reset();
            m_questUI.Reset();

        }
    }


    // キーの状態を保存
    m_prevF = fNow;
    m_prevUp = upNow;
    m_prevDown = downNow;
}

// メニュー画面の描画
void GameMenu::Draw()
{
    // メニューが閉じている場合は描画しない
    if (!m_isOpen) return;

    // 別のページを開いている場合
    if (m_pageIndex != -1)
    {

        if (m_pageIndex == 0)
        {
            m_statusUI.Draw();
            return;
        }

        if (m_pageIndex == 1)
        {
            m_itemUI.Draw();
            return;
        }

        // Quest画面
        if (m_pageIndex == 3)
        {
            m_questUI.Draw();
            return;
        }



        Math::Color pageColor(0.05f, 0.05f, 0.08f, 0.95f);

        // ページの背景
        SHADER.m_spriteShader.DrawBox(
            0, 0, 400, 300, &pageColor
        );

        // ページ名
        const char* pageNames[4] =
        {
            "Status",
            "Item",
            "Skill",
            "Quest"
        };

        SHADER.m_spriteShader.DrawString(
            -100,
            200,
            pageNames[m_pageIndex],
            Math::Color(1, 1, 1, 1)
        );

        return;
    }


    // メニュー背景の色
    Math::Color bgColor(0.05f, 0.05f, 0.08f, 0.9f);

    // メニュー背景を描画
    SHADER.m_spriteShader.DrawBox(
        0,
        0,
        250,
        300,
        &bgColor
    );

    // メニュー項目の背景を描画
    for (int i = 0; i < m_menuCount; i++)
    {
        // 通常時の色
        Math::Color itemColor(0.15f, 0.15f, 0.2f, 1.0f);

        // 選択中の項目だけ色を変更
        if (m_selectIndex == i)
        {
            itemColor = Math::Color(0.3f, 0.4f, 0.7f, 1.0f);
        }

        // 項目の表示位置
        int posY = 160 - i * 65;

        // 項目の背景を描画
        SHADER.m_spriteShader.DrawBox(
            0,
            posY,
            180,
            25,
            &itemColor
        );
    }

    // メニュー項目の文字
    const char* menuNames[m_menuCount] =
    {
        "Status",
        "Item",
        "Skill",
        "Quest",
        "Back to Game"
    };

    // 文字を描画
    for (int i = 0; i < m_menuCount; i++)
    {
        int posY = 220 - i * 65;

        SHADER.m_spriteShader.DrawString(
            -60,
            posY - 40,
            menuNames[i],
            Math::Color(1.0f, 1.0f, 1.0f, 1.0f)
        );
    }
}


// リソースの解放
void GameMenu::Release()
{
    m_statusUI.Release();
    m_questUI.Release();

}

