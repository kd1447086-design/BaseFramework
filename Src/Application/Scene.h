#pragma once
#include<vector>
#include<memory>

#include "effectmanager.h"
#include "map.h"
#include "Player.h"
#include "GaugeUI.h"
#include "Enemy.h"
#include "GameMenu.h"
#include "Party.h"
#include "DefenseField.h"
#include "Projectile.h"
#include "GameClearUI.h"
#include "GameOverUI.h"
#include "SkillChangeUI.h"
#include "TitleUI.h"

class Scene
{
private:

	// テクスチャ ・・・ 画像データ
	KdTexture charaTex;

	// 行列 ・・・ 座標などの情報
	Math::Matrix matrix;

	EffectManager m_effectmanager;

	Map m_map;

	//現在のmapID
	int m_currentMapID = 0;

	//仮カメラ座標
	Math::Vector2 m_cameraPos = { 0,0 };

	//プレイヤー
	Party m_party;

	//現在操作しているキャラクター
	Player* m_controlledPlayer = nullptr;

	std::vector<std::unique_ptr<Enemy>> m_enemy;

	//飛び道具変数の管理
	std::vector<std::unique_ptr<Projectile>>m_projectile;

	// 敵HPゲージの管理
	std::vector<GaugeUI> m_enemyGauges;

	//マップごとの敵生成済みフラグ
	std::vector<bool> m_mapEnemiesSpawned = std::vector<bool>(12, false);

	GaugeUI hpGauge;
	GaugeUI mpGauge;

	//防御力ダウンフィールド
	DefenseField m_defenseField;

	//マップごとの敵生成
	void SpawnEnemies(int mapID);

	//敵HPゲージ生成
	void CreateEnemyGauge(Enemy* enemy);

	SkillChangeUI m_skillChangeUI;

	TitleUI m_TitleUI;

	//タイトル画面を表示しているか
	bool m_isTitle = true;

	//通常攻撃の再生状態
	bool m_wasPlayerAttackActive = false;

	//パリィ成功エフェクト
	bool m_isParryEffectPlaying = false;
	float m_parryEffectTimer = 0.0f;
	Math::Vector2 m_parryEffectPos = { 0, 0 };
	KdTexture m_parryEffectTex;

	//水属性スキルのエフェクト
	bool m_isWaterEffectPlaying = false;
	float m_waterEffectTimer = 0.0f;
	float m_waterEffectDuration = 0.8f;

	std::vector<Math::Vector2> m_waterEffectPositions;

	SkillID m_waterEffectSkillID = SkillID::None;

	KdTexture m_waterEffectTex;
	KdTexture m_waterBlastEffectTex;

public:

	// 初期設定
	void Init();

	// 解放
	void Release();

	// 更新処理
	void Update();

	// 描画処理
	void Draw2D();

	// GUI処理
	void ImGuiUpdate();

	Player* GetControlledPlayer()
	{
		return m_controlledPlayer;
	}

private:

	Scene() {}

	//ゲームメニュー
	GameMenu m_gameMenu;

	// ゲームオーバー画面
	GameOverUI m_gameOverUI;

	// ゲームクリア画面
	GameClearUI m_gameClearUI;

	// ゲームオーバー中か
	bool m_isGameOver = false;

	// ゲームクリア中か
	bool m_isGameClear = false;
	
	//スキル変更画面
	SkillChangeUI m_SkillChangeUI;

	//スキル変更画面を開いているか
	bool m_isSkillChange = false;

public:
	static Scene& GetInstance()
	{
		static Scene instance;
		return instance;
	}

	void DrawTransition(int mapID, const Math::Vector2& cameraPos)
	{
		m_map.DrawTransition(mapID, cameraPos);
	}

};

#define SCENE Scene::GetInstance()
