#include"main.h"
#include"ProjectileManager.h"

#include<algorithm>

//‰Šú‰»
void ProjectileManager::Init()
{
	m_Projectiles.clear();
}

//XV
void ProjectileManager::Update(float deltaTime)
{
	for (auto& projectile : m_Projectiles)
	{
		projectile->Update(deltaTime);
	}

	//–³“G‚É‚È‚Á‚½’e‚ğíœ
	m_Projectiles.erase(std::remove_if(m_Projectiles.begin(), m_Projectiles.end(), [](const std::unique_ptr<Projectile>& projectile)
		{
			return !projectile->IsActive();
		}
	),
		m_Projectiles.end()
	);
}

//•`‰æ
void ProjectileManager::Draw(const Math::Vector2& cameraPos)
{
	for (auto& projectile : m_Projectiles)
	{
		projectile->Draw(cameraPos);
	}
}

//‰ğ•ú
void ProjectileManager::Release()
{
	m_Projectiles.clear();
}

//’e‚Ì¶¬
void ProjectileManager::CreateProjectile(const Math::Vector2& pos, const Math::Vector2& direction, int damage, SkillElement element, const ProjectileData& data)
{
	auto projectile = std::make_unique<Projectile>();

	projectile->Init(pos, direction, damage, element, data);

	//‰Šú‰»‚É¬Œ÷‚µ‚½’e‚¾‚¯“o˜^
	if (projectile->IsActive())
	{
		m_Projectiles.push_back(std::move(projectile));
	}
}