#include "main.h"
#include "Scene.h"
#include "GaugeUI.h"
#include "GameMenu.h"
#include "Player.h"
#include "GameOverUI.h"
#include "GameClearUI.h"
#include "TitleUI.h"

#include <Windows.h>
#include <cmath>

void Scene::Draw2D()
{
	m_TitleUI.Draw();

	m_effectmanager.Draw();
	m_map.Draw(m_currentMapID, m_cameraPos);

	//デバッグ用の接続扉を描画
	m_map.DrawTransition(m_currentMapID, m_cameraPos);

	//防御力ダウンフィールドの描画
	if (m_defenseField.IsActive() && m_defenseField.GetMapID() == m_currentMapID)
	{
		m_defenseField.Draw(m_cameraPos);
	}
	//飛び道具の描画
	for (auto& projectile : m_projectile)
	{
		projectile->Draw(m_cameraPos);
	}
	m_controlledPlayer->Draw(m_cameraPos);

	//現在のマップにいる敵だけ描画
	for (auto& enemy : m_enemy)
	{
		if (enemy->GetMapID() != m_currentMapID)continue;
		if (enemy->GetHP() <= 0)continue;

		enemy->Draw(m_cameraPos);
	}

	//現在のマップにいる敵のHPゲージだけ描画
	for (size_t i = 0; i < m_enemy.size(); i++)
	{
		if (m_enemy[i]->GetMapID() != m_currentMapID)continue;
		if (m_enemy[i]->GetHP() <= 0)continue;

		m_enemyGauges[i].Draw();
	}

	// ゲームオーバー画面
	if (m_isGameOver)
	{
		m_gameOverUI.Draw();
	}

	// ゲームクリア画面
	else if (m_isGameClear)
	{
		m_gameClearUI.Draw();
	}

	// スキル変更画面
	else if (m_isSkillChange)
	{
		m_SkillChangeUI.Draw(*m_controlledPlayer);
	}

	// 通常プレイ中
	else
	{
		hpGauge.Draw();
		mpGauge.Draw();
		m_gameMenu.Draw();
	}
}

