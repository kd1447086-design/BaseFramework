#include "Enemy.h"
#include "Player.h"
#include "Animation.h"

#include <cmath>
#include <stdexcept>

Enemy::Enemy()
    : m_AttackPower(10),
    m_SearchRange(500.0f),
    m_AttackRange(40.0f),
    m_TargetX(0.0f),
    m_TargetY(0.0f),
    m_HasTarget(false)
{
    /*
    SetSize(32.0f, 48.0f);
    SetHP(50);
    SetMoveSpeed(80.0f);
    SetAnimation(1, 1.0f / 60.0f, true);
    */
}

void Enemy::Init(float x, float y)
{
    //プレイヤーの共通機能を初期化
    Player::Init();

    m_EnemyTexture.Load("texture/敵画像/敵２.png");

    //敵専用アニメーション
    m_EnemyAnimation.SetAnimation(8, 0.1f, true);

    //敵専用の設定
    SetPosition(x, y);
    SetSize(32.0f, 48.0f);
    SetHP(50);
    SetMaxHP(50);
    SetMoveSpeed(120.0f);

    m_HasTarget = false;

    m_hasDamagePlayer = false;

    m_EnemyAnimation.SetAnimation(8, 0.1f, true);
}

void Enemy::Draw(const Math::Vector2& cameraPos)
{
    //向きごとの画像の行番号
    int directionRow = 0;

    switch (GetDirection())
    {
    case 0: //上
        directionRow = 2;
        break;

    case 1: //下
        directionRow = 0;
        break;

    case 2: //左
        directionRow = 1;
        break;

    case 3: //右
        directionRow = 3;
        break;
    }

    //現在のアニメーションコマ
    int frame = m_EnemyAnimation.GetCurrentFrame();

    //画像の切り抜き範囲
    Math::Rectangle srcRect =
    {
        frame * m_EnemySpriteWidth,
        directionRow * m_EnemySpriteHeight,
        m_EnemySpriteWidth,
        m_EnemySpriteHeight
    };

    //画面座標
    int screenX = (int)(GetX() - cameraPos.x);
    int screenY = (int)(GetY() - cameraPos.y);

    //描画サイズ
    int drawWidth = 75;
    int drawHeight = 100;

    //ボスなら大きくする
    if (m_isBoss)
    {
        drawWidth = 150;
        drawHeight = 200;
    }

    //敵画像の描画
    SHADER.m_spriteShader.DrawTex(
        &m_EnemyTexture,
        screenX,
        screenY,
        drawWidth,
        drawHeight,
        &srcRect
    );
}

void Enemy::SetTarget(float x, float y)
{
    if (!std::isfinite(x) ||
        !std::isfinite(y))
    {
        throw std::invalid_argument(
            "Enemy: Invalid target position");
    }

    m_TargetX = x;
    m_TargetY = y;

    m_HasTarget = true;
}

void Enemy::SetAttackPower(int power)
{
    if (power < 0)
    {
        throw std::invalid_argument(
            "Enemy: Invalid attack power");
    }

    m_AttackPower = power;
}

void Enemy::SetSearchRange(float range)
{
    if (!std::isfinite(range) || range < 0.0f)
    {
        throw std::invalid_argument(
            "Enemy: Invalid search range");
    }

    m_SearchRange = range;
}

void Enemy::SetAttackRange(float range)
{
    if (!std::isfinite(range) || range < 0.0f)
    {
        throw std::invalid_argument(
            "Enemy: Invalid attack range");
    }

    m_AttackRange = range;
}

float Enemy::CalculateDistance() const
{
    float dx = m_TargetX - GetX();
    float dy = m_TargetY - GetY();

    return std::sqrt(dx * dx + dy * dy);
}

