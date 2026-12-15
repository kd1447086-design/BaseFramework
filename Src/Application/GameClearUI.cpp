#include "main.h"
#include "GameClearUI.h"

// 初期化
void GameClearUI::Init()
{
    m_selectIndex = 0;

    m_isDecisionRequested = false;

    m_prevUp = false;
    m_prevDown = false;
    m_prevF = false;

    // 背景画像を読み込む
    m_backgroundTex.Load("texture/GameClear.png");
}

// 更新
void GameClearUI::Update()
{
    // すでに決定されていたら処理しない
    if (m_isDecisionRequested) return;

    // キー入力を取得
    bool upNow = (GetAsyncKeyState('W') & 0x8000) != 0;
    bool downNow = (GetAsyncKeyState('S') & 0x8000) != 0;
    bool fNow = (GetAsyncKeyState('F') & 0x8000) != 0;

    // Wで上の項目を選択
    if (upNow && !m_prevUp)
    {
        m_selectIndex--;
        if (m_selectIndex < 0)
        {
            m_selectIndex = m_menuCount - 1;
        }
    }

    // Sで下の項目を選択
    if (downNow && !m_prevDown)
    {
        m_selectIndex++;
        if (m_selectIndex >= m_menuCount)
        {
            m_selectIndex = 0;
        }
    }

    // Fで決定
    if (fNow && !m_prevF)
    {
        m_isDecisionRequested = true;
    }

    // 前回のキー状態を保存
    m_prevUp = upNow;
    m_prevDown = downNow;
    m_prevF = fNow;
}

// 描画
void GameClearUI::Draw()
{
    // 背景を画面いっぱいに描画
    SHADER.m_spriteShader.DrawTex(
        &m_backgroundTex,
        0, 0,
        1280, 720
    );

    // GAME CLEAR
    SHADER.m_spriteShader.DrawString(
        -150, 230,
        "GAME CLEAR",
        Math::Color(1, 1, 1, 1)
    );
    // メニュー項目
    const char* menuItems[m_menuCount] =
    {
        "RETURN TO TITLE",
        "CREDITS"
    };

    // メニューを描画
    for (int i = 0; i < m_menuCount; i++)
    {
        // 選択中かどうか
        Math::Color color = Math::Color(1, 1, 1, 1);

        if (m_selectIndex == i)
        {
            color = Math::Color(1, 1, 0, 1);
        }

        // メニューの表示位置
        int posY = -100 - (i * 50);

        // 選択カーソル
        if (m_selectIndex == i)
        {
            SHADER.m_spriteShader.DrawString(
                -250, posY,
                ">",
                color
            );
        }

        // メニュー文字
        SHADER.m_spriteShader.DrawString(
            -220, posY,
            menuItems[i],
            color
        );
    }

}

// 解放
void GameClearUI::Release()
{
    m_backgroundTex.Release();
}
