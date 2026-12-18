#include "main.h"
#include "Player.h"
#include "CharacterData.h"
#include "SkillData.h"
#include "Enemy.h"

#include <stdexcept>
#include <cmath>
#include <Windows.h>

// -------------------------
// 初期化
// -------------------------

void Player::Init(CharacterID id)
{
	m_characterID = id;

	CharacterData data = GetCharacterData(id);

	// プレイヤー画像
	m_texture.Load("texture/プレイヤー画像.png");

	// 初期位置
	m_pos = { 0.0f, 0.0f };

	// サイズ
	m_Width = 32.0f;
	m_Height = 48.0f;

	// 移動速度
	m_MoveSpeed = 300.0f;

	// HP
	m_MaxHP = data.maxHP;
	m_HP = m_MaxHP;

	//MP
	m_MaxMP = data.maxMP;
	m_MP = m_MaxMP;

	//攻撃力・防御力
	m_Attack = data.attack;
	m_Defense = data.defense;

	// 向き
	m_direction = Direction::Down;
	m_FacingRight = true;

	// 状態
	m_State = CharacterState::Idle;
	m_Invincible = false;

	// 移動
	m_MoveX = 0.0f;
	m_MoveY = 0.0f;
	m_isMoving = false;

	// 移動アニメーション
	m_animFrame = 0;
	m_animTime = 0.0f;

	// 戦闘アニメーション
	m_Animation.SetAnimation(
		1, 1.0f / 60.0f, true);

	// 攻撃対象
	m_HitTargets.clear();

	// 当たり判定
	m_BodyHitBox.SetActive(true);
	m_AttackHitBox.SetActive(false);

	UpdateHitBox();

	//防御・パリィ初期化
	m_isDefending = false;
	m_isParrying = false;

	m_DefenseDamageRate = 0.5f;

	m_parryTimer = 0.0f;
	m_parryDuration = 2.0f;

	m_parryCooldown = 2.0f;
	m_parryCooldownTimer = 0.0f;

	m_DefenseHitBox.SetActive(false);
	m_ParryHitBox.SetActive(false);

	//スキル初期化
	m_LearnedSkill.clear();

	m_EquippedSkill1 = SkillID::None;
	m_EquippedSkill2 = SkillID::None;

	//std::vector<SkillID>initialSkills = GetInitialSkills(id);

	std::vector<SkillID> initialSkills =
	{
		SkillID::Heal,
		SkillID::AreaHeal,
		SkillID::Fire,
		SkillID::FireBlast,
		SkillID::Water,
		SkillID::WaterBlast,
		SkillID::Ice,
		SkillID::IceBlast,
		SkillID::Earth,
		SkillID::EarthBlast,
		SkillID::Thunder,
		SkillID::ThunderBlast,
		SkillID::AttackUp,
		SkillID::DefenseDown
	};

	for (int i = 0; i < initialSkills.size(); i++)
	{
		LearnSkill(initialSkills[i]);

		//最初の2種類のスキルをを自動装備
		if (i == 0)
		{
			EquipSkill(1, initialSkills[i]);
		}
		else if (i == 1)
		{
			EquipSkill(2, initialSkills[i]);
		}

	}

}

void Player::SetPos(const Math::Vector2& pos)
{
	SetPosition(pos.x, pos.y);
}

// -------------------------
// 座標管理
// -------------------------

void Player::SetPosition(float x, float y)
{
	if (!std::isfinite(x) || !std::isfinite(y))
	{
		throw std::invalid_argument(
			"Player: Invalid position");
	}

	m_pos.x = x;
	m_pos.y = y;

	UpdateHitBox();
}

float Player::GetX() const
{
	return m_pos.x;
}

float Player::GetY() const
{
	return m_pos.y;
}

// 足元の当たり判定
Math::Rectangle Player::GetHitBox() const
{
	return
	{
		(long)(m_pos.x - m_hitWidth / 2),
		(long)(m_pos.y - m_hitHeight / 2),
		(long)m_hitWidth,
		(long)m_hitHeight
	};
}

//移動範囲制限
void Player::SetMoveBounds(float left, float right, float bottom, float top)
{
	m_moveLeft = left;
	m_moveRight = right;
	m_moveBottom = bottom;
	m_moveTop = top;
}

// -------------------------
// 基本情報
// -------------------------

void Player::SetSize(float width, float height)
{
	if (!std::isfinite(width) ||
		!std::isfinite(height) ||
		width <= 0.0f ||
		height <= 0.0f)
	{
		throw std::invalid_argument(
			"Player: Invalid size");
	}

	m_Width = width;
	m_Height = height;

	UpdateHitBox();
}

void Player::SetMoveSpeed(float speed)
{
	if (!std::isfinite(speed) || speed < 0.0f)
	{
		throw std::invalid_argument(
			"Player: Invalid move speed");
	}

	m_MoveSpeed = speed;
}

float Player::GetWidth() const
{
	return m_Width;
}

