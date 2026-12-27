#include"Src/Application/main.h"
#include"ParticleEffect.h"

//===========================
//初期化
//===========================
void ParticleEffect::Init(Math::Vector2 pos, EffectType type, Math::Vector2 targetPos)
{
	//エフェクトの発生位置（初期位置）
	m_pos = pos;

	m_particleCount = 0;

	//世界樹の光の初期位置を記録
	if (type == WORLD_TREE)
	{
		m_worldTreePlayerPos = pos;
		m_worldtreeTime = 0.0f;
	}

	//水流発射時の位置を保存
	if (type == WATER)
	{
		m_playerStartpos = pos;
		m_enemyStartPos = targetPos;
	}

	m_type = type;

	switch (m_type)
	{
	case SLASH:
	{
		//通常攻撃1段目
		m_particles[0].Init(
			m_pos,
			Math::Vector2(0.0f, 0.0f),
			"texture/プレイヤー攻撃画像/通常攻撃１段階.png",
			128.0f, 64.0f,
			0.0f, 18.0f, 0.0f, 8.0f
		);
		//m_particles[0].SetAnimation(4, 5);
		m_particleCount = 1;
		break;
	}

	case SLASH_2:
	{
		//通常攻撃2段目
		m_particles[0].Init(
			m_pos,
			Math::Vector2(0.0f, 0.0f),
			"texture/プレイヤー攻撃画像/通常攻撃２段階.png",
			128.0f, 64.0f,
			0.0f, 18.0f, 0.0f, 8.0f
		);
		//m_particles[0].SetAnimation(4, 5);
		m_particleCount = 1;
		break;
	}

	case SLASH_3:
	{
		//通常攻撃3段目
		m_particles[0].Init(
			m_pos,
			Math::Vector2(0.0f, 0.0f),
			"texture/プレイヤー攻撃画像/通常攻撃３段階.png",
			128.0f, 64.0f,
			0.0f, 18.0f, 0.0f, 8.0f
		);
		//m_particles[0].SetAnimation(4, 5);
		m_particleCount = 1;
		break;
	}
	case FIRE:
	{
		//炎属性：右方向へ鋭く飛ばす
		m_particles[5].Init(Math::Vector2(m_pos.x, m_pos.y - 100.0f), Math::Vector2(0.0f, 0.0f), "texture/プレイヤー攻撃画像/炎を呼び出す魔方陣.png", 440, 136, 0.0f, 130.0f, 5.0f, 15.0f);
		m_particles[0].Init(Math::Vector2(m_pos.x + 200.0f, m_pos.y), Math::Vector2(0.0f, 0.0f), "texture/炎の斬撃０１.png", 440, 136, 55.0f, 60.0f, 5.0f, 15.0f);
		m_particles[1].Init(m_pos, Math::Vector2(0.0f, 0.0f), "texture/炎の斬撃０２.png", 580, 183, 10.0f, 90.0f, 3.0f, 10.0f);
		m_particles[2].Init(m_pos, Math::Vector2(0.0f, 0.0f), "texture/炎の斬撃０３.png", 450, 169, 20.0f, 75.0f, 4.0f, 12.0f);
		m_particles[3].Init(m_pos, Math::Vector2(-3.5f, 0.0f), "texture/炎の斬撃０４.png", 420, 175, 55.0f, 35.0f, 0.7f, 15.0f);
		m_particles[4].Init(m_pos, Math::Vector2(30.0f, 0.0f), "texture/炎の斬撃０６.png", 330, 250, 35.0f, 100.0f, 0.0f, 10.0f);
		
		m_particleCount = 6;

		break;
	}
	case ICE:
	{
		//氷属性
		m_particles[5].Init(Math::Vector2(m_pos.x, m_pos.y - 100.0f), Math::Vector2(0.0f, 0.0f), "texture/魔方陣　氷.png", 440, 136, 0.0f, 130.0f, 5.0f, 15.0f);
		m_particles[0].Init(m_pos, Math::Vector2(-15.0f, 1.0f), "texture/つらら１.png", 240, 36, 0.0f, 180.0f, 0.0f, 0.0f);
		m_particles[1].Init(m_pos, Math::Vector2(-15.0f, 3.0f), "texture/つらら２.png", 180, 83, 0.5f, 210.0f, 0.0f, 0.0f);
		m_particles[2].Init(m_pos, Math::Vector2(10.0f, 4.0f), "texture/つらら３.png", 150, 69, 8.0f, 80.0f, 0.0f, 0.0f);
		m_particles[3].Init(m_pos, Math::Vector2(4.0f, 3.0f), "texture/つらら４.png", 120, 45, 10.0f, 108.0f, 0.0f, 0.0f);
		m_particles[4].Init(m_pos, Math::Vector2(8.0f, 1.0f), "texture/つらら５.png", 130, 50, 15.0f, 75.0f, 0.0f, 0.0f);
		//書くつららに追尾する敵の座標と追尾開始時間を設定
		m_particles[0].SetHomingTarget(targetPos, 30.0f);
		m_particles[1].SetHomingTarget(targetPos, 35.0f);
		m_particles[2].SetHomingTarget(targetPos, 40.0f);
		m_particles[3].SetHomingTarget(targetPos, 45.0f);
		m_particles[4].SetHomingTarget(targetPos, 50.0f);

		break;
	}
	case WATER:
	{
		//プレイヤーと敵の中間地点を計算
		Math::Vector2 waterPos;
		waterPos.x = (m_pos.x + targetPos.x) / 2.0f;
		waterPos.y = (m_pos.y + targetPos.y) / 2.0f;

		//プレイヤーと敵の距離を計算
		float distanceX = targetPos.x - m_pos.x;
		float distanceY = targetPos.y - m_pos.y;
		//distanceX：X方向の距離　distanceY：Y方向の距離　distance：実際の距離
		float distance = sqrtf(distanceX * distanceX + distanceY * distanceY);

		//水属性
		m_particles[5].Init(Math::Vector2(m_pos.x, m_pos.y - 100.0f), Math::Vector2(0.0f, 0.0f), "texture/魔方陣　水.png", 440, 136, 0.0f, 130.0f, 5.0f, 15.0f);

		//水流の幅をプレイヤーと敵の距離に合わせる
		m_particles[0].SetSize(distance, 120.0f);

		//水流の初期化
		m_particles[0].Init(waterPos, Math::Vector2(0.0f, 0.0f), "texture/水流.png", 480, 120, 0.0f, 100.0f, 0.0f, 0.0f);

		//水流の幅をプレイヤーに合わせる
		m_particles[0].SetSize(distance, 120.0f);

		//３コマアニメーション
		//３：コマ数　９６＆３４：１コマの画像サイズ　５：コマ送りの間隔
		m_particles[0].SetAnimation(3, 96, 34, 5);

		break;
	}
	case DASH:
	{
		//ダッシュ時の砂埃
		m_particles[0].Init(m_pos, Math::Vector2(-0.3f, 0.0f), "texture/ダッシュ.png", 108, 15, 0.0f, 20.0f, 0.0f, 10.0f);
		//３コマアニメーション
		m_particles[0].SetAnimation(3, 36, 15, 4);
		break;
	}
	case ENEMY_DEATH:
	{
		//敵の死亡アニメーション
		m_particles[0].Init(m_pos, Math::Vector2(0.0f, 0.0f), "texture/敵死亡.png", 176.0f, 134.0f, 0.0f, 50.0f, 0.0f, 0.0f);

		//アニメーション設定
		m_particles[0].SetAnimation(10, 88, 67, 5);
		break;
	}
	case WORLD_TREE:
	{
		//世界樹の光
		m_particles[0].Init(Math::Vector2(m_pos.x - 50.0f, m_pos.y + 20.0f), Math::Vector2(0.0f, 0.0f), "texture/世界樹の光.png", 32, 32, 10.f, 999.0f, 5.0f, 5.0f);
		m_particles[1].Init(Math::Vector2(m_pos.x + 30.0f, m_pos.y + 30.0f), Math::Vector2(0.0f, 0.0f), "texture/世界樹の光.png", 32, 32, 10.f, 999.0f, 5.0f, 5.0f);
		m_particles[2].Init(Math::Vector2(m_pos.x - 40.0f, m_pos.y - 40.0f), Math::Vector2(0.0f, 0.0f), "texture/世界樹の光.png", 32, 32, 10.f, 999.0f, 5.0f, 5.0f);
		m_particles[3].Init(Math::Vector2(m_pos.x + 70.0f, m_pos.y), Math::Vector2(0.0f, 0.0f), "texture/世界樹の光.png", 32, 32, 10.f, 999.0f, 5.0f, 5.0f);
		m_particles[4].Init(Math::Vector2(m_pos.x + 50.0f, m_pos.y - 50.0f), Math::Vector2(0.0f, 0.0f), "texture/世界樹の光.png", 32, 32, 10.f, 999.0f, 5.0f, 5.0f);
		m_particles[5].Init(Math::Vector2(m_pos.x + 30.0f, m_pos.y - 30.0f), Math::Vector2(0.0f, 0.0f), "texture/世界樹の光.png", 32, 32, 10.f, 999.0f, 5.0f, 5.0f);
	}
	break;
	default:
		break;
	}

	//エフェクトを再生状態にする
	m_isAlive = false;

}

