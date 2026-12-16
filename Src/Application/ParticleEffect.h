#pragma once
#include"Particle.h"

enum EffectType
{
	SLASH,          //通常攻撃1段目
	SLASH_2,        //通常攻撃2段目
	SLASH_3,        //通常攻撃3段目
	FIRE,           //炎
	ICE,            //氷
	WATER,          //水
	DASH,           //ダッシュ
	ENEMY_DEATH,    //敵死亡
	WORLD_TREE      //世界樹の光
};

class ParticleEffect
{
public:

	//初期化(初期化し最初から)
	void Init(Math::Vector2 pos, EffectType type, Math::Vector2 targetPos = Math::Vector2(0.0f, 0.0f));

	//更新(その時点で次の処理につなげるようにする)
	void Update();

	//描画(その時点の絵のコマを描画する)
	void Draw();

	void Release();

	//エフェクトが再生中か確認
	bool IsAlive() const;

	//パーティクル開始
	void Play();

	void SetPos(Math::Vector2 pos);

	//左右反転設定
	void SetFlip(bool flip);

	//座標を移動量だけ変更
	void MovePos(Math::Vector2 move);

	//パーティクルのサイズ変更
	void SeiSize(float widht, float height);

	//水流発射時のプレイヤーの位置
	Math::Vector2 m_playerStartpos;
	//水流発射時の敵の位置
	Math::Vector2 m_enemyStartPos;

	//プレイヤー位置×発射時に記録した敵の位置
	void UpdateWater(Math::Vector2 playerPos);

	//世界樹の光をプレイヤーに追従させる
	void UpdateWorldTree(Math::Vector2 playerPos);

	// 斬撃エフェクトの角度設定
	void SetAngle(float angle);

private:

	//パーティクル
	Particle m_particles[6];

	int m_particleCount = 0;

	//エフェクトの発生位置
	Math::Vector2 m_pos;

	//世界樹の光の経過時間
	float m_worldtreeTime = 0.0f;

	//世界樹の光が追従するプレイヤーの位置
	Math::Vector2 m_worldTreePlayerPos;

	//エフェクト再生状態
	bool m_isAlive;

	//エフェクトの種類
	EffectType m_type;

};