float Player::GetHeight() const
{
	return m_Height;
}

float Player::GetMoveSpeed() const
{
	return m_MoveSpeed;
}

// -------------------------
// HP管理
// -------------------------

void Player::SetHP(int hp)
{
	if (hp < 0 || hp > m_MaxHP)
	{
		throw std::invalid_argument(
			"Player: HP is out of range");
	}

	m_HP = hp;

	if (m_HP == 0)
	{
		m_State = CharacterState::Dead;
		m_AttackHitBox.SetActive(false);
	}
}

void Player::SetMaxHP(int hp)
{
	if (hp <= 0 || m_HP > hp)
	{
		throw std::invalid_argument(
			"Player: Invalid MaxHP");
	}

	m_MaxHP = hp;
}

int Player::GetHP() const
{
	return m_HP;
}

int Player::GetMaxHP() const
{
	return m_MaxHP;
}

// --------------------
// MP管理
// --------------------
void Player::SetMP(int mp)
{
	if (mp<0 || mp>m_MaxMP)
	{
		throw std::invalid_argument("Player: MP is out of range");
	}
	m_MP = mp;
}
void Player::SetMaxMP(int mp)
{
	if (mp <= 0)
	{
		throw std::invalid_argument("Player: Invalid MaxMP");
	}
	m_MaxMP = mp;

	if (m_MP > m_MaxMP)
	{
		m_MP = m_MaxMP;
	}
}

bool Player::ConsumeMP(int amount)
{
	if (amount < 0)
	{
		throw std::invalid_argument("Player: Invalid MP cost");
	}

	//MPが足りなければ失敗
	if (m_MP < amount)
	{
		return false;
	}

	//MP消費
	m_MP -= amount;

	return true;
}

int Player::GetAttack() const
{
	return m_Attack;
}
int Player::GetDefense() const
{
	return m_Defense;
}

// -------------------------
// スキル習得
// -------------------------

void Player::LearnSkill(SkillID skill)
{
	if (skill == SkillID::None)
	{
		return;
	}
	//既に習得済みなら追加しない
	if (HasSkill(skill))
	{
		return;
	}

	m_LearnedSkill.push_back(skill);

}

//スキルを習得済みか確認
bool Player::HasSkill(SkillID skill)const
{
	for (const auto& learnedSkill : m_LearnedSkill)
	{
		if (learnedSkill == skill)
		{
			return true;
		}
	}

	return false;
}

// 習得済みスキルの数を取得
int Player::GetLearnedSkillCount() const
{
	return static_cast<int>(m_LearnedSkill.size());
}

// 習得済みスキルを取得
SkillID Player::GetLearnedSkill(int index) const
{
	if (index < 0 || index >= m_LearnedSkill.size())
	{
		return SkillID::None;
	}

	return m_LearnedSkill[index];
}

bool Player::ChangeEquippedSkill(int slot, SkillID skill)
{
	// スロット番号チェック
	if (slot != 1 && slot != 2)return false;

	// 習得していないスキルは変更できない
	if (!HasSkill(skill))return false;

	// 選択した枠に既に装備されている場合
	if (GetEquippedSkill(slot) == skill)
	{
		return false;
	}

	// MPが40未満なら変更できない
	if (m_MP < 40)return false;

	// 反対側の枠に同じスキルがある場合は交換
	if (slot == 1 && m_EquippedSkill2 == skill)
	{
		ConsumeMP(40);

		SkillID temp = m_EquippedSkill1;
		m_EquippedSkill1 = m_EquippedSkill2;
		m_EquippedSkill2 = temp;

		return true;
	}

	if (slot == 2 && m_EquippedSkill1 == skill)
	{
		ConsumeMP(40);

		SkillID temp = m_EquippedSkill1;
		m_EquippedSkill1 = m_EquippedSkill2;
		m_EquippedSkill2 = temp;

		return true;
	}

	// 通常のスキル変更
	ConsumeMP(40);

	if (slot == 1)
	{
		m_EquippedSkill1 = skill;
	}
	else
	{
		m_EquippedSkill2 = skill;
	}

	return true;
}
//スキル装備
bool Player::EquipSkill(int slot, SkillID skill)
{
	if (slot != 1 && slot != 2)
	{
		return false;
	}
	//未収得スキルは装備できない
	if (skill != SkillID::None && !HasSkill(skill))
	{
		return false;
	}

	//同じスキルを2枠に装備させない
	if (skill != SkillID::None && GetEquippedSkill(slot == 1 ? 2 : 1) == skill)
	{
		return false;
	}

	if (slot == 1)
	{
		m_EquippedSkill1 = skill;
	}
	else
	{
		m_EquippedSkill2 = skill;
	}

	return true;
}

//装備スキル取得
SkillID Player::GetEquippedSkill(int slot)const
{
	switch (slot)
	{
	case 1:
		return m_EquippedSkill1;

	case 2:
		return m_EquippedSkill2;
		
	default:
		return SkillID::None;
	}
}

