#include "main.h"
#include "Projectile.h"
#include "Enemy.h"

#include <cmath>
#include <stdexcept>

//‰Šú‰»
void Projectile::Init(const Math::Vector2& pos, const Math::Vector2& direction, int damage, SkillElement element, float size, float lifeTime, bool piercing)
{

	//•ûŒüƒxƒNƒgƒ‹‚ğ³‹K‰»
	float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

	if (length <= 0.0f)
	{
		throw std::invalid_argument("Invalid projectile direction");
	}

	m_pos = pos;

	//•ûŒü‚ğ³‹K‰»
	m_direction.x = direction.x / length;
	m_direction.y = direction.y / length;

	m_Damage = damage;
	m_Element = element;

	m_Size = size;
	m_LifeTime = lifeTime;
	m_IsPiercing = piercing;
	
	m_ElapsedTime = 0.0f;

	OutputDebugStringA("Projectile Init!\n");

	//’e‚Ì“–‚½‚è”»’è
	m_HitBox.Set(m_pos.x - m_Size, m_pos.y - m_Size, m_Size * 2.0f, m_Size * 2.0f);
	
	//’e‚ğ—LŒø‰»
	m_IsActive = true;

	m_HitBox.SetActive(true);

}

//‚±‚Ì“G‚É–½’†Ï‚İ‚©
bool Projectile::HasHit(const Enemy* enemy)const
{
	return m_HitEnemies.find(enemy) != m_HitEnemies.end();
}

//–½’†‚µ‚½“G‚ğ‹L˜^
void Projectile::registerHit(const Enemy* enemy)
{
	m_HitEnemies.insert(enemy);
}

//XV
void Projectile::Update(float deltaTime)
{
	if (!m_IsActive)return;
	
	//Œo‰ßŠÔ‚ğ‰ÁZ
	m_ElapsedTime += deltaTime;

	//õ–½‚ª’…‚ê‚½‚çÁ–Å
	if (m_ElapsedTime >= m_LifeTime)
	{
		Destroy();
		return;
	}

	//ˆÚ“®
	m_pos.x += m_direction.x * m_Speed * deltaTime;
	m_pos.y += m_direction.y * m_Speed * deltaTime;

	//“–‚½‚è”»’è
	m_HitBox.Set(m_pos.x - m_Size, m_pos.y - m_Size, m_Size * 2.0f, m_Size * 2.0f);

}

//•`‰æ
void Projectile::Draw(const Math::Vector2& cameraPos)
{
	if (!m_IsActive)return;

	int drawX = static_cast<int>(m_pos.x - cameraPos.x);
	int drawY = static_cast<int>(m_pos.y - cameraPos.y);

	Math::Color color(1.0f, 0.3f, 0.0f, 1.0f);

	switch (m_Element)
	{
		case SkillElement::None:
			break;
		case SkillElement::Physical:
			break;
		case SkillElement::Fire:
		{
			//‰Š‘®«@ƒIƒŒƒ“ƒW
			color = Math::Color(1.0f, 0.3f, 0.0f, 1.0f);

			break;
		}
		case SkillElement::Ice:
		{
			//•X‘®«FÂ”’‚¢F
			color = Math::Color(0.4f, 0.8f, 1.0f, 1.0f);

			break;
		}
		case SkillElement::Water:
			break;
		case SkillElement::Earth:
			break;
		case SkillElement::Light:
			break;
		case SkillElement::Dark:
			break;
		case SkillElement::Wind:
			break;
		default:
		{
			color = Math::Color(1.0f, 1.0f, 1.0f, 1.0f);
			break;
		}
	}

	SHADER.m_spriteShader.DrawCircle(drawX, drawY, static_cast<int>(m_Size), &color, true);

}

//I—¹
void Projectile::Destroy()
{
	m_IsActive = false;
	m_HitBox.SetActive(false);
}