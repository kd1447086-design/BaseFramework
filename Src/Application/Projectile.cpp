#include"main.h"
#include"Projectile.h"

#include<cmath>
#include<stdexcept>

//初期化
void Projectile::Init(const Math::Vector2& pos, const Math::Vector2& direction, int damage, SkillElement element)
{

	//方向ベクトルを正規化
	float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

	if (length <= 0.0f)
	{
	}


	m_Damage = damage;
	m_Element = element;

	//性能設定を反映
	m_Speed = data.speed;
	m_LifeTime = data.lifeTime;
	m_LifeTimer = m_LifeTime;

	m_Width = data.width;
	m_Height = data.height;

	m_IsActive = true;

	//弾の当たり判定

	m_HitBox.SetActive(true);

}

//更新
void Projectile::Update(float deltaTime)
{
	{
	}



}

//描画
void Projectile::Draw(const Math::Vector2& cameraPos)
{


	Math::Color color(1.0f, 0.3f, 0.0f, 1.0f);


}

void Projectile::Destroy()
{
	m_IsActive = false;
	m_HitBox.SetActive(false);
}