// -------------------------
// スキル発動
// -------------------------

bool Player::UseSkill(int slot)
{
	//戦闘不能なら使用できない
	if (m_State == CharacterState::Dead)
	{
		return false;
	}
	//装備スキルを取得
	SkillID skill = GetEquippedSkill(slot);

	if (skill == SkillID::None)
	{
		return false;
	}

	//スキル情報を取得
	SkillData data = GetSkillData(skill);

	//MPが足りなければ使用できない
	if (m_MP < data.mpCost)
	{
		return false;
	}

	//MP消費
	if (!ConsumeMP(data.mpCost))
	{
		return false;
	}

	//スキル処理を追加する場所 ----------------------------------------
	switch (skill)
	{
	case SkillID::None:
	{
		break;
	}
	case SkillID::Heal:
	{
		int healAmount = static_cast<int>(m_MaxHP * 0.3f);
		Heal(healAmount);

		break;
	}
	case SkillID::AreaHeal:
	{
		m_AreaHealRequested = true;

		break;
	}
	case SkillID::Fire:
	{
		m_ProjectileRequested = true;
		m_ProjectileSkillID = skill;

		//発射方向
		switch (m_direction)
		{
		case Direction::Up:
			m_ProjectileDirection = { 0.0f, 1.0f };
			break;

		case Direction::Down:
			m_ProjectileDirection = { 0.0f, -1.0f };
			break;

		case Direction::Left:
			m_ProjectileDirection = { -1.0f, 0.0f };
			break;

		case Direction::Right:
			m_ProjectileDirection = { 1.0f, 0.0f };
			break;
		}

		//攻撃力と属性
		m_ProjectileDamage = static_cast<int>(m_Attack * data.powerRate);
		m_ProjectileElement = data.element;

		m_ProjectileSize = 16.0f;
		m_ProjectileLifeTime = 3.0f;
		m_ProjectilePiercing = false;

		break;
	}
	case SkillID::FireBlast:
	{
		m_ProjectileRequested = true;
		m_ProjectileSkillID = skill;

		m_ProjectileDirection = { 0.0f,0.0f };

		switch (m_direction)
		{
			case Player::Direction::Up:
			{
				m_ProjectileDirection = { 0.0f,1.0f };

				break;
			}
			case Player::Direction::Down:
			{
				m_ProjectileDirection = { 0.0f,-1.0f };

				break;
			}
			case Player::Direction::Left:
			{
				m_ProjectileDirection = { -1.0f,0.0f };

				break;
			}
			case Player::Direction::Right:
			{
				m_ProjectileDirection = { 1.0f,0.0f };

				break;
			}
				break;
		}

		m_ProjectileDamage = static_cast<int>(m_Attack* data.powerRate);
		m_ProjectileElement = data.element;

		m_ProjectileSize = 40.0f;
		m_ProjectileLifeTime = 5.0f;
		m_ProjectilePiercing = true;

		break;
	}
	case SkillID::Ice:
	{
		m_ProjectileRequested = true;
		m_ProjectileSkillID = skill;

		//発射方向
		switch (m_direction)
		{
		case Direction::Up:
			m_ProjectileDirection = { 0.0f, 1.0f };
			break;

		case Direction::Down:
			m_ProjectileDirection = { 0.0f, -1.0f };
			break;

		case Direction::Left:
			m_ProjectileDirection = { -1.0f, 0.0f };
			break;

		case Direction::Right:
			m_ProjectileDirection = { 1.0f, 0.0f };
			break;
		}

		//攻撃力と属性
		m_ProjectileDamage = static_cast<int>(m_Attack * data.powerRate);
		m_ProjectileElement = data.element;

		m_ProjectileSize = 16.0f;
		m_ProjectileLifeTime = 3.0f;
		m_ProjectilePiercing = false;

		break;
	}
	case SkillID::IceBlast:
	{
		m_ProjectileRequested = true;
		m_ProjectileSkillID = skill;

		switch (m_direction)
		{
			case Player::Direction::Up:
			{
				m_ProjectileDirection = { 0.0f,1.0f };

				break;
			}
			case Player::Direction::Down:
			{
				m_ProjectileDirection = { 0.0f,-1.0f };

				break;
			}
			case Player::Direction::Left:
			{
				m_ProjectileDirection = { -1.0f,0.0f };

				break;
			}
			case Player::Direction::Right:
			{
				m_ProjectileDirection = { 1.0f,0.0f };

				break;
			}
			default:
				break;
		}

		m_ProjectileDamage = static_cast<int>(m_Attack * data.powerRate);
		m_ProjectileElement = data.element;

		m_ProjectileSize = 40.0f;
		m_ProjectileLifeTime = 5.0f;
		m_ProjectilePiercing = true;

		break;
	
	}
	case SkillID::Thunder:
	case SkillID::ThunderBlast:
	{
		m_ProjectileRequested = true;
		m_ProjectileSkillID = skill;

		//発射方向
		switch (m_direction)
		{
		case Player::Direction::Up:
			m_ProjectileDirection = { 0.0f,1.0f };
			break;
		
		case Player::Direction::Down:
			m_ProjectileDirection = { 0.0f,-1.0f };
			break;
		
		case Player::Direction::Left:
			m_ProjectileDirection = { -1.0f,0.0f };

			break;
		
		case Player::Direction::Right:
			m_ProjectileDirection = { 1.0f,0.0f };

			break;
		
		}
		//攻撃力と属性
		m_ProjectileDamage = static_cast<int>(m_Attack * data.powerRate);
		m_ProjectileElement = data.element;

		//弾の設定
		if (skill == SkillID::Thunder)
		{
			m_ProjectileSize = 16.0f;
			m_ProjectileLifeTime = 3.0f;
			m_ProjectilePiercing = false;
		}
		else
		{
			m_ProjectileSize = 40.0f;
			m_ProjectileLifeTime = 5.0f;
			m_ProjectilePiercing = true;
		}

		break;
	}
	case SkillID::Water:
	{
		m_AllEnemyAttackRequested = true;
		m_AllEnemyAttackSkillID = skill;
		m_AllEnemyAttackRange = 250.0f;
		m_ProjectileDamage = static_cast<int>(m_Attack * data.powerRate);
		m_ProjectileElement = data.element;

		break;

	}
	case SkillID::WaterBlast:
	{
		m_AllEnemyAttackRequested = true;
		m_AllEnemyAttackSkillID = skill;
		m_AllEnemyAttackRange = 450.0f;
		m_ProjectileDamage = static_cast<int>(m_Attack * data.powerRate);
		m_ProjectileElement = data.element;

		break;

	}
	case SkillID::Earth:
	case SkillID::EarthBlast:
	{
		//攻撃要求
		m_EarthAttackRequested = true;

		m_EarthAttackDamage = static_cast<int>(m_Attack * data.powerRate);
		m_EarthAttackElement = data.element;

		//前方攻撃の範囲
		if (skill == SkillID::Earth)
		{
			m_EarthAttackRange = 250.0f;
		}
		else
		{
			m_EarthAttackRange = 400.0f;
		}

		break;
	}
	case SkillID::AttackUp:
	{
		break;
	}
	case SkillID::DefenseDown:
	{
		m_DefenseDownRequested = true;
		m_DefenseDownDuration = data.duration;

		break;
	}
	default:
		break;
	
	}



	return true;

}

