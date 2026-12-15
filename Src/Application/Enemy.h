#pragma once
#include"Player.h"

class Enemy : public Player
{
private:

    int m_AttackPower;

    float m_SearchRange;
    float m_AttackRange;

    // ターゲットの座標
    float m_TargetX;
    float m_TargetY;

    // ターゲットが存在するか
    bool m_HasTarget;

    float CalculateDistance() const;

    //現在の攻撃でダメージを与えたか
    bool m_hasDamagePlayer = false;

    //敵の防御力
    int m_DefensePower = 5;

    //防御力ダウン前の防御力（元の防御力）
    int m_OriginalDefense = 5;

    //防御力ダウン中か
    bool m_isDefenseDown = false;

    //現在付与されている属性
    SkillElement m_AppliedElement = SkillElement::None;

    //鈍足状態
    bool m_isSlowed = false;

    //鈍足の残り時間
    float m_SlowTimer = 0.0f;

    //鈍足中の移動速度
    float m_SlowMoveSpeed = 40.0f;

    //鈍足前の移動速度
    float m_OriginalMoveSpeed = 80.0f;
    

public:

    Enemy();

    void Init(float x, float y);

    void Update(float deltaTime);

    // AIのターゲット設定
    void SetTarget(float x, float y);

    // 固有パラメータ設定
    void SetAttackPower(int power);
    void SetSearchRange(float range);
    void SetAttackRange(float range);

    // 情報取得
    int GetAttackPower() const;

    float GetSearchRange() const;

    //攻撃済みか確認
    bool HasDamagedPlayer()const;

    //ダメージを与えたことを記録（敵が連撃しないように）
    void SetHasDamagedPlayer(bool damaged);

    //防御力ダウン適用
    void ApplyDefenseDown(float rate);

    //防御力復元
    void ResetDefense();

    int GetDefensePower()const;

    //属性を付与
    void ApplyElement(SkillElement element);

    //現在の属性を取得
    SkillElement GetAppliedElement()const;

    //属性を解除
    void ClearElement();

    //元素反応の判定と追加ダメージ
    int CheckElementReaction(SkillElement element);

    //鈍足を適用
    void ApplySlow(float duration);

    //鈍足を解除
    void ResetSlow();

    //鈍足状態を更新
    void UpdateSlow(float deltaTime);

};