#include "main.h"
#include "Scene.h"
#include"GaugeUI.h"
#include"GameMenu.h"
#include<Windows.h>

void Scene::Draw2D()
{
	m_effectmanager.Draw();
	m_map.Draw(m_currentMapID, m_cameraPos);
	m_player.Draw(m_cameraPos);
	if (m_currentMapID == 2)
	{
		// すべての敵を描画
		for (auto& enemy : m_enemy)
		{
			enemy->Draw(m_cameraPos);
		}
	}

	// 敵HPゲージの描画
	if (m_currentMapID == 2)
	{
		for (auto& gauge : m_enemyGauges)
		{
			gauge.Draw();
		}
	}

	hpGauge.Draw();
	mpGauge.Draw();
	m_gameMenu.Draw();

}

void Scene::Update()
{
	m_effectmanager.Update();
	m_map.Update();

	//マップごとの移動範囲を取得
	float left, right, bottom, top;
	m_map.GetMoveBounds(m_currentMapID, left, right, bottom, top);

	//プレイヤーに移動範囲を設定
	m_player.SetMoveBounds(left, right, bottom, top);

	m_player.Update();

	if (m_currentMapID == 2)
	{
		for (auto& enemy : m_enemy)
		{
			enemy->SetTarget(m_player.GetX(), m_player.GetY());
			enemy->Update(1.0f / 60.0f);
		}
	}

	// 敵HPゲージの位置を更新
	if (m_currentMapID == 2)
	{
		for (size_t i = 0; i < m_enemy.size(); i++)
		{
			float x = m_enemy[i]->GetX() - m_cameraPos.x;
			float y = m_enemy[i]->GetY() - m_cameraPos.y;

			m_enemyGauges[i].SetValue(m_enemy[i]->GetHP());
			m_enemyGauges[i].SetPosition(x, y + 40.0f);

			m_enemyGauges[i].Update();
		}
	}

	hpGauge.Update();
	mpGauge.Update();
	m_gameMenu.Update();

	//マップ接続判定
	for (const auto& connection : m_map.GetConnections())
	{
		//現在のマップと接続元が一致するか確認
		if (connection.fromMapID != m_currentMapID)continue;

		Math::Vector2 playerPos = m_player.GetPos();

		//接続範囲に入ったか確認
		if (playerPos.x >= connection.minX && playerPos.x <= connection.maxX && playerPos.y >= connection.minY && playerPos.y <= connection.maxY)
		{
			//マップ切り替え
			m_currentMapID = connection.toMapID;

			//移動先の出現座標へ移動
			m_player.SetPos(connection.spawnPos);

			//移動先マップの範囲を再設定
			m_map.GetMoveBounds(m_currentMapID, left, right, bottom, top);
			m_player.SetMoveBounds(left, right, bottom, top);

			break;
		}
	}
	//カメラ　プレイヤー追従
	m_cameraPos = m_player.GetPos();
}

void Scene::Init()
{
	OutputDebugStringA("Scene Init Start\n");

	charaTex.Load("player.png");
	OutputDebugStringA("Player Texture Loaded\n");

	m_effectmanager.Init();
	OutputDebugStringA("Effect Manager Initialized\n");

	m_map.Init();
	OutputDebugStringA("Map Initialized\n");

	m_player.Init();
	OutputDebugStringA("Player Initialized\n");

	// 画像の読み込み処理
	charaTex.Load("player.png");

	m_effectmanager.Init();
	m_map.Init();
	m_player.Init();
	//初期マップの移動範囲を設定
	float left, right, bottom, top;

	m_map.GetMoveBounds(m_currentMapID, left, right, bottom, top);

	m_player.SetMoveBounds(left, right, bottom, top);

	// 敵の生成
	m_enemy.clear();

	m_enemy.push_back(std::make_unique<Enemy>());
	m_enemy.back()->Init(-300.0f, 0.0f);

	m_enemy.push_back(std::make_unique<Enemy>());
	m_enemy.back()->Init(300.0f, 0.0f);

	// 敵HPゲージの初期化
	m_enemyGauges.clear();

	for (auto& enemy : m_enemy)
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
	mpGauge.SetMaxValue(80);
	mpGauge.SetValue(80);
	mpGauge.SetPosition(-490.0f, 282.0f);
	mpGauge.SetSize(240.0f, 18.0f);
	mpGauge.SetColor(Math::Color(0.0f, 0.3f, 1.0f, 1.0f));
	mpGauge.SetDamageEffect(false);

	m_gameMenu.Init();
}

void Scene::Release()
{
	// 画像の解放処理
	charaTex.Release();

	m_effectmanager.Release();
	m_map.Release();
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