//スキル関連 ----------------------------------------------------------
void Player::Heal(int amount)
{
	if (amount <= 0)return;
	
	if (m_State == CharacterState::Dead)return;
	
	m_HP += amount;

	//MaxHPをオーバーしないように
	if (m_HP > m_MaxHP)
	{
		m_HP = m_MaxHP;
	}

}

//防御力ダウン要求の取得
bool Player::ConsumeDefenseDownRequest(float& duration)
{
	if (!m_DefenseDownRequested)
	{
		return false;
	}

	m_DefenseDownRequested = false;

	//持続時間をSceneに渡す
	duration = m_DefenseDownDuration;

	return true;
}

// -------------------------
// ダメージ処理
// -------------------------

void Player::TakeDamage(int damage)
{
	if (damage < 0)
	{
		throw std::invalid_argument(
			"Player: Invalid damage");
	}

	if (m_Invincible ||
		m_State == CharacterState::Dead)
	{
		return;
	}

	//防御中ならダメージ軽減
	if (m_isDefending)
	{
		damage = static_cast<int>(damage * m_DefenseDamageRate);
	}

	m_HP -= damage;

	if (m_HP < 0)
	{
		m_HP = 0;
	}

	if (m_HP == 0)
	{
		m_State = CharacterState::Dead;

		m_AttackHitBox.SetActive(false);

		m_Invincible = false;

		return;
	}

	// 被弾状態
	m_State = CharacterState::Damage;

	m_AttackHitBox.SetActive(false);

	m_Invincible = true;

	SetAnimation(30, 1.0f / 60.0f, false);

	AddAnimationEvent(
		20, AnimationEventType::InvincibleOff);
}

// -------------------------
// 向き・状態
// -------------------------

void Player::SetFacingRight(bool right)
{
	m_FacingRight = right;

	m_direction = right
		? Direction::Right
		: Direction::Left;
}

bool Player::IsFacingRight() const
{
	return m_FacingRight;
}

bool Player::IsInvincible() const
{
	return m_Invincible;
}

void Player::SetState(CharacterState state)
{
	m_State = state;
}

CharacterState Player::GetState() const
{
	return m_State;
}

int Player::GetDirection()const
{
	return static_cast<int>(m_direction);
}

// -------------------------
// コンボ攻撃開始
// -------------------------

