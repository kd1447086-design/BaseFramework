#include"main.h"
#include"DefenseField.h"

#include<cmath>
#include<stdexcept>

//フィールド接地
void DefenseField::Init(const Math::Vector2& pos, float radius, float duration, float defenseRate, int mapID)
{
	if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(radius) || !std::isfinite(duration) || !std::isfinite(defenseRate) || radius <= 0.0f || duration < 0.0f || defenseRate < 0.0f || defenseRate>1.0f)
	{
		throw std::invalid_argument("DefenseField: Invalid parameters");
	}

	m_Pos = pos;
	m_Radius = radius;
	m_RemainingTimer = duration;
	m_DefenseRate = defenseRate;
	m_MapID = mapID;
	m_isActive = true;
}

//更新
void DefenseField::Update(float deltaTime)
{
	if (!std::isfinite(deltaTime) || deltaTime < 0.0f)
	{
		throw std::invalid_argument("DefenseField: Invalid deltaTime");
	}

	if (!m_isActive)
	{
		return;
	}

	m_RemainingTimer -= deltaTime;

	if (m_RemainingTimer <= 0.0f)
	{
		m_RemainingTimer = 0.0f;
		m_isActive = false;
	}
}

//有効状態を取得
bool DefenseField::IsActive()const
{
	return m_isActive;
}

//敵が範囲内にいるか
bool DefenseField::Contains(const Math::Vector2& pos)const
{
	if (!m_isActive)
	{
		return false;
	}

	float dx = pos.x - m_Pos.x;
	float dy = pos.y - m_Pos.y;

	return(dx * dx + dy * dy) <= (m_Radius * m_Radius);
}

//防御倍率を取得
float DefenseField::GetDefenseRate()const
{
	return m_DefenseRate;
}

//フィールド描画
void DefenseField::Draw(const Math::Vector2& cameraPos)
{
	if (!m_isActive)
	{
		return;
	}

	//画面上のフィールド中心座標
	int drawX = static_cast<int>(m_Pos.x - cameraPos.x);
	int drawY = static_cast<int>(m_Pos.y - cameraPos.y);

	//魔方陣の円
	Math::Color fieldColor(0.3f, 0.1f, 1.0f, 1.0f);

	//外側の円
	SHADER.m_spriteShader.DrawCircle(drawX, drawY, static_cast<int>(m_Radius), &fieldColor, false);

}

void DefenseField::Clear()
{
	m_isActive = false;
	m_RemainingTimer = 0.0f;
	m_MapID = -1;
}

int DefenseField::GetMapID()const
{
	return m_MapID;
}