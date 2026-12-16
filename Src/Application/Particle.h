#pragma once

#include "main.h"

class Particle
{
public:

	//初期化
	void Init(Math::Vector2 pos, Math::Vector2 move, const char* textturePath, float width, float height, float delay, float life, float fadeInTime, float fadeOutTime);

	//更新
	void Update();

	//描画
	void Draw();

	void Release();

	//生存確認
	bool IsAlive() const;

	//アニメーション設定
	void SetAnimation(int frameCount, int frameWidth, int frameHight, int interval);
	
	//アニメーション設定 画像サイズから１コマのサイズを自動計算
	void SetAnimation(int frameCount, int interval);

	//パーティクル再生開始設定
	void Play();

	//ホーミングの目標座標を設定
	void SetHomingTarget(Math::Vector2 taegetPos, float homingDelay);

	//回転設定
	float m_angle = 0.0f;
	float m_rotationSpeed = 0.0f;

	//座標変更
	void SetPos(Math::Vector2 pos);

	//画像の左右反転
	void SetFlip(bool flip);

	//座標を移動量だけ変更
	void MovePos(Math::Vector2 move);

	//外部からパーティクルの角度設定が可能になる
	void SetAngle(float angle);

	//クラス幅を変更
	void SetSize(float width, float height);

private:

	//座標
	Math::Vector2 m_pos;

	//テクスチャ
	KdTexture m_tex;

	//移動速度
	Math::Vector2 m_move;

	//初期移動速度
	Math::Vector2 m_initialMove;

	//追尾弾系＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝
	//追尾する敵の座標
	Math::Vector2 m_targetPos;

	//ホーミング速度
	float m_homingSpeed = 6.0f;

	//追尾開始までの時間
	float m_homingDelay = 30.0f;

	//追尾機能を使用するか
	bool m_isHoming = false;

	//透明度
	float m_alpha;

	//生存時間
	float m_life;

	//画像サイズ
	float m_width;
	float m_height;

	//画像の描画までの待ち時間
	float m_delay;

	//表示時間
	float m_maxLife;

	//フェードインに賭ける時間
	float m_fadeInTime;
	//フェードアウトに賭ける時間
	float m_fadeOutTime;

	//アニメーション

	//現在のアニメーションコマ
	int m_animationFram = 0;

	//コマ送りタイマー
	int m_animationTimer = 0;

	//コマを切り替える瞬間
	int m_animationInterval = 5;

	//アニメーションの総コマ数
	int m_frameCount = 1;

	//1コマの画像サイズ
	int m_frameWidth = 88;
	int m_frameHeight = 67;

	//アニメーションを使用するか
	bool m_isAnimation = false;

	//パーティクルが再生中かどうか
	bool m_isActive = false;

	//回転速度の設定
	void SetRotationSpeed(float speed)
	{
		m_rotationSpeed = speed;
	}

	//左右反転するか
	bool m_isFlip;

	//初期座標
	Math::Vector2 m_initialPos;

	//初期待ち時間
	float m_initialDelay = 0.0f;


};