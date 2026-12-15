#pragma once

class GameOverUI
{
private:

    // メニュー項目の数
    static const int m_menuCount = 2;

    // 選択中の項目番号
    int m_selectIndex = 0;

    // 決定されたかどうか
    bool m_isDecisionRequested = false;

    // キー入力の前回状態
    bool m_prevUp = false;
    bool m_prevDown = false;
    bool m_prevF = false;

    // ゲームオーバー背景の種類
    enum class BackgroundType
    {
        Underground,    // 地下施設
        Surface         // 地上
    };

    // 現在の背景
    BackgroundType m_backgroundType = BackgroundType::Underground;


    // 背景テクスチャ
    KdTexture m_backgroundTex;

public:

    // 初期化
    void Init();

    // 更新
    void Update();

    // 描画
    void Draw();

    // 解放
    void Release();

    // 決定されたか確認
    bool IsDecisionRequested() const
    {
        return m_isDecisionRequested;
    }

    // 選択中の項目番号を取得
    int GetSelectIndex() const
    {
        return m_selectIndex;
    }

    // 決定状態をリセット
    void ResetDecisionRequest()
    {
        m_isDecisionRequested = false;
    }

};
