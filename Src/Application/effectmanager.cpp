#include "main.h"
#include "EffectManager.h"

void EffectManager::Init()
{
    m_slashEffect.Init("Texture/プレイヤー攻撃画像/通常攻撃１段階.png", 0.3f, 128.0f);
    m_dashWind.Init("Texture/ダッシュ.png", 0.3f, 128.0f);
    m_dashEnergy.Init("Texture/ダッシュ2.png", 0.3f, 128.0f);
    m_dashDust.Init("Texture/ダッシュ3.png", 0.3f, 128.0f);
    m_dashDust.InitAnimation(4, 128, 128, 0.08f);
    
    // 回復エフェクト
    m_recovery.Init("Texture/回復.png", 1.0f, 128.0f);
    //通常攻撃パーティクル初期化
    m_normaAttackEffect.Init(Math::Vector2(0.0f, 0.0f), SLASH);
    m_normaAttackEffect2.Init(Math::Vector2(0.0f, 0.0f), SLASH_2);
    m_normaAttackEffect3.Init(Math::Vector2(0.0f, 0.0f), SLASH_3);
}

void EffectManager::Release()
{
    m_slashEffect.Release();
    m_dashWind.Release();
    m_dashEnergy.Release();
    m_dashDust.Release();
    m_recovery.Release();
    m_normaAttackEffect.Release();
    m_normaAttackEffect2.Release();
    m_normaAttackEffect3.Release();
}

void EffectManager::Update()
{
    m_slashEffect.Update();
    m_dashWind.Update();
    m_dashEnergy.Update();
    m_dashDust.Update();
    m_recovery.Update();
    m_normaAttackEffect.Update();
    m_normaAttackEffect2.Update();
    m_normaAttackEffect3.Update();
}

void EffectManager::Draw()
{
    m_slashEffect.Draw();
    m_dashWind.Draw();
    m_dashEnergy.Draw();
    m_dashDust.Draw();
    m_recovery.Draw();

    m_normaAttackEffect.Draw();
    m_normaAttackEffect2.Draw();
    m_normaAttackEffect3.Draw();
}

void EffectManager::PlaySlash(float x, float y)
{
    m_slashEffect.Play(x, y);
}

void EffectManager::PlayDashStart(float x, float y)
{
    m_dashWind.Play(x, y);
}

void EffectManager::PlayDashEnd(float x, float y)
{
    m_dashEnergy.Play(x, y);
}

// 回復エフェクト再生
void EffectManager::PlayRecovery(float x, float y)
{
    m_recovery.Play(x, y);
}

//================================
//通常攻撃パーティクル再生
//================================
void EffectManager::PlayNomalAttack(float x, float y, bool flip)
{
    PlayNomalAttack(x, y, flip, 0.0f);
}

//左右反転・回転角度指定
void EffectManager::PlayNomalAttack(float x, float y, bool flip, float angle)
{
    m_normaAttackEffect.SetFlip(flip);
    m_normaAttackEffect.SetPos(Math::Vector2(x, y));

    //先に再生
    m_normaAttackEffect.Play();

    //再生後に角度を設定
    m_normaAttackEffect.SetAngle(angle);
}
//================================
//コンボ段階指定の通常攻撃パーティクル再生
//================================
void EffectManager::PlayNomalAttack(
    float x,
    float y,
    bool flip,
    float angle,
    int comboStep)
{
    ParticleEffect* effect = nullptr;

    switch (comboStep)
    {
    case 1:
        effect = &m_normaAttackEffect;
        break;

    case 2:
        effect = &m_normaAttackEffect2;
        break;

    case 3:
        effect = &m_normaAttackEffect3;
        break;

    default:
        effect = &m_normaAttackEffect;
        break;
    }

    effect->SetFlip(flip);
    effect->SetPos(Math::Vector2(x, y));
    effect->Play();
    effect->SetAngle(angle);
}

void EffectManager::PlayDashDust(float x, float y)
{
    //初回だけ再生開始
    if (!m_dashDust.IsActive())
    {
        m_dashDust.Play(x, y, true);
    }
    else
    {
        //再生中は位置だけ更新
        m_dashDust.SetPos(x, y);
    }
}
void EffectManager::StopDashDust()
{
    m_dashDust.Stop();
}