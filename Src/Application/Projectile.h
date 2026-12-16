#pragma once

#include "HitBox.h"
#include "SkillData.h"

#include <unordered_set>

class Enemy;

class Projectile
{
public:
	//‰Šú‰»
	void Init(const Math::Vector2& pos, const Math::Vector2& m_direction, int damage, SkillElement element, SkillID skillID, float size = 16.0f, float lifeTime = 3.0f, bool piercing = false);

	//XV
	void Update(float deltaTime);

	//•`‰æ
	void Draw(const Math::Vector2& cameraPos);

	//I—¹
	void Destroy();

	//î•ñæ“¾
	bool IsActive() const { return m_IsActive; }
	int GetDamage() const { return m_Damage; }
	SkillElement GetElement() const { return m_Element; }
	const HitBox& GetHitBox()const { return m_HitBox; }

	bool IsPiercing()const { return m_IsPiercing; }

	//‚±‚Ì“G‚É–½’†Ï‚İ‚©
	bool HasHit(const Enemy* enemy)const;

	//–½’†‚µ‚½“G‚ğ‹L˜^‚·‚é
	void registerHit(const Enemy* enemy);

private:
	SkillID m_SkillID = SkillID::None;

	//’e‚Ì‰æ‘œ
	KdTexture m_texture;

	//ƒ[ƒ‹ƒhÀ•W
	Math::Vector2 m_pos = { 0.0f,0.0f };

	//ƒXƒLƒ‹”­“®‚Ì•ûŒü
	Math::Vector2 m_direction = { 0.0f,0.0f };

	//ˆÚ“®‘¬“x
	float m_Speed = 500.0f;

	//UŒ‚—Í
	int m_Damage = 0;

	//‘®«
	SkillElement m_Element = SkillElement::None;

	//¶‘¶ó‘Ô
	bool m_IsActive = false;
		//false‚É‚È‚Á‚½’e‚Ííœ‘ÎÛ‚É‚È‚é

	//“–‚½‚è”»’è
	HitBox m_HitBox;

	//’e‚Ìõ–½
	float m_LifeTime = 3.0f;

	//Œo‰ßŠÔ
	float m_ElapsedTime = 0.0f;

	//’e‚Ì‘å‚«‚³
	float m_Size = 16.0f;

	//ŠÑ’Ê‚·‚é‚©
	bool m_IsPiercing = false;

	//–½’†Ï‚İ‚Ì“G‚ğ‹L˜^
	std::unordered_set<const Enemy*>m_HitEnemies;
};