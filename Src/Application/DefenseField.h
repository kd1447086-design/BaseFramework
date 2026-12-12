#pragma once

#include"main.h"

class DefenseField
{
public:
	//フィールド接地
	void Init(const Math::Vector2& pos, float radius, float duration, float defenseRate, int mapID);

	//更新
	void Update(float deltaTime);

	//有効か
	bool IsActive()const;

	//敵が範囲内にいるか
	bool Contains(const Math::Vector2& pos)const;

	//防御力倍率を取得
	float GetDefenseRate()const;

	//描画
	void Draw(const Math::Vector2& cameraPos);

	void Clear();

	int GetMapID()const;

private:
	//フィールドの位置
	Math::Vector2 m_Pos = { 0.0f,0.0f };

	//フィールドの範囲
	float m_Radius = 300.0f;

	//残り時間
	float m_RemainingTimer = 0.0f;

	//防御力の倍率
	float m_DefenseRate = 0.5f;

	//有効状態
	bool m_isActive = false;

	int m_MapID = -1;

};