//===========================
//解放
//===========================
void ParticleEffect::Release()
{
	for (int i = 0; i < m_particleCount; i++)
	{
		m_particles[i].Release();
	}

	m_isAlive = false;
}


//===========================
//更新
//===========================
void ParticleEffect::Update()
{
	//既に終了していたら更新しない
	if (!m_isAlive)
	{
		return;
	}

	//生存しているパーティクルがあるか
	bool alive = false;

	//全てのパーティクル更新
	for (int i = 0; i < m_particleCount; i++)
	{
		m_particles[i].Update();

		//１個でも生きていれば再生を続ける
		if (m_particles[i].IsAlive())
		{
			alive = true;
		}
	}

	//全パーティクルが消えたら終了
	m_isAlive = alive;

}

//===========================
//描画
//===========================
void ParticleEffect::Draw()
{
	//全てのパーティクルを描画
	for (int i = 0; i < m_particleCount; i++)
	{
		//生きているパーティクルだけ描画
		if (m_particles[i].IsAlive())
		{
			m_particles[i].Draw();
		}
	}
}

//パーティクルの座標変更
void ParticleEffect::SetPos(Math::Vector2 pos)
{
	m_pos = pos;

	for (int i = 0; i < m_particleCount; i++)
	{
		m_particles[i].SetPos(pos);
	}
}
//座標を移動量だけ変更
void ParticleEffect::MovePos(Math::Vector2 move)
{
	for (int i = 0; i < m_particleCount; i++)
	{
		m_particles[i].MovePos(move);
	}
}
//左右反転設定
void ParticleEffect::SetFlip(bool flip)
{
	for (int i = 0; i < m_particleCount; i++)
	{
		m_particles[i].SetFlip(flip);
	}
}
//斬撃エフェクトの角度設定
void ParticleEffect::SetAngle(float angle)
{
	for (int i = 0; i < m_particleCount; i++)
	{
		m_particles[i].SetAngle(angle);
	}
}
//パーティクルのサイズ変更
void ParticleEffect::SeiSize(float widht, float height)
{
	m_particles[0].SetSize(widht, height);
}
//水流位置と幅を更新
void ParticleEffect::UpdateWater(Math::Vector2 playerPos)
{
	//プレイヤーと敵の中間地点
	Math::Vector2 waterPos;
	waterPos.x = (playerPos.x + m_enemyStartPos.x) / 2.0f;
	waterPos.y = playerPos.y;

	//プレイヤーと敵の距離
	float distanceX = m_enemyStartPos.x - playerPos.x;
	float distanceY = m_enemyStartPos.y - playerPos.y;

	float distance = sqrtf(distanceX * distanceX + distanceY * distanceY);

	//水流の位置と幅を更新
	m_particles[0].SetPos(waterPos);
	m_particles[0].SetSize(distance, 120.0f);
	//魔方陣もプレイヤーに追従
	m_particles[5].SetPos(Math::Vector2(playerPos.x, playerPos.y - 100.0f));
}
//世界樹エフェクトのプレイヤー追従
void ParticleEffect::UpdateWorldTree(Math::Vector2 playerPos)
{
	//プレイヤーの移動量を計算
	Math::Vector2 playerMove;
	playerMove.x = playerPos.x - m_worldTreePlayerPos.x;
	playerMove.y = playerPos.y - m_worldTreePlayerPos.y;

	//プレイヤーの移動量だけ光を移動
	for (int i = 0; i < 6; i++)
	{
		m_particles[i].MovePos(playerMove);
	}

	//現在のプレイヤーの位置を保存
	m_worldTreePlayerPos = playerPos;
}

//================================
//エフェクト生存確認
//================================
bool ParticleEffect::IsAlive() const
{
	return m_isAlive;
}

//
void ParticleEffect::Play()
{
	//パーティクル再生を開始
	for (int i = 0; i < m_particleCount; i++)
	{
		m_particles[i].Play();
	}
	//エフェクトを再生中にする
	m_isAlive = true;
}