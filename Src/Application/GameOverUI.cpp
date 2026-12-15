#include "GameOverUI.h"

// 初期化
void GameOverUI::Init()
{
    // 選択項目を最初に戻す
    m_selectIndex = 0;

    // 決定状態をリセット
    m_isDecisionRequested = false;

    // キー入力状態をリセット
    m_prevUp = false;
    m_prevDown = false;
    m_prevF = false;

    // 背景画像を読み込む
    m_backgroundTex.Load("texture/GameOver_Background.png");
}

// 更新
void GameOverUI::Update()
{
    // すでに決定されていたら操作しない
    if (m_isDecisionRequested)
    {
        return;
    }


    // キーの状態を取得
    bool upNow = (GetAsyncKeyState('W') & 0x8000) != 0;
    bool downNow = (GetAsyncKeyState('S') & 0x8000) != 0;
    bool fNow = (GetAsyncKeyState('F') & 0x8000) != 0;

    // Wキーで上の項目を選択
    if (upNow && !m_prevUp)
    {
        m_selectIndex--;

        if (m_selectIndex < 0)
        {
            m_selectIndex = m_menuCount - 1;
        }
    }

    // Sキーで下の項目を選択
    if (downNow && !m_prevDown)
    {
        m_selectIndex++;

        if (m_selectIndex >= m_menuCount)
        {
            m_selectIndex = 0;
        }
    }

    // Fキーで決定
    if (fNow && !m_prevF)
    {
        m_isDecisionRequested = true;
    }

    // キーの状態を保存
    m_prevUp = upNow;
    m_prevDown = downNow;
    m_prevF = fNow;
}

// 描画
void GameOverUI::Draw()
{
    // 背景画像を画面全体に表示
    SHADER.m_spriteShader.DrawTex(
        &m_backgroundTex,
        0, 0,
        1280, 720
    );

    // GAME OVERの文字を表示
    SHADER.m_spriteShader.DrawString(
        -120, 180,
        "GAME OVER",
        Math::Color(1, 1, 1, 1)
    );

    // メニュー項目を表示
    if (m_selectIndex == 0)
    {
        SHADER.m_spriteShader.DrawString(
            -60, -50, "> RETRY",
            Math::Color(1, 1, 0, 1)
        );
    }
    else
    {
        SHADER.m_spriteShader.DrawString(
            -60, -50, "  RETRY",
            Math::Color(1, 1, 1, 1)
        );
    }

    if (m_selectIndex == 1)
    {
        SHADER.m_spriteShader.DrawString(
            -60, -100, "> RETURN TO TITLE",
            Math::Color(1, 1, 0, 1)
        );
    }
    else
    {
        SHADER.m_spriteShader.DrawString(
            -60, -100, "  RETURN TO TITLE",
            Math::Color(1, 1, 1, 1)
        );
    }
}

// 解放
void GameOverUI::Release()
{
    m_backgroundTex.Release();
}