void Scene::Update()
{
	m_TitleUI.Update();

	// プレイヤーのHPが0になったらゲームオーバー
	if (!m_isGameOver && m_controlledPlayer->GetHP() <= 0)
	{
		m_isGameOver = true;
	}

	// ゲームオーバー中
	if (m_isGameOver)
	{
		m_gameOverUI.Update();

		if (m_gameOverUI.IsDecisionRequested())
		{
			int selectIndex = m_gameOverUI.GetSelectIndex();

			// 0：リトライ
			// 1：タイトルへ
			// 選択処理は後で実装
		}

		return;
	}

	// ゲームクリア中
	if (m_isGameClear)
	{
		m_gameClearUI.Update();
		return;
	}
	//===================================
//スキル変更画面
//===================================

// Kキーでスキル変更画面を開く
	if (!m_isSkillChange && (GetAsyncKeyState('K') & 0x0001))
	{
		m_isSkillChange = true;
		m_SkillChangeUI.Open();
	}

	//スキル変更画面を開いている間
	if (m_isSkillChange)
	{
		m_SkillChangeUI.Update(*m_controlledPlayer);

		//画面が閉じられたら通常プレイに戻る
		if (!m_SkillChangeUI.IsOpen())
		{
			m_isSkillChange = false;
		}

		//通常のゲーム処理を停止
		return;
	}

	m_effectmanager.Update();
	m_map.Update();

	//マップごとの移動範囲を取得
	float left, right, bottom, top;
	m_map.GetMoveBounds(m_currentMapID, left, right, bottom, top);

	//プレイヤーに移動範囲を設定
	m_controlledPlayer->SetMoveBounds(left, right, bottom, top);

	m_controlledPlayer->Update();

	//飛び道具の生成要求
	Math::Vector2 projectileDirection;
	int projectileDamage = 0;
	SkillElement projectileElement = SkillElement::None;

	//エリアヒール要求
	if (m_controlledPlayer->ConsumeAreaHealRequest())
	{
		//戦闘メンバー全員を回復
		for (int i = 0; i < m_party.GetBattleMemberCount(); i++)
		{
			Player* member = m_party.GetBattleMember(i);

			if (member == nullptr)continue;
			
			//最大HPの３０％を回復
			int healAmount = static_cast<int>(member->GetMaxHP() * 0.3f);

			member->Heal(healAmount);

		}
	}

	float projectileSize =     16.0f;
	float projectileLifeTime = 3.0f;
	bool projectilePiercing =  false;

	if (m_controlledPlayer->ConsumeProjectileRequest(projectileDirection, projectileDamage, projectileElement, projectileSize, projectileLifeTime, projectilePiercing))
	{
		OutputDebugStringA("Projectile Created!\n");

		//弾を要求
		auto projectile = std::make_unique<Projectile>();

		projectile->Init(m_controlledPlayer->GetPos(), projectileDirection, projectileDamage, projectileElement, projectileSize, projectileLifeTime, projectilePiercing);

		m_projectile.push_back(std::move(projectile));
	}

	//土属性・前方範囲攻撃
	int earthDamage = 0;
	SkillElement earthElement = SkillElement::None;
	float earthRange = 0.0f;

	if (m_controlledPlayer->ConsumeEarthAttackRequest(earthDamage, earthElement, earthRange))
	{
		OutputDebugStringA("Earth Attack Received!\n");

		Math::Vector2 playerPos = m_controlledPlayer->GetPos();

		//プレイヤーの向きを取得
		int direction = m_controlledPlayer->GetDirection();

		//攻撃範囲の横幅
		float sideRange = earthRange * 0.5f;

		char debug[256];

		sprintf_s(
			debug,
			"Player(%.1f, %.1f) Direction:%d Damage:%d Range:%.1f\n",
			playerPos.x,
			playerPos.y,
			direction,
			earthDamage,
			earthRange
		);

		OutputDebugStringA(debug);

		for (auto& enemy : m_enemy)
		{
			if (enemy->GetHP() <= 0)continue;
			
			Math::Vector2 enemyPos = enemy->GetPos();

			float dx = enemyPos.x - playerPos.x;
			float dy = enemyPos.y - playerPos.y;

			float forward = 0.0f;
			float side = 0.0f;

			//向きに応じて前方距離と横方向距離を計算
			switch (direction)
			{
			case 0:

				//上
				forward = dy;
				side = dx;

				break;

			case 1:

				//下
				forward = -dy;
				side = dx;

				break;

			case 2:

				//左
				forward = -dx;
				side = dy;

				break;

			case 3:

				//右
				forward = dx;
				side = dy;

				break;
			}

			//前方範囲内に敵がいるか確認
			if (forward <= 0.0f || forward > earthRange)
				continue;

			if (std::abs(side) > sideRange)
				continue;

			//防御力を考慮したダメージ
			int damage = earthDamage - enemy->GetDefensePower();

			if (damage < 1)damage = 1;
				
			//泥沼反応
			bool muddySwamp = enemy->CheckMuddySwampReaction(earthElement, 3.0f);

			//属性反応
			int reactionDamage = 0;

			if (!muddySwamp)
			{
				reactionDamage = enemy->CheckElementReaction(earthElement);
				if (reactionDamage == 0)
				{
					enemy->ApplyElement(earthElement);
				}
			}

			enemy->TakeDamage(damage + reactionDamage);

			OutputDebugStringA("Earth Attack Hit!\n");

			
		}

		OutputDebugStringA("Earth Attack Requested\n");
	}

	//飛び道具の更新
	for (auto& projectile : m_projectile)
	{
		projectile->Update(1.0f / 60.0f);
	}

	//防御力ダウンフィールドの設置要求
	float fieldDuration = 0.0f;

	if (m_controlledPlayer->ConsumeDefenseDownRequest(fieldDuration))
	{
		m_defenseField.Init(m_controlledPlayer->GetPos(), 300.0f, fieldDuration, 0.5f, m_currentMapID);
	}

	//フィールドの時間更新
	m_defenseField.Update(1.0f / 60.0f);

	for (auto& enemy : m_enemy)
	{
		if (enemy->GetMapID() != m_currentMapID)continue;
		if (enemy->GetHP() <= 0)continue;

		enemy->SetMoveBounds(left, right, bottom, top);

		enemy->SetTarget(
			m_controlledPlayer->GetX(),
			m_controlledPlayer->GetY()
		);

		enemy->Update(1.0f / 60.0f);
	}
	//水属性の全体攻撃要求
	int allEnemyDamage = 0;
	SkillElement allEnemyElement = SkillElement::None;

	if (m_controlledPlayer->ConsumeAllEnemyAttackRequest(allEnemyDamage, allEnemyElement))
	{
		//生存している敵全員に攻撃
		for (auto& enemy : m_enemy)
		{
			if (enemy->GetMapID() != m_currentMapID)continue;
			if (enemy->GetHP() <= 0)continue;
				
			//防御力を考慮したダメージ計算
			int damage = allEnemyDamage - enemy->GetDefensePower();

			if (damage < 1)damage = 1;
			
			//感電反応
			bool shocked = enemy->CheckShockReaction(allEnemyElement, 2.0f);

			//凍結反応
			bool froze = false;

			if (!shocked)
			{
				froze = enemy->CheckFreezeReaction(allEnemyElement, 3.0f);
			}

			int reactionDamage = 0;

			if (!shocked && !froze)
			{
				reactionDamage = enemy->CheckElementReaction(allEnemyElement);

				if (reactionDamage == 0)
				{
					enemy->ApplyElement(allEnemyElement);
				}
			}

			//通常ダメージと反応ダメージを合算
			int totalDamage = damage + reactionDamage;

			enemy->TakeDamage(totalDamage);
				
		}
	}

	//飛び道具と敵の当たり判定
	for (auto& projectile : m_projectile)
	{
		//既に消滅している弾はスキップ
		if (!projectile->IsActive())continue;
		for (auto& enemy : m_enemy)
		{
			//倒れている間はスキップ
			if (enemy->GetHP() <= 0)continue;

			//既にこの弾が命中した敵ならスキップ
			if (projectile->HasHit(enemy.get()))continue;

			//弾と敵の本体が接触したか確認
			if (projectile->GetHitBox().Intersects(enemy->GetBodyHitBox()))
			{
				//防御力を考慮したダメージ計算
				int damage = projectile->GetDamage() - enemy->GetDefensePower();
				if (damage < 1)damage = 1;
					
				//感電反応
				bool shocked = enemy->CheckShockReaction(projectile->GetElement(), 2.0f);
					
				//凍結反応
				bool froze = false;

				if (!shocked)
				{
					froze = enemy->CheckFreezeReaction(projectile->GetElement(), 3.0f);
				}

				//元素反応を判定
				int reactionDamage = 0;

				if (!shocked && !froze)
				{
					reactionDamage = enemy->CheckElementReaction(projectile->GetElement());

					if (reactionDamage == 0)
					{
						enemy->ApplyElement(projectile->GetElement());
					}
				}

				//通常ダメージと反応ダメージを合算する
				int totalDamage = damage + reactionDamage;

				//ダメージ処理は１回だけ
				enemy->TakeDamage(totalDamage);
					
				//命中した敵を記録
				projectile->registerHit(enemy.get());

				//貫通しない弾なら消滅
				if (!projectile->IsPiercing())
				{
					//命中した敵を消滅
					projectile->Destroy();

					//１発の弾は１体にしか当たらない
					break;
				}
			}
		}
	}

	//終了した弾を削除
	for (int i = static_cast<int>(m_projectile.size()) - 1; i >= 0; i--)
	{
		if (!m_projectile[i]->IsActive())
		{
			m_projectile.erase(m_projectile.begin() + i);
		}
	}

	//防御力ダウンフィールドの更新
	m_defenseField.Update(1.0f / 60.0f);

	//フィールド内にいる敵の防御力を下げる
	for (auto& enemy : m_enemy)
	{
		//別マップの敵は防御力を元に戻す
		if (enemy->GetMapID() != m_currentMapID)
		{
			enemy->ResetDefense();
			continue;
		}

		if (enemy->GetHP() <= 0)
		{
			enemy->ResetDefense();
			continue;
		}

		Math::Vector2 enemyPos = enemy->GetPos();

		if (m_defenseField.IsActive()&&m_defenseField.Contains(enemyPos))
		{
			enemy->ApplyDefenseDown(m_defenseField.GetDefenseRate());
		}
		else
		{
			enemy->ResetDefense();
		}
	}

	//プレイヤーの攻撃と敵の当たり判定
	m_controlledPlayer->GetAttackHitBox();

	const HitBox& playerAttack = m_controlledPlayer->GetAttackHitBox();

	if (playerAttack.IsActive())
	{
		for (size_t i = 0; i < m_enemy.size(); i++)
		{
			//現在のマップにいない敵はスキップ
			if (m_enemy[i]->GetMapID() != m_currentMapID)
				continue;

			//敵がすでに倒れていたらスキップ
			if (m_enemy[i]->GetHP() <= 0)
				continue;

			//今回の攻撃で既に当たっていたらスキップ
			int targetID = static_cast<int>(i);

			if (!m_controlledPlayer->CanHitTarget(targetID))
				continue;
			
			//敵の本体と攻撃判定が重なっているか確認
			if (playerAttack.Intersects(m_enemy[i]->GetBodyHitBox()))
			{
				//敵の防御力を考慮したダメージ計算
				int damage = 10 - m_enemy[i]->GetDefensePower();

				if (damage < 1)
				{
					damage = 1;
				}

				m_enemy[i]->TakeDamage(damage);

				//今回の攻撃で「当たった敵として登録
				m_controlledPlayer->RegisterHitTarget(targetID);
			}
		}
	}
	//敵の攻撃とプレイヤーの防御・パリィ判定
	for (auto& enemy : m_enemy)
	{
		//現在のマップにいない敵はスキップ
		if (enemy->GetMapID() != m_currentMapID)continue;

		//倒れている敵はスキップ
		if (enemy->GetHP() <= 0)continue;

		//すでに今回の攻撃でダメージ判定済みならスキップ
		if (enemy->HasDamagedPlayer())
			continue;

		//敵の攻撃判定が有効でなければスキップ
		const HitBox& enemyAttack = enemy->GetAttackHitBox();

		if (!enemyAttack.IsActive())
			continue;

		//パリィ判定
		if (m_controlledPlayer->GetParryHitBox().Intersects(enemyAttack))
		{
			//ダメージ無効
			enemy->SetHasDamagedPlayer(true);
				continue;
		}
		//防御判定
		if (m_controlledPlayer->GetDefenseHitBox().Intersects(enemyAttack))
		{
			m_controlledPlayer->TakeDamage(enemy->GetAttackPower());

			enemy->SetHasDamagedPlayer(true);
			continue;
		}
		//通常の本体判定
		if (m_controlledPlayer->GetBodyHitBox().Intersects(enemyAttack))
		{
			m_controlledPlayer->TakeDamage(enemy->GetAttackPower());

			enemy->SetHasDamagedPlayer(true);
		}
	}
	

	// 敵HPゲージの位置を更新
	//HPが０になった敵を削除
	for (int i = static_cast<int>(m_enemy.size()) - 1; i >= 0; i--)
	{
		if (m_enemy[i]->GetHP() <= 0)
		{
			//デバッグ確認
			char def[128];
			sprintf_s(def,
				"Enemy Size : %d / Gauge Size : %d / Index : %d\n",
				(int)m_enemy.size(),
				(int)m_enemyGauges.size(),
				i);

			OutputDebugStringA(def);

			m_enemyGauges.erase(m_enemyGauges.begin() + i);
			m_enemy.erase(m_enemy.begin() + i);
		}
	}

	//敵HPゲージ更新
	for (size_t i = 0; i < m_enemy.size(); i++)
	{
		//現在のマップにいない敵はスキップ
		if (m_enemy[i]->GetMapID() != m_currentMapID)continue;

		float x = m_enemy[i]->GetX() - m_cameraPos.x;
		float y = m_enemy[i]->GetY() - m_cameraPos.y;

		m_enemyGauges[i].SetValue(m_enemy[i]->GetHP());
		m_enemyGauges[i].SetPosition(x, y + 40.0f);

		m_enemyGauges[i].Update();
	}

	//HPゲージ
	hpGauge.SetValue(m_controlledPlayer->GetHP());
	hpGauge.Update();
	//MPゲージ
	mpGauge.SetValue(m_controlledPlayer->GetMP());
	mpGauge.Update();

	//ゲームメニュー
	m_gameMenu.Update();

	//マップ接続判定
	Math::Vector2 playerPos = m_controlledPlayer->GetPos();

	int nextMapID = m_currentMapID;
	Math::Vector2 spawnPos;

	//マップ移動判定
	if (m_map.CheckTransition(m_currentMapID, playerPos, nextMapID, spawnPos))
	{
		//マップが変わるとフィールド削除
		m_defenseField.Clear();

		//マップが変わると弾も削除
		m_projectile.clear();

		//マップ切り替え
		m_currentMapID = nextMapID;

		//移動先マップの敵を生成
		SpawnEnemies(m_currentMapID);

		//移動先の出現座標へ移動
		m_controlledPlayer->SetPos(spawnPos);

		//移動先マップの範囲を再設定
		m_map.GetMoveBounds(m_currentMapID, left, right, bottom, top);
		m_controlledPlayer->SetMoveBounds(left, right, bottom, top);
	}
	//カメラ　プレイヤー追従
	m_cameraPos = m_controlledPlayer->GetPos();
}

