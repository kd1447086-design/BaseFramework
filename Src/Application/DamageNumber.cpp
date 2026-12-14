#include"Src/Application/main.h"
#include "DamageNumber.h"

// 初期化
void DamageNumber::Init(int damage, float x, float y)
{
    // ダメージ数値を設定
    m_damage = damage;

    // 表示位置を設定
    m_pos.x = x;
    m_pos.y = y;

    // 経過時間をリセット
    m_age = 0.0f;

    // 表示状態にする
    m_active = true;
}

// 更新
void DamageNumber::Update()
{
    // 表示されていない場合は何もしない
    if (m_active == false)
    {
        return;
    }

    // 経過時間を加算
    m_age += 1.0f / 60.0f;

    // 上方向に移動
    m_pos.y += m_moveSpeed / 60.0f;

    // 表示時間を過ぎたら消す
    if (m_age >= m_lifetime)
    {
        m_active = false;
    }

}
// 描画
void DamageNumber::Draw()
{
    // 表示されていない場合は何もしない
    if (m_active == false)
    {
        return;
    }

    // ダメージ数値を文字列に変換
    std::string damageText = std::to_string(m_damage);

    // 文字を描画
    SHADER.m_spriteShader.DrawString(
        (int)m_pos.x,
        (int)m_pos.y,
        damageText.c_str(),
        Math::Color(1.0f, 1.0f, 1.0f, 1.0f)
    );
}
