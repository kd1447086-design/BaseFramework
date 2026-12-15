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

class DamageNumberManager
{
public:
    //ダメージ数値を追加
    void AddDamageNumber(int damage, float x, float y);

    //更新
    void Update();

    //描画
    void Draw();

private:
    //管理するダメージ数値の最大数
    static const int MAX_DAMAGE_NUM = 50;

    //ダメージ数値の配列
    DamageNumber m_damageNumbers[MAX_DAMAGE_NUM];


};