void Enemy::Update(float deltaTime)
{
    if (GetState() == CharacterState::Dead)
        return;

    m_EnemyAnimation.Update(deltaTime);

    //感電中の処理
    UpdateSlow(deltaTime);

    UpdateShock(deltaTime);

    //感電中は行動停止
    if (m_isShocked)
    {
        SetMovement(0.0f, 0.0f);
        return;
    }

    //凍結中の処理
    if (m_isFrozen)
    {
        m_FreezeTimer -= deltaTime;

        if (m_FreezeTimer <= 0.0f)
        {
            ResetFreeze();
        }
        else
        {
            SetMovement(0.0f, 0.0f);
            return;
        }
    }


    if (m_HasTarget)
    {
        float dx = m_TargetX - GetX();
        float dy = m_TargetY - GetY();

        float distance = CalculateDistance();

        // 索敵範囲内
        if (distance <= m_SearchRange)
        {
            if (distance > m_AttackRange)
            {
                // ターゲットに向かって移動
                float moveX = 0.0f;
                float moveY = 0.0f;

                if (distance > 0.0f)
                {
                    moveX = dx / distance;
                    moveY = dy / distance;
                }

                //斜め移動の速度補正
                float length = std::sqrt(moveX * moveX + moveY * moveY);
                if (length > 0.0f)
                {
                    moveX /= length;
                    moveY /= length;
                }
                SetMovement(moveX, moveY);

                //敵の重なりを避ける
                moveX += m_SeparationX * 1.5f;
                moveY += m_SeparationY * 1.5f;

                if (length > 0.0f)
                {
                    moveX /= length;
                    moveY /= length;
                }

                SetMovement(moveX, moveY);

                SetFacingRight(dx >= 0.0f);

                if (GetState() == CharacterState::Idle)
                {
                    SetState(CharacterState::Walk);
                }
            }
            else
            {
                SetMovement(0.0f, 0.0f);

                // 攻撃範囲内
                if (GetState() == CharacterState::Idle ||
                    GetState() == CharacterState::Walk)
                {
                    m_hasDamagePlayer = false;
                    StartAttack();
                }
            }
        }
        else
        {
            SetMovement(0.0f, 0.0f);
        }
    }

    UpdateCommon(deltaTime);
}

int Enemy::GetAttackPower() const
{
    return m_AttackPower;
}

float Enemy::GetSearchRange() const
{
    return m_SearchRange;
}

bool Enemy::HasDamagedPlayer()const
{
    return m_hasDamagePlayer;
}
void Enemy::SetHasDamagedPlayer(bool damaged)
{
    m_hasDamagePlayer = damaged;
}

//防御力ダウン
void Enemy::ApplyDefenseDown(float rate)
{
    if (!std::isfinite(rate) || rate < 0.0f || rate>1.0f)
    {
        throw std::invalid_argument("Enemy: Invalid Defense down rate");
    }

    //初めて防御力ダウンした時だけ元の防御力を保存
    if (!m_isDefenseDown)
    {
        m_OriginalDefense = m_DefensePower;
        m_isDefenseDown = true;
    }

    //元の防御力を基準に計算
    m_DefensePower = static_cast<int>(m_OriginalDefense * rate);
}

//防御力を元に戻す
void Enemy::ResetDefense()
{
    if (!m_isDefenseDown)
    {
        return;
    }

    m_DefensePower = m_OriginalDefense;
    m_isDefenseDown = false;
}

//現在の防御力を取得
int Enemy::GetDefensePower()const
{
    return m_DefensePower;
}

//属性を付与
void Enemy::ApplyElement(SkillElement element)
{
    m_AppliedElement = element;
}

//現在の属性を取得
SkillElement Enemy::GetAppliedElement()const
{
    return m_AppliedElement;
}

//属性を解除
void Enemy::ClearElement()
{
    m_AppliedElement = SkillElement::None;
}

namespace
{
    //constexpr int コンマp屡次に値が確定する整数定数
    //実行時の計算コストがかからなくなる
    //定数が必要な場所で使える
    //　例：テンプレート引数　static_assert など
    //chrome情報
    constexpr int ELEMENT_REACTION_DAMAGE = 20;
}

int Enemy::CheckElementReaction(SkillElement element)
{

    //火と氷の組み合わせ
    if ((m_AppliedElement == SkillElement::Fire && element == SkillElement::Ice) || (m_AppliedElement == SkillElement::Ice && element == SkillElement::Fire))
    {

        //反応後は属性を解除
        ClearElement();

        //追加ダメージ
        return ELEMENT_REACTION_DAMAGE;
    }

    //水と火の組み合わせ
    if ((m_AppliedElement == SkillElement::Water && element == SkillElement::Fire) || (m_AppliedElement == SkillElement::Fire && element == SkillElement::Water))
    {
        ClearElement();
        return ELEMENT_REACTION_DAMAGE;
    }

    return 0;
}

