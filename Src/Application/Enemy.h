#pragma once
#include"Player.h"

class Enemy : public Player
{
private:

    int m_AttackPower;

    //所属しているマップID
    int m_mapID = -1;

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
    
    //凍結反応
    bool m_isFrozen = false;

    //凍結の残り時間
    float m_FreezeTimer = 0.0f;

    //ボスかどうか
    bool m_isBoss = false;
    
    //敵専用テクスチャ
    KdTexture m_EnemyTexture;

    //敵画像の1コマのサイズ
    int m_EnemySpriteWidth = 192;
    int m_EnemySpriteHeight = 256;

    //敵専用アニメーション
    Animation m_EnemyAnimation;

    //敵同士の重なり防止
    float m_SeparationX = 0.0f;
    float m_SeparationY = 0.0f;


    //　private↑
public:

    Enemy();

    void Init(float x, float y);

    void Update(float deltaTime);

    //所属マップ設定
    void SetMapID(int mapID)
    {
        m_mapID = mapID;
    }

    //所属マップ取得
    int GetMapID() const
    {
        return m_mapID;
    }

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

    //凍結を適用
    void ApplyFreeze(float duration);
    
    //凍結を解除
    void ResetFreeze();

    //感電状態
    bool m_isShocked = false;

    //残りの感電時間
    float m_ShockTimer = 0.0f;

    //感電を適用
    void ApplyShock(float duration);

    //感電を解除
    void ResetShock();

    //感電タイマー更新
    void UpdateShock(float deltaTime);

    //水と雷の感電反応を確認
    bool CheckShockReaction(SkillElement element, float duration);

    //水と氷の凍結反応を確認
    bool CheckFreezeReaction(SkillElement element, float duration);

    //土と水の泥沼反応
    bool CheckMuddySwampReaction(SkillElement element, float duraction);

    //ボス設定
    void SetBoss(bool isBoss);

    //ボス判定
    bool IsBoss()const;

    //敵の描画
    void Draw(const Math::Vector2& cameraPos);

    //敵の描画
    void SetSeparationDirection(float x, float y)
    {
        m_SeparationX = x;
        m_SeparationY = y;
    }

    //　public↑
};