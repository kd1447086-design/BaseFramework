#pragma once

#include<vector>
#include<memory>

#include"Projectile.h"

class ProjectileManager
{
public:
	//‰Šú‰»
	void Init();

	//XV
	void Update(float deltaTime);

	//•`‰æ
	void Draw(const Math::Vector2& cameraPos);

	//‰ğ•ú
	void Release();

	//’e‚Ì¶¬
	void CreateProjectile(const Math::Vector2& pos, const Math::Vector2& direction, int damage, SkillElement element, const ProjectileData& data);

	//’e‚Ìæ“¾
	std::vector<std::unique_ptr<Projectile>>& GetProjectiles()
	{
		return m_Projectiles;
	}

private:
	//’e‚Ì”­Ë
	std::vector<std::unique_ptr<Projectile>>m_Projectiles;

};