//鈍足を適用
void Enemy::ApplySlow(float duration)
{
    if (duration <= 0.0f)
        return;

    //初回だけ通常速度を保存
    if (!m_isSlowed)
    {
        m_OriginalMoveSpeed = GetMoveSpeed();
        m_isSlowed = true;
    }

    m_SlowTimer = duration;

    //鈍足中の移動速度を設定
    SetMoveSpeed(m_OriginalMoveSpeed * 0.5f);
}

//鈍足を解除
void Enemy::ResetSlow()
{
    if (!m_isSlowed)
        return;

    SetMoveSpeed(m_OriginalMoveSpeed);

    m_isSlowed = false;
    m_SlowTimer = 0.0f;

}

//鈍足状態を更新
void Enemy::UpdateSlow(float deltaTime)
{
    if (!m_isSlowed)
        return;

    m_SlowTimer -= deltaTime;

    if (m_SlowTimer <= 0.0f)
    {
        ResetSlow();
    }
}

//凍結を適用
void Enemy::ApplyFreeze(float duration)
{
    if (duration <= 0.0f)return;
    
    m_isFrozen = true;
    m_FreezeTimer = duration;

    //移動と攻撃を中断
    SetMovement(0.0f, 0.0f);
    SetState(CharacterState::Idle);

}

//凍結を解除
void Enemy::ResetFreeze()
{
    m_isFrozen = false;
    m_FreezeTimer = 0.0f;

    SetMovement(0.0f, 0.0f);
    SetState(CharacterState::Idle);
}

//水と氷の凍結反応を確認
bool Enemy::CheckFreezeReaction(SkillElement element, float duration)
{
    //水と氷の組み合わせ
    if ((m_AppliedElement == SkillElement::Water && element == SkillElement::Ice) || (m_AppliedElement == SkillElement::Ice && element == SkillElement::Water))
    {
        ClearElement();
        ApplyFreeze(duration);
        return true;
    }

    return false;
}
bool Enemy::CheckMuddySwampReaction(SkillElement element, float duraction)
{
    if ((m_AppliedElement == SkillElement::Water && element == SkillElement::Earth) || (m_AppliedElement == SkillElement::Earth && element == SkillElement::Water))
    {
        ClearElement();
        ApplySlow(duraction);
        return true;
    }

    return false;
}

//感電
void Enemy::ApplyShock(float duration)
{
    if (duration <= 0.0f)return;
    
    m_isShocked = true;
    m_ShockTimer = duration;

    SetMovement(0.0f, 0.0f);
    SetState(CharacterState::Idle);
}
//感電初期化
void Enemy::ResetShock()
{
    m_isShocked = false;
    m_ShockTimer = 0.0f;

    SetMovement(0.0f, 0.0f);
    SetState(CharacterState::Idle);
}

//感電タイマー更新
void Enemy::UpdateShock(float deltaTime)
{
    if (!m_isShocked)
        return;

    m_ShockTimer -= deltaTime;

    if (m_ShockTimer <= 0.0f)
    {
        ResetShock();
    }
}

//感電反応判定
bool Enemy::CheckShockReaction(SkillElement element, float duration)
{
    if ((m_AppliedElement == SkillElement::Water && element == SkillElement::Lightning) || (m_AppliedElement == SkillElement::Lightning && element == SkillElement::Water))
    {
        ClearElement();
        ApplyShock(duration);
        return true;
    }

    return false;
}
//ボス設定
void Enemy::SetBoss(bool isBoss)
{
    m_isBoss = isBoss;

    if (m_isBoss)
    {
        //ボスの基本ステータス
        SetSize(64.0f, 96.0f);
        SetDrawSize(200.0f, 200.0f);
        SetMaxHP(150);
        SetHP(150);
        SetMoveSpeed(80.0f);

        SetAttackPower(30);
        m_DefensePower = 5;
        m_OriginalDefense = 5;

        SetSearchRange(700.0f);
        SetAttackRange(60.0f);

    }
}

//ボス判定
bool Enemy::IsBoss()const
{
    return m_isBoss;
}