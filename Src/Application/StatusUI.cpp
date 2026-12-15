#include "main.h"
#include "StatusUI.h"

// 初期化
void StatusUI::Init()
{
    m_selectIndex = 0;
    m_isDetailOpen = false;
    m_isCloseRequested = false;

    m_prevUp = false;
    m_prevDown = false;
    m_prevF = false;
    m_prevBack = false;

    // キャラクターの立ち絵を読み込む
    m_characterTextures[0].Load("texture/主人公.png");
    m_characterTextures[1].Load("texture/相棒.png");
    m_characterTextures[2].Load("texture/脳筋魔法使い.png");
    m_characterTextures[3].Load("texture/魔法使い.png");
    m_characterTextures[4].Load("texture/剣士.png");

}

// 更新
void StatusUI::Update()
{
    bool upNow = (GetAsyncKeyState('W') & 0x0001) != 0;
    bool downNow = (GetAsyncKeyState('S') & 0x0001) != 0;
    bool fNow = (GetAsyncKeyState('F') & 0x0001) != 0;
    bool backNow = (GetAsyncKeyState(VK_BACK) & 0x0001) != 0;

    // 詳細画面
    if (m_isDetailOpen)
    {
        // Backspaceで一覧に戻る
        if (backNow && !m_prevBack)
        {
            m_isDetailOpen = false;
        }
    }
    // 一覧画面
    else
    {
        // 上のキャラクターを選択
        if (upNow && !m_prevUp)
        {
            m_selectIndex--;

            if (m_selectIndex < 0)
                m_selectIndex = m_activeMemberCount - 1;

        }

        // 下のキャラクターを選択
        if (downNow && !m_prevDown)
        {
            m_selectIndex++;

            if (m_selectIndex >= m_activeMemberCount)
                m_selectIndex = 0;

        }

        // Fキーで詳細画面を開く
        if (fNow && !m_prevF)
        {
            m_isDetailOpen = true;
        }

        // Backspaceでメニューに戻る
        if (backNow && !m_prevBack)
        {
            m_isCloseRequested = true;
        }
    }

    // 前回のキー状態を保存
    m_prevUp = upNow;
    m_prevDown = downNow;
    m_prevF = fNow;
    m_prevBack = backNow;
}

// 描画
void StatusUI::Draw()
{
    // 詳細画面の場合
    if (m_isDetailOpen)
    {
        // 詳細画面用の背景パネル
        Math::Color panelColor(0.0f, 0.0f, 0.0f, 0.75f);

        SHADER.m_spriteShader.DrawBox(
            0, 0,
            650, 340,
            &panelColor
        );

        // 選択中のキャラクター番号
        int index = m_selectIndex;

        // 選択中のキャラクターの立ち絵
        SHADER.m_spriteShader.DrawTex(
            &m_characterTextures[index],
            -350,
            0,
            300,
            420
        );


        // ステータス詳細の見出し
        SHADER.m_spriteShader.DrawString(
            50, 270,
            "STATUS DETAIL",
            Math::Color(1, 1, 0, 1)
        );


        // キャラクター名
        SHADER.m_spriteShader.DrawString(
            50, 220,
            m_characterStatus[index].name,
            Math::Color(1, 1, 1, 1)
        );

        // レベル表示
        char levelText[64];
        sprintf_s(
            levelText,
            "LEVEL : %d",
            m_characterStatus[index].level

        );

        SHADER.m_spriteShader.DrawString(
            50, 170,
            levelText,
            Math::Color(1, 1, 0, 1)
        );

        // 経験値表示
        char expText[64];
        sprintf_s(
            expText,
            "EXP : %d / %d",
            m_characterStatus[index].exp,
            m_characterStatus[index].nextExp

        );

        SHADER.m_spriteShader.DrawString(
            50, 130,
            expText,
            Math::Color(1, 1, 1, 1)
        );

        // 攻撃力の表示
        char attackText[64];
        sprintf_s(attackText, "ATK : %d", m_characterStatus[index].attack);
        SHADER.m_spriteShader.DrawString(
            50, 70, attackText, Math::Color(1, 1, 1, 1));

        // 防御力の表示
        char defenseText[64];
        sprintf_s(defenseText, "DEF : %d", m_characterStatus[index].defense);
        SHADER.m_spriteShader.DrawString(
            50, 30, defenseText, Math::Color(1, 1, 1, 1));


        // HP表示
        char hpText[64];

        sprintf_s(
            hpText,
            "HP : %d / %d",
            m_characterStatus[index].currentHP,
            m_characterStatus[index].maxHP
        );

        SHADER.m_spriteShader.DrawString(
            50, -20,
            hpText,
            Math::Color(0, 1, 0, 1)
        );

        // MP表示
        char mpText[64];

        sprintf_s(
            mpText,
            "MP : %d / %d",
            m_characterStatus[index].currentMP,
            m_characterStatus[index].maxMP
        );

        SHADER.m_spriteShader.DrawString(
            50, -60,
            mpText,
            Math::Color(0, 0.5f, 1, 1)
        );


        // 操作説明
        SHADER.m_spriteShader.DrawString(
            -180, -250,
            "Backspace : Back"
            ,
            Math::Color(1, 1, 1, 1)
        );

        return;
    }

    // 一覧画面用の背景パネル
    Math::Color listPanelColor(0.0f, 0.0f, 0.0f, 0.75f);

    SHADER.m_spriteShader.DrawBox(
        0, 0,
        400, 300,
        &listPanelColor
    );


    // 画面タイトル
    SHADER.m_spriteShader.DrawString(
        0, 200,
        "PARTY STATUS",
        Math::Color(1, 1, 1, 1)
    );

    // パーティメンバー一覧
    for (int i = 0; i < m_activeMemberCount; i++)
    {
        int posY = 100 - i * 60;

        // 選択中のキャラクターにマークを表示
        if (m_selectIndex == i)
        {
            SHADER.m_spriteShader.DrawString(
                -100, posY,
                ">",
                Math::Color(1, 1, 0, 1)
            );
        }

        // キャラクター名
        SHADER.m_spriteShader.DrawString(
            -50, posY,
            m_characterStatus[i].name,
            Math::Color(1, 1, 1, 1)
        );
    }


    // 詳細画面への案内
    SHADER.m_spriteShader.DrawString(
        -50, 0,
        "F : Detail",
        Math::Color(1, 1, 0, 1)
    );

    // 戻る操作
    SHADER.m_spriteShader.DrawString(
        -50, -250,
        "Backspace : Return",
        Math::Color(1, 1, 1, 1)
    );

}

// テクスチャの解放
void StatusUI::Release()
{
    for (int i = 0; i < m_memberCount; i++)
    {
        m_characterTextures[i].Release();
    }
}


// Status画面の状態をリセット
void StatusUI::Reset()
{
    m_selectIndex = 0;
    m_isDetailOpen = false;
    m_isCloseRequested = false;

    m_prevUp = false;
    m_prevDown = false;
    m_prevF = false;
    m_prevBack = false;
}