//===================================
//敵HPゲージ生成
//===================================
void Scene::CreateEnemyGauge(Enemy* enemy)
{
	GaugeUI gauge;

	gauge.Init();
	gauge.SetMaxValue(enemy->GetMaxHP());
	gauge.SetValue(enemy->GetHP());
	gauge.SetSize(100.0f, 10.0f);
	gauge.SetColor(Math::Color(1.0f, 0.0f, 0.0f, 1.0f));
	gauge.SetDamageEffect(true);

	m_enemyGauges.push_back(std::move(gauge));
}

//===================================
//マップごとの敵生成
//===================================
void Scene::SpawnEnemies(int mapID)
{
	//マップIDの確認
	if (mapID < 0 || mapID >= 12)return;

	//すでに生成済みなら何もしない
	if (m_mapEnemiesSpawned[mapID])return;

	//生成済みにする
	m_mapEnemiesSpawned[mapID] = true;

	//敵を生成する
	auto addEnemy = [&](float x, float y)
		{
			auto enemy = std::make_unique<Enemy>();

			enemy->Init(x, y);
			enemy->SetMapID(mapID);

			CreateEnemyGauge(enemy.get());

			m_enemy.push_back(std::move(enemy));
		};

	switch (mapID)
	{
	case 1:
		//安全地帯
		break;

	case 2:
		addEnemy(-900.0f, 0.0f);
		addEnemy(-300.0f, 0.0f);
		addEnemy(300.0f, 0.0f);
		addEnemy(900.0f, 0.0f);
		break;

	case 3:
		addEnemy(-1000.0f, -300.0f);
		addEnemy(-400.0f, 300.0f);
		addEnemy(400.0f, -300.0f);
		addEnemy(1000.0f, 300.0f);
		break;

	case 4:
		addEnemy(-600.0f, 300.0f);
		addEnemy(0.0f, -300.0f);
		addEnemy(600.0f, 300.0f);
		break;

	case 5:
		addEnemy(-400.0f, 0.0f);
		addEnemy(0.0f, 200.0f);
		addEnemy(400.0f, 0.0f);
		break;

	case 6:
		addEnemy(-1200.0f, -500.0f);
		addEnemy(-600.0f, 300.0f);
		addEnemy(0.0f, -300.0f);
		addEnemy(600.0f, 300.0f);
		addEnemy(1200.0f, -500.0f);
		break;

	case 7:
		addEnemy(-1000.0f, 500.0f);
		addEnemy(-300.0f, -300.0f);
		addEnemy(300.0f, 300.0f);
		addEnemy(1000.0f, -500.0f);
		break;

	case 8:
		addEnemy(-250.0f, 0.0f);
		addEnemy(250.0f, 0.0f);
		break;

	case 9:
		addEnemy(-1200.0f, 600.0f);
		addEnemy(-600.0f, -400.0f);
		addEnemy(0.0f, 400.0f);
		addEnemy(600.0f, -400.0f);
		addEnemy(1200.0f, 600.0f);
		break;

	case 10:
		addEnemy(-700.0f, 400.0f);
		addEnemy(-300.0f, -400.0f);
		addEnemy(300.0f, 400.0f);
		addEnemy(700.0f, -400.0f);
		break;

	default:
		break;
	}
}