void Player::BeginAttackComboStep()
{
	m_State = CharacterState::Attack;

	//移動硬直開始
	m_MoveLockTimer = m_AttackMoveLockDuraction;

	//攻撃判定をリセット
	m_AttackHitBox.SetActive(false);

	//攻撃対象をリセット
	m_HitTargets.clear();

	//次の攻撃入力を一旦閉じる
	m_attackComboInputOpen = false;

	//攻撃アニメーション
	SetAnimation(60, 1.0f / 60.0f, false);

	AddAnimationEvent(
		15, AnimationEventType::AttackOn);

	AddAnimationEvent(
		30, AnimationEventType::AttackOff);
}

// -------------------------
// 攻撃
// -------------------------

void Player::StartAttack()
{
	//死亡・被弾・回避中は攻撃できない
	if (m_State == CharacterState::Dead ||
		m_State == CharacterState::Damage ||
		m_State == CharacterState::Dodge)
	{
		return;
	}

	//攻撃中なら次の段階を予約
	if (m_State == CharacterState::Attack)
	{
		if (m_attackComboInputOpen &&
			m_attackComboStep < 3)
		{
			m_attackComboQueued = true;
		}

		return;
	}

	//ダッシュを解除
	if (m_isDashing)
	{
		m_isDashing = false;
		m_MoveSpeed = 300.0f;
		m_DashLocked = true;
	}

	//1段目から開始
	m_attackComboStep = 1;
	m_attackComboQueued = false;

	BeginAttackComboStep();
}

// -------------------------
// 回避
// -------------------------

void Player::StartDodge()
{
	if (m_State == CharacterState::Dead ||
		m_State == CharacterState::Damage ||
		m_State == CharacterState::Dodge ||
		m_State == CharacterState::Attack)
	{
		return;
	}

	m_State = CharacterState::Dodge;

	m_AttackHitBox.SetActive(false);

	SetAnimation(30, 1.0f / 60.0f, false);

	AddAnimationEvent(
		5, AnimationEventType::InvincibleOn);

	AddAnimationEvent(
		20, AnimationEventType::InvincibleOff);
}

// -------------------------
// 攻撃対象管理
// -------------------------

bool Player::CanHitTarget(int targetID) const
{
	return m_HitTargets.find(targetID)
		== m_HitTargets.end();
}

void Player::RegisterHitTarget(int targetID)
{
	m_HitTargets.insert(targetID);
}

// -------------------------
// アニメーション
// -------------------------

void Player::SetAnimation(
	int totalFrame,
	float interval,
	bool loop)
{
	m_Animation.SetAnimation(
		totalFrame, interval, loop);
}

void Player::AddAnimationEvent(
	int frame,
	AnimationEventType type)
{
	m_Animation.AddEvent(frame, type);
}

int Player::GetAnimationFrame() const
{
	return m_Animation.GetCurrentFrame();
}

bool Player::IsAnimationFinished() const
{
	return m_Animation.IsFinished();
}

// -------------------------
// アニメーションイベント
// -------------------------

void Player::ProcessAnimationEvents(
	const std::vector<AnimationEvent>& events)
{
	for (const auto& event : events)
	{
		switch (event.type)
		{
		case AnimationEventType::AttackOn:

			m_AttackHitBox.SetActive(true);

			break;

		case AnimationEventType::AttackOff:

			m_AttackHitBox.SetActive(false);

			break;

		case AnimationEventType::InvincibleOn:

			m_Invincible = true;

			break;

		case AnimationEventType::InvincibleOff:

			m_Invincible = false;

			break;

		case AnimationEventType::AnimationEnd:

			m_AttackHitBox.SetActive(false);

			m_Invincible = false;

			//次の攻撃が予約されていて、3段目未満なら続行
			if (m_State == CharacterState::Attack &&
				m_attackComboQueued &&
				m_attackComboStep < 3)
			{
				m_attackComboStep++;

				m_attackComboQueued = false;

				BeginAttackComboStep();
			}
			else
			{
				//コンボ終了
				if (m_State != CharacterState::Dead)
				{
					m_State = CharacterState::Idle;
				}

				m_attackComboStep = 0;
				m_attackComboQueued = false;
				m_attackComboInputOpen = false;
			}

			break;
		}
	}
}

// -------------------------
// 移動量設定
// -------------------------

void Player::SetMovement(float x, float y)
{
	if (!std::isfinite(x) || !std::isfinite(y))
	{
		throw std::invalid_argument(
			"Player: Invalid movement");
	}

	m_MoveX = x;
	m_MoveY = y;
}

// -------------------------
// 当たり判定更新
// -------------------------

