#pragma once

#include <vector>
#include <string>

// クエスト情報
struct QuestData
{
    std::string name;
    std::string description;
    std::string objective;
    bool isCompleted = false;
};

class QuestUI
{
private:
    // クエスト一覧
    std::vector<QuestData> m_quests;

    // 選択中のクエスト
    int m_selectIndex = 0;

    // 詳細画面を開いているか
    bool m_isDetailOpen = false;

    // メニューを閉じる要求
    bool m_isCloseRequested = false;

    // キー入力の前回状態
    bool m_prevUp = false;
    bool m_prevDown = false;
    bool m_prevF = false;
    bool m_prevBack = false;

public:
    void Init();
    void Update();
    void Draw();
    void Release();
    void Reset()
    {
        m_selectIndex = 0;
        m_isDetailOpen = false;
        m_isCloseRequested = false;

        m_prevUp = false;
        m_prevDown = false;
        m_prevF = false;
        m_prevBack = false;
    }

    bool IsCloseRequested() const
    {
        return m_isCloseRequested;
    }

    void ResetCloseRequest()
    {
        m_isCloseRequested = false;
    }
};
