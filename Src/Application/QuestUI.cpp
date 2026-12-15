#include "main.h"
#include "QuestUI.h"

// 初期化
void QuestUI::Init()
{
    m_selectIndex = 0;
    m_isDetailOpen = false;
    m_isCloseRequested = false;

    m_prevUp = false;
    m_prevDown = false;
    m_prevF = false;
    m_prevBack = false;

    // クエスト一覧を初期化
    m_quests.clear();

    // デモ版のメインクエスト
    QuestData quest;

    quest.name = "地下施設からの脱出";
    quest.description = "閉鎖された地下施設から脱出し、\n地上を目指す。";
    quest.objective = "施設の出口を探す";
    quest.isCompleted = false;

    m_quests.push_back(quest);
}
// 更新
void QuestUI::Update()
{
    // 上下キーの状態を取得
    bool upNow = (GetAsyncKeyState('W') & 0x8000) != 0;
    bool downNow = (GetAsyncKeyState('S') & 0x8000) != 0;

    // Fキーの状態を取得
    bool fNow = (GetAsyncKeyState('F') & 0x0001) != 0;

    // Backspaceキーの状態を取得
    bool backNow = (GetAsyncKeyState(VK_BACK) & 0x8000) != 0;

    if (m_selectIndex < 0 || m_selectIndex >= (int)m_quests.size())
    {
        return;
    }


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
        // クエストが存在する場合
        if (!m_quests.empty())
        {
            // 上キー
            if (upNow && !m_prevUp)
            {
                m_selectIndex--;
                if (m_selectIndex < 0)
                {
                    m_selectIndex = (int)m_quests.size() - 1;
                }
            }

            // 下キー
            if (downNow && !m_prevDown)
            {
                m_selectIndex++;
                if (m_selectIndex >= (int)m_quests.size())
                {
                    m_selectIndex = 0;
                }
            }

            // Fキーで詳細画面を開く
            if (fNow && !m_prevF)
            {
                m_isDetailOpen = true;
            }
        }

        // BackspaceでQuestUIを閉じる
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
void QuestUI::Draw()
{
    // 背景
    Math::Color bgColor(0.05f, 0.05f, 0.08f, 0.95f);

    SHADER.m_spriteShader.DrawBox(
        0, 0, 500, 300, &bgColor
    );

    // タイトル
    SHADER.m_spriteShader.DrawString(
        -200, 230, "QUEST",
        Math::Color(1, 1, 1, 1)
    );

    // クエストが存在しない場合
    if (m_quests.empty())
    {
        SHADER.m_spriteShader.DrawString(
            -150, 100, "No Quest",
            Math::Color(1, 1, 1, 1)
        );
        return;
    }

    // 詳細画面
    if (m_isDetailOpen)
    {
        const QuestData& quest = m_quests[m_selectIndex];

        SHADER.m_spriteShader.DrawString(
            -200, 150, quest.name.c_str(),
            Math::Color(1, 1, 1, 1)
        );

        SHADER.m_spriteShader.DrawString(
            -200, 70, quest.description.c_str(),
            Math::Color(1, 1, 1, 1)
        );

        SHADER.m_spriteShader.DrawString(
            -200, -30, "Current Objective:",
            Math::Color(1, 1, 1, 1)
        );

        SHADER.m_spriteShader.DrawString(
            -200, -90, quest.objective.c_str(),
            Math::Color(1, 1, 1, 1)
        );

        const char* status = quest.isCompleted
            ? "COMPLETED" : "IN PROGRESS";

        SHADER.m_spriteShader.DrawString(
            -200, -170, status,
            Math::Color(1, 1, 1, 1)
        );

        return;
    }

    // クエスト一覧
    for (int i = 0; i < (int)m_quests.size(); i++)
    {
        Math::Color itemColor(0.15f, 0.15f, 0.2f, 1.0f);

        // 選択中のクエスト
        if (m_selectIndex == i)
        {
            itemColor = Math::Color(0.3f, 0.4f, 0.7f, 1.0f);
        }

        int posY = 120 - i * 70;

        SHADER.m_spriteShader.DrawBox(
            0, posY, 400, 25, &itemColor
        );

        SHADER.m_spriteShader.DrawString(
            -170, posY + 20,
            m_quests[i].name.c_str(),
            Math::Color(1, 1, 1, 1)
        );
    }
}

// リソースの解放
void QuestUI::Release()
{
    // クエスト情報を解放
    m_quests.clear();
}