void Player::UpdateHitBox()
{
	// 本体判定
	m_BodyHitBox.Set(
		m_pos.x - m_Width / 2.0f,
		m_pos.y - m_Height / 2.0f,
		m_Width,
		m_Height);

	// 攻撃判定
	const float attackWidth = 40.0f;
	const float attackHeight = 20.0f;

	float attackX = 0.0f;
	float attackY = 0.0f;

	switch (m_direction)
	{
	case Player::Direction::Up:
		attackX = m_pos.x - attackWidth / 2.0f;
		attackY = m_pos.y + m_Height / 2.0f;
		break;
	case Player::Direction::Down:
		attackX = m_pos.x - attackWidth / 2.0f;
		attackY = m_pos.y - m_Height / 2.0f - attackHeight;
		break;
	case Player::Direction::Left:
		attackX = m_pos.x - m_Width / 2.0f - attackWidth;
		attackY = m_pos.y - attackHeight / 2.0f;
		break;
	case Player::Direction::Right:
		attackX = m_pos.x + m_Width / 2.0f;
		attackY = m_pos.y - attackHeight / 2.0f;
		break;
	default:
		break;
	}
	m_AttackHitBox.Set(
		attackX,
		attackY,
		attackWidth,
		attackHeight);

	const float defenseSize = 80.0f;

	m_DefenseHitBox.Set(m_pos.x - defenseSize / 2.0f, m_pos.y - defenseSize / 2.0f, defenseSize, defenseSize);

	//パリィ判定（プレイヤー前方）
	const float parryWidth = 60.0f;
	const float parryHeight = 40.0f;

	float parryX = 0.0f;
	float parryY = 0.0f;

	switch (m_direction)
	{
	case Player::Direction::Up:
		parryX = m_pos.x - parryWidth / 2.0f;
		parryY = m_pos.y + m_Height / 2.0f;

		break;
	case Player::Direction::Down:
		parryX = m_pos.x - parryWidth / 2.0f;
		parryY = m_pos.y - m_Height / 2.0f - parryHeight;

		break;
	case Player::Direction::Left:
		parryX = m_pos.x - m_Width / 2.0f - parryWidth;
		parryY = m_pos.y - parryHeight / 2.0f;

		break;
	case Player::Direction::Right:
		parryX = m_pos.x + m_Width / 2.0f;
		parryY = m_pos.y - parryHeight / 2.0f;

		break;
	default:
		break;
	}

	m_ParryHitBox.Set(parryX, parryY, parryWidth, parryHeight);

}

// -------------------------
// 共通更新
// -------------------------

void Player::UpdateCommon(float deltaTime)
{
	if (!std::isfinite(deltaTime) ||
		deltaTime < 0.0f)
	{
		throw std::invalid_argument(
			"Player: Invalid deltaTime");
	}

	if (m_State == CharacterState::Dead)
	{
		return;
	}
	// MP自動回復（毎秒5MP）
	if (m_MP < m_MaxMP)
	{
		m_mpRegenTimer += deltaTime;

		// 0.1秒ごとに1MP回復
		while (m_mpRegenTimer >= 0.1f &&
			m_MP < m_MaxMP)
		{
			m_mpRegenTimer -= 0.1f;
			m_MP++;
		}

		// 最大MPに到達したらタイマーをリセット
		if (m_MP >= m_MaxMP)
		{
			m_mpRegenTimer = 0.0f;
		}
	}
	else
	{
		m_mpRegenTimer = 0.0f;
	}

	// アニメーション更新
	auto events = m_Animation.Update(deltaTime);

	// イベント処理
	ProcessAnimationEvents(events);

	//コンボ入力受付時間
	if (m_State == CharacterState::Attack)
	{
		int frame = m_Animation.GetCurrentFrame();

		//20～45フレームの間だけ次の攻撃を受け付ける
		m_attackComboInputOpen =
			(frame >= 20 && frame <= 45);
	}
	else
	{
		m_attackComboInputOpen = false;
	}

	// 移動
	if (m_State != CharacterState::Damage &&
		m_State != CharacterState::Dead)
	{
		m_pos.x += m_MoveX * m_MoveSpeed * deltaTime;
		m_pos.y += m_MoveY * m_MoveSpeed * deltaTime;
	}

	// マップ移動範囲制限
	if (m_pos.x < m_moveLeft) m_pos.x = m_moveLeft;
	if (m_pos.x > m_moveRight) m_pos.x = m_moveRight;
	if (m_pos.y < m_moveBottom) m_pos.y = m_moveBottom;
	if (m_pos.y > m_moveTop) m_pos.y = m_moveTop;

	// 当たり判定更新
	UpdateHitBox();

	//パリィ時間の管理
	if (m_isParrying)
	{
		m_parryTimer -= deltaTime;

		if (m_parryTimer <= 0.0f)
		{
			m_parryTimer = 0.0f;
			m_isParrying = false;
			m_ParryHitBox.SetActive(false);
		}
	}
	//パリィのクールタイム管理
	if (m_parryCooldownTimer > 0.0f)
	{
		m_parryCooldownTimer -= deltaTime;

		if (m_parryCooldownTimer < 0.0f)
		{
			m_parryCooldownTimer = 0.0f;
		}
	}

}

// -------------------------
// 更新
// -------------------------

void Player::Update()
{
	Update(1.0f / 60.0f);
}

