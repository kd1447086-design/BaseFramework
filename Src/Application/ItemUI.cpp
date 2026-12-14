#include "Src/Application/main.h"
#include "ItemUI.h"

// 初期化
void ItemUI::Init()
{
    m_selectIndex = 0;
    m_isDetailOpen = false;
    m_isCloseRequested = false;

    m_prevUp = false;
    m_prevDown = false;
    m_prevEnter = false;
    m_prevBack = false;
}

// 更新
void ItemUI::Update()
{
    // キーの状態を取得
    bool upNow = (GetAsyncKeyState('W') & 0x8000) != 0;
    bool downNow = (GetAsyncKeyState('S') & 0x8000) != 0;
    bool enterNow = (GetAsyncKeyState(VK_RETURN) & 0x8000) != 0;
    bool backNow = (GetAsyncKeyState(VK_BACK) & 0x8000) != 0;

    // 詳細画面を開いている場合
    if (m_isDetailOpen)
    {
        // Backspaceで一覧に戻る
        if (backNow && !m_prevBack)
        {
            m_isDetailOpen = false;
        }
    }

    else
    {
        // Wキーで上のアイテムを選択
        if (upNow && !m_prevUp)
        {
            m_selectIndex--;

            if (m_selectIndex < 0)
            {
                m_selectIndex = m_itemCount - 1;
            }
        }

        // Sキーで下のアイテムを選択
        if (downNow && !m_prevDown)
        {
            m_selectIndex++;

            if (m_selectIndex >= m_itemCount)
            {
                m_selectIndex = 0;
            }
        }
        // Enterで詳細画面を開く
        if (enterNow && !m_prevEnter)
        {
            m_isDetailOpen = true;
        }

        // BackspaceでItem画面を閉じる要求
        if (backNow && !m_prevBack)
        {
            m_isCloseRequested = true;
        }

    }
    // キーの状態を保存
    m_prevUp = upNow;
    m_prevDown = downNow;
    m_prevEnter = enterNow;
    m_prevBack = backNow;


}

// 描画
void ItemUI::Draw()
{
    // 詳細画面の場合
    if (m_isDetailOpen)
    {
        int index = m_selectIndex;

        // アイテム名
        SHADER.m_spriteShader.DrawString(
            -100, 200,
            m_itemNames[index],
            Math::Color(1, 1, 1, 1)
        );

        // 所持数
        char amountText[64];
        sprintf_s(
            amountText,
            "Amount : %d",
            m_itemAmounts[index]
        );

        // アイテムの説明
        SHADER.m_spriteShader.DrawString(
            -100, 80,
            m_itemDescriptions[index],
            Math::Color(1, 1, 1, 1)
        );


        SHADER.m_spriteShader.DrawString(
            -100, 150,
            amountText,
            Math::Color(1, 1, 1, 1)
        );

        // 操作説明
        SHADER.m_spriteShader.DrawString(
            -180, -250,
            "Backspace : Return",
            Math::Color(1, 1, 1, 1)
        );

        return;
    }
    // 画面タイトル
    SHADER.m_spriteShader.DrawString(
        -100, 250,
        "ITEM LIST",
        Math::Color(1, 1, 1, 1)
    );

    // 操作説明
    SHADER.m_spriteShader.DrawString(
        -180, -250,
        "W / S : Select",
        Math::Color(1, 1, 1, 1)
    );
    // アイテム一覧
    for (int i = 0; i < m_itemCount; i++)
    {
        int posY = 150 - i * 60;

        // 選択中のアイテムに印を付ける
        if (m_selectIndex == i)
        {
            SHADER.m_spriteShader.DrawString(
                -180, posY,
                ">",
                Math::Color(1, 1, 0, 1)
            );
        }

        // アイテム名
        SHADER.m_spriteShader.DrawString(
            -130, posY,
            m_itemNames[i],
            Math::Color(1, 1, 1, 1)
        );



        // 所持数
        char amountText[64];
        sprintf_s(
            amountText,
            "x %d",
            m_itemAmounts[i]
        );

        SHADER.m_spriteShader.DrawString(
            200, posY,
            amountText,
            Math::Color(1, 1, 1, 1)
        );
    }


    SHADER.m_spriteShader.DrawString(
        100, -250,
        "Enter : Detail",
        Math::Color(1, 1, 1, 1)
    );

    SHADER.m_spriteShader.DrawString(
        -180, -290,
        "Backspace : Return",
        Math::Color(1, 1, 1, 1)
    );

}

// 状態をリセット
void ItemUI::Reset()
{
    m_selectIndex = 0;
    m_isDetailOpen = false;
    m_isCloseRequested = false;

    m_prevUp = false;
    m_prevDown = false;
    m_prevEnter = false;
    m_prevBack = false;
}