void Scene::Init()
{
	m_TitleUI.Init();

	m_party.Init();

	//主人公を操作対象にする
	m_controlledPlayer = m_party.GetBattleMember(0);

	OutputDebugStringA("Scene Init Start\n");

	charaTex.Load("player.png");
	OutputDebugStringA("Player Texture Loaded\n");

	m_effectmanager.Init();
	OutputDebugStringA("Effect Manager Initialized\n");

	m_map.Init();
	OutputDebugStringA("Map Initialized\n");

	OutputDebugStringA("Player Initialized\n");

	// 画像の読み込み処理
	charaTex.Load("player.png");

	m_effectmanager.Init();
	m_map.Init();
	//初期マップの移動範囲を設定
	float left, right, bottom, top;

	m_map.GetMoveBounds(m_currentMapID, left, right, bottom, top);

	m_controlledPlayer->SetMoveBounds(left, right, bottom, top);

	//敵の初期化
	m_enemy.clear();
	m_enemyGauges.clear();

	//初期マップの敵を生成
	SpawnEnemies(m_currentMapID);

	// HPゲージ
	hpGauge.Init();
	hpGauge.SetMaxValue(100);
	hpGauge.SetValue(100);
	hpGauge.SetPosition(-490.0f, 310.0f);
	hpGauge.SetSize(240.0f, 18.0f);
	hpGauge.SetColor(Math::Color(0.0f, 1.0f, 0.0f, 1.0f));
	hpGauge.SetDamageEffect(true);

	// MPゲージ
	mpGauge.Init();
	mpGauge.SetMaxValue(m_controlledPlayer->GetMaxMP());
	mpGauge.SetValue(m_controlledPlayer->GetMP());
	mpGauge.SetPosition(-490.0f, 282.0f);
	mpGauge.SetSize(240.0f, 18.0f);
	mpGauge.SetColor(Math::Color(0.0f, 0.3f, 1.0f, 1.0f));
	mpGauge.SetDamageEffect(false);

	m_gameMenu.Init();
	m_gameOverUI.Init();
	m_gameClearUI.Init();

	// 状態を初期化
	m_isGameOver = false;
	m_isGameClear = false;

}

void Scene::Release()
{
	m_TitleUI.Release();

	// 画像の解放処理
	charaTex.Release();

	m_effectmanager.Release();
	m_map.Release();
	m_gameMenu.Release();
	m_gameOverUI.Release();
	m_gameClearUI.Release();

}

void Scene::ImGuiUpdate()
{
	return;

	ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiSetCond_Once);
	ImGui::SetNextWindowSize(ImVec2(200, 100), ImGuiSetCond_Once);

	// デバッグウィンドウ
	if (ImGui::Begin("Debug Window"))
	{
		ImGui::Text("FPS : %d", APP.m_fps);
	}
	ImGui::End();
}
