#pragma once

#include <unordered_set>
#include <vector>

#include "CharacterState.h"
#include "Animation.h"
#include "HitBox.h"
#include "CharacterID.h"
#include "CharacterData.h"
#include "SkillID.h"
#include "SkillData.h"

class Player
{
public:

	// 初期化
	void Init(CharacterID id = CharacterID::Player);

	// 更新
	void Update();
	void Update(float deltaTime);

	// 描画
	void Draw(const Math::Vector2& cameraPos);

	// -------------------------
	// 座標管理
	// -------------------------

	Math::Vector2 GetPos() const
	{
		return m_pos;
	}
	void SetPos(const Math::Vector2& pos);

	Math::Rectangle GetHitBox() const;

	void SetPosition(float x, float y);

	float GetX() const;
	float GetY() const;

	// -------------------------
	// 基本情報
	// -------------------------

	void SetSize(float width, float height);

	void SetMoveSpeed(float speed);

	float GetWidth() const;
	float GetHeight() const;
	float GetMoveSpeed() const;

	CharacterID GetCharacterID() const;

	int GetAttack() const;
	int GetDefense() const;

	// -------------------------
	// HP管理
	// -------------------------

	void SetHP(int hp);
	void SetMaxHP(int hp);

	int GetHP() const;
	int GetMaxHP() const;

	int GetMP()const { return m_MP; }
	int GetMaxMP()const { return m_MaxMP; }

	// ダメージ処理
	void TakeDamage(int damage);

	// -------------------------
	// 向き・状態
	// -------------------------

	void SetFacingRight(bool right);

	bool IsFacingRight() const;

	bool IsInvincible() const;

	void SetState(CharacterState state);

	CharacterState GetState() const;

	//現在の向きを取得
	int GetDirection()const;

	// -------------------------
	// 攻撃・ダッシュ・パリィ
	// -------------------------

	void StartAttack();

	//通常攻撃のコンボの段数を取得（最大３段）
	int GetAttackComboStep()const
	{
		return m_attackComboStep;
	}

	void StartDodge();

	bool CanHitTarget(int targetID) const;

	void RegisterHitTarget(int targetID);

	//スキル・必殺・パリィ
	void StartUltimate();  //必殺技
	void StartSkill1();    //スキル1
	void StartSkill2();    //スキル2
	void StartParry();     //パリィ

	void StartHeal();

	//ダッシュ
	float m_DashSpeed = 600.0f;
	bool m_isDashing = false;
	bool m_DashLocked = false;

	bool IsDashingAndMoving()const
	{
		return m_isDashing && m_MoveLockTimer <= 0.0f && m_State != CharacterState::Dead && m_State != CharacterState::Damage;
	}

	//移動硬直
	float m_MoveLockTimer = 0.0f;

	//硬直時間（秒）
	float m_AttackMoveLockDuraction = 0.15f;
	float m_ParryMoveLockDuraction = 0.20f;

	SkillID m_ProjectileSkillID = SkillID::None;

	// -------------------------
	// アニメーション
	// -------------------------

	int GetAnimationFrame() const;

	bool IsAnimationFinished() const;

	// -------------------------
	// 当たり判定
	// -------------------------

	const HitBox& GetBodyHitBox() const;

	const HitBox& GetAttackHitBox() const;

	const HitBox& GetDefenseHitBox()const;

	const HitBox& GetParryHitBox()const;

	//防御中に受けるダメージの倍率(0.5 = 50%)
	float m_DefenseDamageRate = 0.5f;

	//移動範囲制限
	void SetMoveBounds(float left, float right, float bottom, float top);

	// ---------------
	// スキル管理
	// ---------------

	//SkillIDを指定してスキル発動
	bool UseSkill(SkillID skill);

	//スキル関連　--------------------------------------------
	
	//ヒール
	void Heal(int amount);

	//防御力ダウン要求の取得
	bool ConsumeDefenseDownRequest(float& duration);

	//飛び道具生成要求の取得
	bool ConsumeProjectileRequest(
		Math::Vector2& direction,
		int& damage,
		SkillElement& element,
		SkillID& skillID,
		float& size,
		float& lifeTime,
		bool& piercing
	);

	//全体攻撃要求の取得
	bool ConsumeAllEnemyAttackRequest(
		int& damage,
		SkillElement& element,
		SkillID& skillID,
		float& range
	);
	//エリアヒール要求の取得
	bool ConsumeAreaHealRequest();

	//土属性攻撃要求を取得
	bool ConsumeEarthAttackRequest(int& damage, SkillElement& element, float& range);

	void SetDrawSize(float width, float height);

	void StartKnockback(float directionX, float directionY);

	//現在の属性
	SkillElement GetCurrentElement() const
	{
		return m_CurrentElement;
	}

	//属性変更を試みる
	bool TryChangeElement(SkillElement element);

	//属性変更画面を開けるか
	bool CanOpenAttributeChange()const
	{
		return m_AttributeChangeCooldownTimer <= 0.0f;
	}

	//属性変更クールタイム残り時間
	float GetAttributeChangeCooldownTimer() const
	{
		return m_AttributeChangeCooldownTimer;
	}
	//属性変更クールタイム最大時間
	float GetAttributeChangeCooldownDuration()const
	{
		return m_AttributeChangeCooldownDuration;
	}


	//↑　public
protected:

	void SetMovement(float x, float y);

	void UpdateCommon(float deltaTime);

	//↑　protected
private:

