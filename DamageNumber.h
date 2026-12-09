#pragma once

class DamageNumber
{
private:

    // ダメージ数値
    int m_damage = 0;

    // 表示位置
    Math::Vector2 m_pos = { 0.0f, 0.0f };

    // 経過時間
    float m_age = 0.0f;

    // 表示時間
    float m_lifetime = 1.0f;

    // 移動速度
    float m_moveSpeed = 40.0f;

    // 表示中かどうか
    bool m_active = false;

public:

    void Init(int damage, float x, float y);
    void Update();
    void Draw();

    bool IsActive() const { return m_active; }
};