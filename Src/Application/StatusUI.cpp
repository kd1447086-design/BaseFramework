#include "main.h"
#include "StatusUI.h"

// 初期化
void StatusUI::Init()
{
    m_selectIndex = 0;
    m_isDetailOpen = false;
    m_isCloseRequested = false;

    m_prevUp   = false;
    m_prevDown = false;
    m_prevF    = false;

    m_prevBack = false;

    // キャラクターの立ち絵を読み込む
    m_characterTextures[0].Load("texture/主人公.png");
    m_characterTextures[1].Load("texture/相棒.png");
    m_characterTextures[2].Load("texture/脳筋魔法使い.png");
    m_characterTextures[3].Load("texture/魔法使い.png");
    m_characterTextures[4].Load("texture/剣士.png");
    
    m_characterStatus[0] = { "主人公",      100,100,80, 80, 10,250,500,25,15 };
    m_characterStatus[1] = { "相棒",        80, 80, 120,120,8, 180,300,18,20 };
    m_characterStatus[2] = { "脳筋魔法使い",120,120,50, 50, 12,400,600,30,12 };
    m_characterStatus[3] = { "魔法使い",    90, 90, 150,150,9, 200,400,22,10 };
    m_characterStatus[4] = { "剣士",        110,110,60, 60, 11,300,550,28,18 };
    


}

// 更新
void StatusUI::Update()
{
    // キーの状態を取得
    bool upNow = (GetAsyncKeyState('W') & 0x8000) != 0;
    bool downNow = (GetAsyncKeyState('S') & 0x8000) != 0;
    bool fNow = (GetAsyncKeyState('F') & 0x8000) != 0;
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
        // Wキーで上のキャラクターを選択
        if (upNow && !m_prevUp)
        {
            m_selectIndex--;

            if (m_selectIndex < 0)
            {
                m_selectIndex = m_memberCount - 1;
            }
        }

        // Sキーで下のキャラクターを選択
        if (downNow && !m_prevDown)
        {
            m_selectIndex++;

            if (m_selectIndex >= m_memberCount)
            {
                m_selectIndex = 0;
            }
        }

        // Fで詳細画面を開く
        if (fNow && !m_prevF)
        {
            m_isDetailOpen = true;
        }

        // BackspaceでStatus画面を閉じる要求
        if (backNow && !m_prevBack)
        {
            m_isCloseRequested = true;
        }
    }

    // キーの状態を保存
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
        // 選択中のキャラクター番号
        int index = m_selectIndex;

        // 選択中のキャラクターの立ち絵
        SHADER.m_spriteShader.DrawTex(
            &m_characterTextures[index],
            350,
            0,
            250,
            350
        );


        // キャラクター名
        SHADER.m_spriteShader.DrawString(
            -50, 220,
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
            -50, 170,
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
            -50, 130,
            expText,
            Math::Color(1, 1, 1, 1)
        );

        // 攻撃力の表示
        char attackText[64];
        sprintf_s(attackText, "ATK : %d", m_characterStatus[index].attack);
        SHADER.m_spriteShader.DrawString(
            -50, 90, attackText, Math::Color(1, 1, 1, 1));

        // 防御力の表示
        char defenseText[64];
        sprintf_s(defenseText, "DEF : %d", m_characterStatus[index].defense);
        SHADER.m_spriteShader.DrawString(
            -50, 50, defenseText, Math::Color(1, 1, 1, 1));


        // HP・MPの見出し
        SHADER.m_spriteShader.DrawString(
            100, 150,
            "HP",
            Math::Color(0, 1, 0, 1)
        );

        SHADER.m_spriteShader.DrawString(
            300, 150,
            "MP",
            Math::Color(0, 0.5f, 1, 1)
        );


        // HP表示
        char hpText[64];
        sprintf_s(
            hpText,
            "HP : %d / %d",
            m_characterStatus[index].currentHP,
            m_characterStatus[index].maxHP


        );

        SHADER.m_spriteShader.DrawString(
            100, 100,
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
            300, 100,
            mpText,
            Math::Color(0, 0.5f, 1, 1)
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
        0, 250,
        "PARTY STATUS",
        Math::Color(1, 1, 1, 1)
    );

    // 操作説明
    SHADER.m_spriteShader.DrawString(
        -180, -250,
        "W / S : Select",
        Math::Color(1, 1, 1, 1)
    );

    SHADER.m_spriteShader.DrawString(
        250, -250,
        "F : Detail",
        Math::Color(1, 1, 1, 1)
    );

    SHADER.m_spriteShader.DrawString(
        -180, -270,
        "Backspace : Return",
        Math::Color(1, 1, 1, 1)
    );

    // HP・MPの見出し
    SHADER.m_spriteShader.DrawString(
        150, 200,
        "HP",
        Math::Color(0, 1, 0, 1)
    );

    SHADER.m_spriteShader.DrawString(
        350, 200,
        "MP",
        Math::Color(0, 0.5f, 1, 1)
    );


    // キャラクター一覧
    for (int i = 0; i < m_memberCount; i++)
    {
        int posY = 150 - i * 100;

        // 選択中のキャラクターに印を付ける
        if (m_selectIndex == i)
        {
            SHADER.m_spriteShader.DrawString(
                -80, posY,
                ">",
                Math::Color(1, 1, 0, 1)
            );
        }

        // 選択中のキャラクターの立ち絵を表示
        if (m_selectIndex == i)
        {
            SHADER.m_spriteShader.DrawTex(
                &m_characterTextures[i],
                -400,
                0,
                180,
                270
            );
        }


        // キャラクター名
        SHADER.m_spriteShader.DrawString(
            -50, posY,
            m_characterStatus[i].name,
            Math::Color(1, 1, 1, 1)
        );

        // レベル表示
        char levelText[64];
        sprintf_s(
            levelText,
            "Lv : %d",
            m_characterStatus[i].level
        );

        SHADER.m_spriteShader.DrawString(
            -50, posY - 30,
            levelText,
            Math::Color(1, 1, 0, 1)
        );

        // 経験値表示
        char expText[64];
        sprintf_s(
            expText,
            "EXP : %d / %d",
            m_characterStatus[i].exp,
            m_characterStatus[i].nextExp

        );

        SHADER.m_spriteShader.DrawString(
            -50, posY - 55,
            expText,
            Math::Color(1, 1, 1, 1)
        );


        // HP表示
        char hpText[64];
        sprintf_s(
            hpText,
            "HP : %d / %d",
            m_characterStatus[i].currentHP,
            m_characterStatus[i].maxHP
        );

        SHADER.m_spriteShader.DrawString(
            150, posY,
            hpText,
            Math::Color(0, 1, 0, 1)
        );

        // MP表示
        char mpText[64];
        sprintf_s(
            mpText,
            "MP : %d / %d",
            m_characterStatus[i].currentMP,
            m_characterStatus[i].maxMP
        );

        SHADER.m_spriteShader.DrawString(
            350, posY,
            mpText,
            Math::Color(0, 0.5f, 1, 1)
        );

    }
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