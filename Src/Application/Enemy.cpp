#include "Enemy.h"

#include <cmath>
#include <stdexcept>

Enemy::Enemy()
    : m_AttackPower(10),
    m_SearchRange(250.0f),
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

    //敵専用の設定
    SetPosition(x, y);
    SetSize(32.0f, 48.0f);
    SetHP(50);
    SetMaxHP(50);
    SetMoveSpeed(80.0f);

    m_HasTarget = false;

    m_hasDamagePlayer = false;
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