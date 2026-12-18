#include"Src/Application/main.h"
#include"Particle.h"

//=================================
//初期化
//=================================
void Particle::Init(Math::Vector2 pos, Math::Vector2 move, const char* textturePath, float width, float height, float delay, float life, float fadeInTime, float fadeOutTime)
{
	//座標指定
	m_pos = pos;
	m_initialPos = pos;

	//移動速度を設定
	m_move = move;

	//初期移動速度を設定
	m_initialMove = move;

	//透明度
	m_alpha = 0.0f;//最初は透明　1.0fがマックス
	//生存時間(見える時間)
	m_life = life;   //残り時間
	m_maxLife = life;//最大リミット

	m_fadeInTime = fadeInTime;
	m_fadeOutTime = fadeOutTime;

	//テクスチャの読み込み
	m_tex.Load(textturePath);

	//画像サイズの初期化
	m_width = width;
	m_height = height;

	//画像の描画までの待ち時間
	m_delay = delay;
	m_initialDelay = delay;

	//ホーミング状態をリセット
	m_isHoming = false;
	m_homingDelay = 0.0f;

	m_isFlip = false;
	m_isAnimation = false;

	m_isActive = false;

}

//=================================
//解放
//=================================
void Particle::Release()
{
	m_tex.Release();
	m_isActive = false;
}

//=================================
//更新
//=================================
void Particle::Update()
{
	//再生中でなければ更新しない
	if (!m_isActive)
	{
		return;
	}

	//出現まで待つ
	if (m_delay > 0.0f)
	{
		m_delay--;
		return;
	}

	//寿命が尽きたら更新しない
	if (m_life <= 0.0f)
	{
		return;
	}

	//ホーミング処理
	if (m_isHoming)
	{
		//追尾開始まで待機
		if (m_homingDelay > 0.0f)
		{
			m_homingDelay--;

			//最初は現在の移動方向に進む
			m_pos += m_move;
		}
		else
		{
			//敵までの方向を計算
			Math::Vector2 direction = m_targetPos - m_pos;

			//横行ベクトルを正規化
			float length = sqrtf(direction.x * direction.x + direction.y * direction.y);

			if (length > 0.0f)
			{
				direction.x /= length;
				direction.y /= length;
			}
			//敵に向かって移動
			m_move = direction * m_homingSpeed;
			m_pos += m_move;
		}
	}
	else
	{
		//通常移動
		m_pos += m_move;

		//回転処理
		m_angle += m_rotationSpeed;
	}

	//寿命を１フレーム減らす
	m_life -= 1.0f;

	//経過時間を計算
	float elapsedTime = m_maxLife - m_life;

	//フェードイン
	if (elapsedTime < m_fadeInTime)
	{
		m_alpha = elapsedTime / m_fadeInTime;
	}
	//フェードアウト
	else if (m_life < m_fadeOutTime)
	{
		m_alpha = m_life / m_fadeOutTime;
	}
	//通常表示
	else
	{
		m_alpha = 1.0f;
	}
	//透明度の範囲を制限
	if (m_alpha < 0.0f)m_alpha = 0.0f;
	if (m_alpha > 1.0f)m_alpha = 1.0f;

	if (m_life <= 0.0f)return;

	//アニメーション更新

	if (m_isAnimation)
	{
		m_animationTimer++;

		//コマ送りのタイミング
		if (m_animationTimer >= m_animationInterval)
		{
			m_animationTimer = 0;

			m_animationFram++;

			//最終コマより前なら次へ進む
			if (m_animationFram >= m_frameCount)
			{
				m_animationFram = 0;
			}
		}
	}


}

//==================================
//描画
//==================================
void Particle::Draw()
{
	//再生中でなければ描画しない
	if (!m_isActive)
	{
		return;
	}

	//出現待ちなら描画しない
	if (m_delay > 0.0f)
	{
		return;
	}

	//透明度
	Math::Color color(1.0f, 1.0f, 1.0f, m_alpha);

	//アニメーション画像
	if (m_isAnimation)
	{
		Math::Rectangle srcRect(m_animationFram * m_frameWidth, 0, m_frameWidth, m_frameHeight);

		if (m_isFlip)
		{
			srcRect.x += srcRect.width;
			srcRect.width = -srcRect.width;
		}

		SHADER.m_spriteShader.DrawTexRot(
			&m_tex,
			(int)m_pos.x,
			(int)m_pos.y,
			(int)m_width,
			(int)m_height,
			m_angle,
			&srcRect,
			&color
		);
	}

	//通常の静止画
	else
	{
		Math::Rectangle srcRect(
			0,
			0,
			(int)m_tex.GetInfo().Width,
			(int)m_tex.GetInfo().Height
		);

		if (m_isFlip)
		{
			srcRect.x += srcRect.width;
			srcRect.width = -srcRect.width;
		}

		SHADER.m_spriteShader.DrawTexRot(
			&m_tex,
			(int)m_pos.x,
			(int)m_pos.y,
			(int)m_width,
			(int)m_height,
			m_angle,
			&srcRect,
			&color
		);
	}
}

//座標変更
void Particle::SetPos(Math::Vector2 pos)
{
	m_pos = pos;
	m_initialPos = pos;
}
//座標を移動量だけ変更
void Particle::MovePos(Math::Vector2 move)
{
	m_pos += move;
}
//画像の左右反転設定
void Particle::SetFlip(bool flip)
{
	m_isFlip = flip;
}
//回転角度を保存
void Particle::SetAngle(float angle)
{
	m_angle = angle;
}
//画像サイズを変更
void Particle::SetSize(float widht, float height)
{
	m_width = widht;
	m_height = height;
}
//画像アニメーション再生
void Particle::Play()
{
	//初期状態に戻す
	m_pos = m_initialPos;
	m_move = m_initialMove;

	//寿命を回復
	m_life = m_maxLife;

	//待ち時間をリセット
	m_delay = m_initialDelay;

	//透明度を初期化
	m_alpha = 0.0f;

	//アニメーションを最初から再生
	m_animationFram = 0;
	m_animationTimer = 0;

	//回転角度を初期化
	m_angle = 0.0f;

	//再生開始
	m_isActive = true;
}

//ホーミング目標の設定
void Particle::SetHomingTarget(Math::Vector2 taegetPos, float homingDelay)
{
	//追尾する敵の座標を設定
	m_targetPos = taegetPos;

	//初期移動速度に戻す
	m_move = m_initialMove;

	//ホーミング開始までの待ち時間を設定
	m_homingDelay = homingDelay;

	//ホーミングを有効化
	m_isHoming = true;
}

void Particle::SetAnimation(int frameCount, int frameWidht, int frameHeight, int interval)
{
	//アニメーション有効化
	m_isAnimation = true;

	//アニメーション設定
	m_frameCount = frameCount;
	m_frameWidth = frameWidht;
	m_frameHeight = frameHeight;
	m_animationInterval = interval;

	//初期化
	m_animationFram = 0;
	m_animationTimer = 0;

}

void Particle::SetAnimation(int frameCount, int interval)
{
	m_isAnimation = true;

	m_frameCount = frameCount;

	//横４コマの画像を想定
	m_frameWidth = m_tex.GetInfo().Width / frameCount;
	m_frameHeight = m_tex.GetInfo().Height;

	m_animationInterval = interval;

	m_animationFram = 0;
	m_animationTimer = 0;
}

//==================================
//生存確認
//==================================
bool Particle::IsAlive() const
{
	return m_isActive && m_life > 0.0f;
}