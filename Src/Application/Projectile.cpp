#include"main.h"
#include"Projectile.h"

#include<cmath>
#include<stdexcept>

//èâä˙âª
void Projectile::Init(const Math::Vector2& pos, const Math::Vector2& direction, int damage, SkillElement element)
{
	if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(direction.x) || !std::isfinite(direction.y) || damage < 0)
	{
		throw std::invalid_argument("Projectile; Invalid parameters");
	}

	float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

	if (length <= 0.0f)
	{
		throw std::invalid_argument("Projectile: Invalid direction");
	}

	m_pos = pos;

	//ï˚å¸Çê≥ãKâª
	m_direction.x = direction.x / length;
	m_direction.y = direction.y / length;

	m_Damage = damage;
	m_Element = element;

	m_IsActive = true;

	//íeÇÃìñÇΩÇËîªíË
	m_HitBox.Set(m_pos.x - 16.0f, m_pos.y - 16.0f, 32.0f, 32.0f);

	m_HitBox.SetActive(true);
}

//çXêV
void Projectile::Update(float deltaTime)
{
	if (!std::isfinite(deltaTime) || deltaTime < 0.0f)
	{
		throw std::invalid_argument("Projectile: Onvalid deltaTime");
	}

	if (!m_IsActive)return;
	
	m_pos.x += m_direction.x * m_Speed * deltaTime;
	m_pos.y += m_direction.y * m_Speed * deltaTime;

	//ìñÇΩÇËîªíËÇ‡à⁄ìÆ
	m_HitBox.Set(m_pos.x - 16.0f, m_pos.y - 16.0f, 32.0f, 32.0f);
}

//ï`âÊ
void Projectile::Draw(const Math::Vector2& cameraPos)
{
	if (!m_IsActive)return;
	
	int drawX = static_cast<int>(m_pos.x - cameraPos.x);
	int drawY = static_cast<int>(m_pos.y - cameraPos.y);

	Math::Color color(1.0f, 0.3f, 0.0f, 1.0f);

	SHADER.m_spriteShader.DrawCircle(drawX, drawY, 16, &color, true);

}

//èIóπ
void Projectile::Destroy()
{
	m_IsActive = false;
	m_HitBox.SetActive(false);
}