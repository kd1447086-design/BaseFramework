#pragma once

#include "DamageNumber.h"

class DamageNumberManager
{
private:

    // ダメージ数値の最大数
    static const int MAX_DAMAGE_NUM = 10;

    // ダメージ数値の配列
    DamageNumber m_damageNumbers[MAX_DAMAGE_NUM];

public:

    // ダメージ数値を追加
    void AddDamageNumber(int damage, float x, float y);

    // 更新
    void Update();

    // 描画
    void Draw();
};