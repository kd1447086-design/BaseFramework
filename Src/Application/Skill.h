#pragma once

class SkillUI
{
private:
    // スキルの数
    static const int m_skillCount = 5;

    // 選択中のスキル番号
    int m_selectIndex = 0;

    // 詳細画面を開いているか
    bool m_isDetailOpen = false;

    // Skill画面を閉じる要求
    bool m_isCloseRequested = false;
};
