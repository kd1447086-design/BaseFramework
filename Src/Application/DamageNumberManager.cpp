#include"Src/Application/main.h"
#include "DamageNumberManager.h"

// ダメージ数値を追加
void DamageNumberManager::AddDamageNumber(int damage, float x, float y)
{
    // 空いている場所を探す
    for (int i = 0; i < MAX_DAMAGE_NUM; i++)
    {
        // 使用されていない場所を見つけたら
        if (m_damageNumbers[i].IsActive() == false)
        {
            // ダメージ数値を初期化
            m_damageNumbers[i].Init(damage, x, y);

            // 登録できたので終了
            return;
        }
    }
}

// 更新
void DamageNumberManager::Update()
{
    for (int i = 0; i < MAX_DAMAGE_NUM; i++)
    {
        m_damageNumbers[i].Update();
    }
}

// 描画
void DamageNumberManager::Draw()
{
    for (int i = 0; i < MAX_DAMAGE_NUM; i++)
    {
        m_damageNumbers[i].Draw();
    }
}