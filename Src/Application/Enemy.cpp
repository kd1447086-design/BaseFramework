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
    //ƒvƒŒƒCƒ„[‚Ì‹¤’Ê‹@”\‚ğ‰Šú‰»
    Player::Init();

    //“Gê—p‚Ìİ’è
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

        // õ“G”ÍˆÍ“à
        if (distance <= m_SearchRange)
        {
            if (distance > m_AttackRange)
            {
                // ƒ^[ƒQƒbƒg‚ÉŒü‚©‚Á‚ÄˆÚ“®
                float moveX = 0.0f;
                float moveY = 0.0f;

                if (distance > 0.0f)
                {
                    moveX = dx / distance;
                    moveY = dy / distance;
                }

                //Î‚ßˆÚ“®‚Ì‘¬“x•â³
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

                // UŒ‚”ÍˆÍ“à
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

//–hŒä—Íƒ_ƒEƒ“
void Enemy::ApplyDefenseDown(float rate)
{
    if (!std::isfinite(rate) || rate < 0.0f || rate>1.0f)
    {
        throw std::invalid_argument("Enemy: Invalid Defense down rate");
    }

    //‰‚ß‚Ä–hŒä—Íƒ_ƒEƒ“‚µ‚½‚¾‚¯Œ³‚Ì–hŒä—Í‚ğ•Û‘¶
    if (!m_isDefenseDown)
    {
        m_OriginalDefense = m_DefensePower;
        m_isDefenseDown = true;
    }

    //Œ³‚Ì–hŒä—Í‚ğŠî€‚ÉŒvZ
    m_DefensePower = static_cast<int>(m_OriginalDefense * rate);
}

//–hŒä—Í‚ğŒ³‚É–ß‚·
void Enemy::ResetDefense()
{
    if (!m_isDefenseDown)
    {
        return;
    }

    m_DefensePower = m_OriginalDefense;
    m_isDefenseDown = false;
}

//Œ»İ‚Ì–hŒä—Í‚ğæ“¾
int Enemy::GetDefensePower()const
{
    return m_DefensePower;
}