void Player::Update(float deltaTime)
{
	//移動硬直タイマー
	if (m_MoveLockTimer > 0.0f)
	{
		m_MoveLockTimer -= deltaTime;

		if (m_MoveLockTimer < 0.0f)
		{
			m_MoveLockTimer = 0.0f;
		}
	}

	m_isMoving = false;

	float moveX = 0.0f;
	float moveY = 0.0f;

	// 死亡・被弾中は移動入力を受け付けない
	if (m_State != CharacterState::Dead &&
		m_State != CharacterState::Damage)
	{
		// 上
		if (GetAsyncKeyState('W') & 0x8000)
		{
			moveY += 1.0f;
			m_direction = Direction::Up;
			m_isMoving = true;
		}
		// 下
		if (GetAsyncKeyState('S') & 0x8000)
		{
			moveY -= 1.0f;
			m_direction = Direction::Down;
			m_isMoving = true;
		}
		// 左
		if (GetAsyncKeyState('A') & 0x8000)
		{
			moveX -= 1.0f;
			m_direction = Direction::Left;
			m_FacingRight = false;
			m_isMoving = true;
		}
		// 右
		if (GetAsyncKeyState('D') & 0x8000)
		{
			moveX += 1.0f;
			m_direction = Direction::Right;
			m_FacingRight = true;
			m_isMoving = true;
		}
	}

	//ダッシュ入力
	bool shiftHeld = (GetAsyncKeyState(VK_LSHIFT) & 0x8000) != 0;

	//SHIFTを離したらロック解除
	if (!shiftHeld)
	{
		m_DashLocked = false;
	}
	//ダッシュ状態を更新
	m_isDashing = shiftHeld && !m_DashLocked;
	//移動速度を設定
	m_MoveSpeed = m_isDashing ? m_DashSpeed : 300.0f;

	//必殺技　　　Qキー
	if (GetAsyncKeyState('Q') & 0x0001)
	{
		StartUltimate();
	}
	//スキル１　　Eキー
	if (GetAsyncKeyState('E') & 0x0001)
	{
		StartSkill1();
	}
	//スキル２　　Rキー
	if (GetAsyncKeyState('R') & 0x0001)
	{
		StartSkill2();
	}
	//パリィ　　　右クリック
	if (GetAsyncKeyState(VK_RBUTTON) & 0x0001)
	{
		StartParry();
	}
	//通常攻撃　　左クリック
	if (GetAsyncKeyState(VK_LBUTTON) & 0x0001)
	{
		StartAttack();
	}
	//回避　　　　右クリック
	//if (GetAsyncKeyState(VK_RBUTTON) & 0x0001)
	//{
	//	StartDodge();
	//}

	//硬直中は移動を停止
	if (m_MoveLockTimer > 0.0f)
	{
		moveX = 0.0f;
		moveY = 0.0f;
	}

	SetMovement(moveX, moveY);

	// 移動状態
	if (m_State == CharacterState::Idle ||
		m_State == CharacterState::Walk)
	{
		m_State = m_isMoving
			? CharacterState::Walk
			: CharacterState::Idle;
	}

	// アニメーション速度
	if (m_isDashing)
	{
		m_animInterval = 0.10f;
	}
	else
	{
		m_animInterval = 0.15f;
	}

	// 移動アニメーション
	if (!m_isMoving)
	{
		m_animFrame = 0;
		m_animTime = 0.0f;
	}
	else
	{
		m_animTime += deltaTime;

		if (m_animTime >= m_animInterval)
		{
			m_animTime -= m_animInterval;

			m_animFrame++;

			if (m_animFrame > 7)
			{
				m_animFrame = 0;
			}
		}
	}

	// 共通更新
	UpdateCommon(deltaTime);
	
}

// -------------------------
// 描画
// -------------------------

void Player::Draw(const Math::Vector2& cameraPos)
{
	//向きごとの戦闘コマ番号
	int directionRow = 0;

	switch (m_direction)
	{
	case Player::Direction::Up:
		directionRow = 2;
		break;
	case Player::Direction::Down:
		directionRow = 0;
		break;
	case Player::Direction::Left:
		directionRow = 1;
		break;
	case Player::Direction::Right:
		directionRow = 3;
		break;
	default:
		break;
	}
	//表示するコマ番号
	int frameIndex = m_animFrame;

	//切り抜く範囲
	Math::Rectangle srcRect =
	{
		frameIndex * m_spriteWidth,directionRow * m_spriteHeight,m_spriteWidth,m_spriteHeight
	};

	SHADER.m_spriteShader.DrawTex(
		&m_texture,
		(int)(m_pos.x - cameraPos.x),
		(int)(m_pos.y - cameraPos.y),
		static_cast<int>(m_DrawWidth),
		static_cast<int>(m_DrawHeight),
		&srcRect);
	//パリィ演出
	if (m_isParrying)
	{
		//プレイヤーの画面座標
		int px = (int)(m_pos.x - cameraPos.x);
		int py = (int)(m_pos.y - cameraPos.y);

		//プレイヤーの向いている方向に表示位置をずらす
		int effectX = px;
		int effectY = py;

		switch (m_direction)
		{
		case Direction::Up:
			effectY += 65;
			break;

		case Direction::Down:
			effectY -= 65;
			break;

		case Direction::Left:
			effectX -= 55;
			break;

		case Direction::Right:
			effectX += 55;
			break;
		}

	}
	
	//プレイヤーの状態判定
	const char* stateText = "";
	
	//パリィなら専用表示
	if (m_isParrying)
	{
		stateText = "Parry";
	}
	else
	{
		switch (m_State)
		{
		case CharacterState::Idle:
			stateText = "Idle";

			break;
		case CharacterState::Walk:
			stateText = "Walk";

			break;
		case CharacterState::Attack:
			stateText = "Attack";

			break;
		case CharacterState::Dodge:
			stateText = "Dodge";

			break;
		case CharacterState::Damage:
			stateText = "Damage";

			break;
		case CharacterState::Dead:
			stateText = "Dead";

			break;
		default:
			break;
		}
	}
	//SHADER.m_spriteShader.DrawString(-600, 300, stateText, Math::Vector4(1, 1, 1, 1));

}

