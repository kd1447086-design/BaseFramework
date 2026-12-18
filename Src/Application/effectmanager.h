#pragma once

#include "Effect.h"
#include "ParticleEffect.h"

class EffectManager
{
private:
    Effect m_slashEffect;
    Effect m_dashWind;
    Effect m_dashEnergy;
    Effect m_dashDust;
    // 回復エフェクト
    Effect m_recovery;

    //通常攻撃パーティクル
    //通常攻撃コンボ用パーティクル
    ParticleEffect m_normaAttackEffect;
    ParticleEffect m_normaAttackEffect2;
    ParticleEffect m_normaAttackEffect3;

public:
    void Init();
    void Release();
    void Update();
    void Draw();

    void PlaySlash(float x, float y);
    void PlayDashStart(float x, float y);
    void PlayDashEnd(float x, float y);

    //ダッシュ中の砂埃
    void PlayDashDust(float x, float y);
    void StopDashDust();

    // 回復エフェクト再生
    void PlayRecovery(float x, float y);

    //通常攻撃パーティクル発生
    void PlayNomalAttack(float x, float y);
    void PlayNomalAttack(float x, float y, bool flip);
    //左右反転・回転角度指定
    void PlayNomalAttack(float x, float y, bool flip, float angle);
    //コンボ段階指定の通常攻撃パーティクル
    void PlayNomalAttack(float x, float y, bool flip, float angle, int comboStep);

};
