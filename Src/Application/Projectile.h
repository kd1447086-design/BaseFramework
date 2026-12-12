#pragma once

#include"HitBox.h"
#include"SkillData.h"

class Projectile
{
public:
	//初期化
	void Init(const Math::Vector2& pos, const Math::Vector2& m_direction, int damage, SkillElement element);

	//更新
	void Update(float deltaTime);

	//描画
	void Draw(const Math::Vector2& cameraPos);

	//終了
	void Destroy();

	//情報取得
	bool IsActive() const { return m_IsActive; }
	int GetDamage() const { return m_Damage; }
	SkillElement GetElement() const { return m_Element; }
	const HitBox& GetHitBox()const { return m_HitBox; }


private:

	//ワールド座標
	Math::Vector2 m_pos = { 0.0f,0.0f };

	//スキル発動時の方向
	Math::Vector2 m_direction = { 0.0f,0.0f };

	//移動速度
	float m_Speed = 500.0f;

	//攻撃力
	int m_Damage = 0;

	//属性
	SkillElement m_Element = SkillElement::None;

	//生存状態
	bool m_IsActive = false;
		//falseになった弾は削除対象になる

	//当たり判定
	HitBox m_HitBox;


};