void Player::SetDrawSize(float width, float height)
{
	if (!std::isfinite(width) || !std::isfinite(height) || width <= 0.0f || height <= 0.0f)
	{
		throw std::invalid_argument("Player: Invalid draw size");
	}

	m_DrawWidth = width;
	m_DrawHeight = height;
}

// -------------------------
// 当たり判定取得
// -------------------------

const HitBox& Player::GetBodyHitBox() const
{
	return m_BodyHitBox;
}

const HitBox& Player::GetAttackHitBox() const
{
	return m_AttackHitBox;
}

const HitBox& Player::GetDefenseHitBox()const
{
	return m_DefenseHitBox;
}

const HitBox& Player::GetParryHitBox()const
{
	return m_ParryHitBox;
}

// -------------------------
// スキル・必殺・パリィ
// -------------------------

//必殺技
void Player::StartUltimate()
{

}
//スキル１
void Player::StartSkill1()
{
	UseSkill(1);
}
//スキル２
void Player::StartSkill2()
{
	UseSkill(2);
}
//パリィ
void Player::StartParry()
{
	//行動不能中は発動不可
	if (m_State == CharacterState::Dead ||
		m_State == CharacterState::Damage ||
		m_State == CharacterState::Dodge ||
		m_State == CharacterState::Attack)
	{
		return;
	}

	//パリィ中・クールタイム中は発動不可
	if (m_isParrying || m_parryCooldownTimer > 0.0f)
	{
		return;
	}

	//ダッシュを解除
	if (m_isDashing)
	{
		m_isDashing = false;
		m_MoveSpeed = 300.0f;
		m_DashLocked = true;
	}

	//パリィ受付開始
	m_isParrying = true;
	m_parryTimer = m_parryDuration;

	//移動硬直開始
	m_MoveLockTimer = m_ParryMoveLockDuraction;

	//クールタイム開始
	m_parryCooldownTimer = m_parryCooldown;

	//パリィ判定を有効化
	m_ParryHitBox.SetActive(true);
}

CharacterID Player::GetCharacterID()const
{
	return m_characterID;
}

bool Player::ConsumeProjectileRequest(
    Math::Vector2& direction,
    int& damage,
    SkillElement& element,
    SkillID& skillID,
    float& size,
    float& lifeTime,
    bool& piercing)
{
    if (!m_ProjectileRequested)
    {
        return false;
    }

    m_ProjectileRequested = false;

    direction = m_ProjectileDirection;
    damage = m_ProjectileDamage;
    element = m_ProjectileElement;
    skillID = m_ProjectileSkillID;
    size = m_ProjectileSize;
    lifeTime = m_ProjectileLifeTime;
    piercing = m_ProjectilePiercing;

    return true;
}

bool Player::ConsumeAllEnemyAttackRequest(
	int& damage,
	SkillElement& element,
	SkillID& skillID,
	float& range)
{
	if (!m_AllEnemyAttackRequested)
	{
		return false;
	}

	m_AllEnemyAttackRequested = false;

	damage = m_ProjectileDamage;
	element = m_ProjectileElement;
	skillID = m_AllEnemyAttackSkillID;
	range = m_AllEnemyAttackRange;

	return true;
}

bool Player::ConsumeAreaHealRequest()
{
	if (!m_AreaHealRequested)
	{
		return false;
	}

	m_AreaHealRequested = false;

	return true;
}

//土属性濃い撃要求を取得
bool Player::ConsumeEarthAttackRequest(int& damage, SkillElement& element, float& range)
{
	if (!m_EarthAttackRequested)
	{
		return false;
	}

	m_EarthAttackRequested = false;

	damage = m_EarthAttackDamage;
	element = m_EarthAttackElement;
	range = m_EarthAttackRange;

	return true;
}