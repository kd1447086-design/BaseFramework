#include "main.h"
#include "Projectile.h"
#include "Enemy.h"

#include <cmath>
#include <stdexcept>

//初期化
void Projectile::Init(
	const Math::Vector2& pos,
	const Math::Vector2& direction,
	int damage,
	SkillElement element,
	SkillID skillID,
	float size,
	float lifeTime,
	bool piercing)
{
	//方向ベクトルを正規化
	float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

	if (length <= 0.0f)
	{
		throw std::invalid_argument("Invalid projectile direction");
	}

	m_pos = pos;

	//方向を正規化
	m_direction.x = direction.x / length;
	m_direction.y = direction.y / length;

	m_Damage = damage;
	m_Element = element;
	m_SkillID = skillID;

	//属性に応じた弾の画像を読み込む
	switch (m_SkillID)
	{
	case SkillID::Fire:
		m_texture.Load("Texture/プレイヤー攻撃画像/フレイム_4コマ.png");
		break;

	case SkillID::FireBlast:
		m_texture.Load("Texture/プレイヤー攻撃画像/紅蓮.png");
		break;

	case SkillID::Ice:
		m_texture.Load("Texture/プレイヤー攻撃画像/アイスランス.png");
		break;

	case SkillID::IceBlast:
		m_texture.Load("Texture/プレイヤー攻撃画像/アイスブラスト.png");
		break;

	case SkillID::Water:
		m_texture.Load("Texture/プレイヤー攻撃画像/流撃.png");
		break;

	case SkillID::WaterBlast:
		m_texture.Load("Texture/プレイヤー攻撃画像/ウォーターブラスト.png");
		break;

	case SkillID::Earth:
		m_texture.Load("Texture/プレイヤー攻撃画像/ロックブレイク.png");
		break;

	case SkillID::EarthBlast:
		m_texture.Load("Texture/プレイヤー攻撃画像/アースエイジ.png");
		break;

	case SkillID::Thunder:
		m_texture.Load("Texture/プレイヤー攻撃画像/サンダーボルト.png");
		break;

	case SkillID::ThunderBlast:
		m_texture.Load("Texture/プレイヤー攻撃画像/チェインライトニング.png");
		break;

	default:
		m_texture.Load("Texture/プレイヤー攻撃画像/フレイム.png");
		break;
	}

	m_Size = size;
	m_LifeTime = lifeTime;
	m_IsPiercing = piercing;
	
	m_ElapsedTime = 0.0f;

	OutputDebugStringA("Projectile Init!\n");

	//弾の当たり判定
	m_HitBox.Set(m_pos.x - m_Size, m_pos.y - m_Size, m_Size * 2.0f, m_Size * 2.0f);
	
	//弾を有効化
	m_IsActive = true;

	m_HitBox.SetActive(true);

}

//この敵に命中済みか
bool Projectile::HasHit(const Enemy* enemy)const
{
	return m_HitEnemies.find(enemy) != m_HitEnemies.end();
}

//命中した敵を記録
void Projectile::registerHit(const Enemy* enemy)
{
	m_HitEnemies.insert(enemy);
}

//更新
void Projectile::Update(float deltaTime)
{
	if (!m_IsActive)return;
	
	//経過時間を加算
	m_ElapsedTime += deltaTime;

	//寿命が着れたら消滅
	if (m_ElapsedTime >= m_LifeTime)
	{
		Destroy();
		return;
	}

	//移動
	m_pos.x += m_direction.x * m_Speed * deltaTime;
	m_pos.y += m_direction.y * m_Speed * deltaTime;

	//当たり判定
	m_HitBox.Set(m_pos.x - m_Size, m_pos.y - m_Size, m_Size * 2.0f, m_Size * 2.0f);

}

//描画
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
			//炎属性　オレンジ
			color = Math::Color(1.0f, 0.3f, 0.0f, 1.0f);

			break;
		}
		case SkillElement::Ice:
		{
			//氷属性：青白い色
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
	//進行方向から回転角度を計算（度数法）
	float angle = atan2f(m_direction.y, m_direction.x)
		* 180.0f / 3.14159265f;

	//弾の画像を進行方向に合わせて回転
	SHADER.m_spriteShader.DrawTexRot(
		&m_texture,
		drawX,
		drawY,
		static_cast<int>(m_Size * 2.5f),
		static_cast<int>(m_Size * 2.5f),
		angle,
		nullptr,
		nullptr
	);
}

//終了
void Projectile::Destroy()
{
	m_IsActive = false;
	m_HitBox.SetActive(false);
}