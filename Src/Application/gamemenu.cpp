
#include "main.h"
#include "GameMenu.h"

// 初期化
void GameMenu::Init()
{
    m_isOpen = false;
    m_prevMenuKey = false;
    m_prevEnter = false;
    m_prevUp = false;
    m_prevDown = false;
    m_selectIndex = 0;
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
    }

    m_prevMenuKey = menuKeyNow;

    // 上下キーの状態を取得
    bool upNow = (GetAsyncKeyState('W') & 0x8000) != 0;
    bool downNow = (GetAsyncKeyState('S') & 0x8000) != 0;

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

    // キーの状態を保存
    m_prevEnter = enterNow;
    m_prevUp = upNow;
    m_prevDown = downNow;
}

// メニュー画面の描画
void GameMenu::Draw()
{
    // メニューが閉じている場合は描画しない
    if (!m_isOpen) return;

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
        int posY = 160 - i * 65;

        SHADER.m_spriteShader.DrawString(
            -60,
            posY + 20,
            menuNames[i],
            Math::Color(1.0f, 1.0f, 1.0f, 1.0f)
        );
    }
}