	// -------------------------
	// プレイヤーの向き
	// -------------------------

	enum class Direction
	{
		Up,
		Down,
		Left,
		Right
	};

	Direction m_direction = Direction::Down;

	bool m_FacingRight = true;

	// -------------------------
	// 画像
	// -------------------------

	KdTexture m_texture;

	//スプライト画像の１コマの大きさ
	int m_spriteWidth = 160;
	int m_spriteHeight = 213;

	// -------------------------
	// 座標・サイズ
	// -------------------------

	Math::Vector2 m_pos = { 0,0 };

	float m_Width = 32.0f;
	float m_Height = 48.0f;

	float m_DrawWidth = 100.0f;
	float m_DrawHeight = 100.0f;

	// 足元の当たり判定
	float m_hitWidth = 40.0f;
	float m_hitHeight = 20.0f;

	// -------------------------
	// 移動
	// -------------------------

	float m_MoveX = 0.0f;
	float m_MoveY = 0.0f;

	float m_MoveSpeed = 300.0f;

	bool m_isMoving = false;

	// -------------------------
	// HP
	// -------------------------

	int m_HP = 100;
	int m_MaxHP = 100;

	// -------------------------
	// MP
	// -------------------------

	void SetMP(int mp);
	void SetMaxMP(int mp);

	//MP消費　　MPが足りていればtrue　足りていなければfalse
	bool ConsumeMP(int amount);

	int m_MP = 80;
	int m_MaxMP = 80;

	//MP自動回復タイマー
	float m_mpRegenTimer = 0.0f;
	
	// -------------------------
	// 状態
	// -------------------------

	CharacterState m_State = CharacterState::Idle;

	bool m_Invincible = false;

	// -------------------------
	// 移動アニメーション
	// -------------------------

	int m_animFrame = 0;

	float m_animTime = 0.0f;

	float m_animInterval = 0.15f;

	// -------------------------
	// 戦闘アニメーション
	// -------------------------

	Animation m_Animation;

	// -------------------------
	// 通常攻撃コンボ
	// -------------------------

	//現在のコンボ段数　０は攻撃していない
	int m_attackComboStep = 0;

	//次の攻撃を予約しているか 次の攻撃を繰り出したか
	bool m_attackComboQueued = false;

	//次の攻撃入力を受け付けているか 
	bool m_attackComboInputOpen = false;

	//コンボの各段階を開始
	void BeginAttackComboStep();

	// -------------------------
	// 当たり判定
	// -------------------------

	HitBox m_BodyHitBox;

	HitBox m_AttackHitBox;

	//防御・パリィ
	HitBox m_DefenseHitBox;
	HitBox m_ParryHitBox;

	//デフォルトで防御していない
	bool m_isDefending = false;
	//デフォルトでパリィしていない
	bool m_isParrying = false;

	//パリィタイマーを０に
	float m_parryTimer = 0.0f;
	//パリィは2.0秒間のみ
	float m_parryDuration = 2.0f;

	//パリィのクールタイム
	float m_parryCooldown = 2.0f;
	float m_parryCooldownTimer = 0.0f;
	
	// 攻撃が命中した対象
	std::unordered_set<int> m_HitTargets;

	// -------------------------
	// 内部処理
	// -------------------------

	void SetAnimation(
		int totalFrame,
		float interval,
		bool loop);

	void AddAnimationEvent(
		int frame,
		AnimationEventType type);

	void ProcessAnimationEvents(
		const std::vector<AnimationEvent>& events);

	void UpdateHitBox();

	//移動範囲
	float m_moveLeft = -650.0f;
	float m_moveRight = 850.0f;
	float m_moveBottom = -50.0f;
	float m_moveTop = 50.0f;

	//プレイヤーID
	CharacterID m_characterID = CharacterID::Player;

	//攻撃力・防御力
	int m_Attack = 10;
	int m_Defense = 5;

	//防御力ダウン要求
	bool m_DefenseDownRequested = false;
	float m_DefenseDownDuration = 0.0f;

	//エリアヒール要求
	bool m_AreaHealRequested = false;

	//飛び道具生成要求
	bool m_ProjectileRequested = false;
	
	//全体攻撃要求
	bool m_AllEnemyAttackRequested = false;

	SkillID m_AllEnemyAttackSkillID = SkillID::None;
	float m_AllEnemyAttackRange = 0.0f;

	Math::Vector2 m_ProjectileDirection = { 0.0f,0.0f };

	int m_ProjectileDamage = 0;

	SkillElement m_ProjectileElement = SkillElement::None;

	//飛び道具の追加設定
	float m_ProjectileSize = 16.0f;

	float m_ProjectileLifeTime = 3.0f;

	bool m_ProjectilePiercing = false;

	//土属性・前方範囲攻撃要求
	bool m_EarthAttackRequested = false;

	//土属性攻撃のダメージ
	int m_EarthAttackDamage = 0;

	//土属性攻撃の属性
	SkillElement m_EarthAttackElement = SkillElement::Earth;

	//土属性攻撃の範囲
	float m_EarthAttackRange = 0.0f;

	Math::Vector2 m_KnockbackVelocity = { 0.0f, 0.0f };
	float m_KnockbackTimer = 0.0f;

	//現在の属性
	SkillElement m_CurrentElement = SkillElement::Fire;

	//属性変更クールタイム
	float m_AttributeChangeCooldownDuration = 8.0f;
	float m_AttributeChangeCooldownTimer = 0.0f;

	//↑　private
};