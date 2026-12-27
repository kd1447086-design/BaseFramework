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
	//水属性スキルのエフェクト
	if (m_isWaterEffectPlaying)
	{
		for (const auto& effectPos : m_waterEffectPositions)
		{
			int x = static_cast<int>(effectPos.x - m_cameraPos.x);
			int y = static_cast<int>(effectPos.y - m_cameraPos.y);

			//流撃
			if (m_waterEffectSkillID == SkillID::Water)
			{
				SHADER.m_spriteShader.DrawTex(
					&m_waterEffectTex,
					x, y,
					154, 295
				);
			}
			//ウォーターブラスト
			else if (m_waterEffectSkillID == SkillID::WaterBlast)
			{
				SHADER.m_spriteShader.DrawTex(
					&m_waterBlastEffectTex,
					x, y,
					244, 176
				);
			}
		}
	}
	//タイトル画面
	if (m_isTitle)
	{
		m_TitleUI.Draw();
		return;
	}

	m_map.Draw(m_currentMapID, m_cameraPos);
	m_effectmanager.Draw();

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
	//水属性スキルのエフェクト
	if (m_isWaterEffectPlaying)
	{
		for (const auto& effectPos : m_waterEffectPositions)
		{
			int x = static_cast<int>(effectPos.x - m_cameraPos.x);
			int y = static_cast<int>(effectPos.y - m_cameraPos.y);

			//流撃
			if (m_waterEffectSkillID == SkillID::Water)
			{
				SHADER.m_spriteShader.DrawTex(
					&m_waterEffectTex,
					x, y,
					154, 295
				);
			}
			//ウォーターブラスト
			else if (m_waterEffectSkillID == SkillID::WaterBlast)
			{
				SHADER.m_spriteShader.DrawTex(
					&m_waterBlastEffectTex,
					x, y,
					244, 176
				);
			}
		}
	}
	//パリィ成功エフェクト
	if (m_isParryEffectPlaying)
	{
		//現在のコマ番号（0～7）
		int frame = static_cast<int>(m_parryEffectTimer / 0.05f);

		if (frame > 7) frame = 7;

		//4列×2行の画像から表示範囲を計算
		int col = frame % 4;
		int row = frame / 4;

		Math::Rectangle srcRect;
		srcRect.x = col * 384;
		srcRect.y = row * 512;
		srcRect.width = 384;
		srcRect.height = 512;

		//プレイヤーの位置に表示
		SHADER.m_spriteShader.DrawTex(
			&m_parryEffectTex,
			(int)(m_parryEffectPos.x - m_cameraPos.x),
			(int)(m_parryEffectPos.y - m_cameraPos.y),
			240, 320,
			&srcRect
		);
	}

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
	else if (m_isAttributeChange)
	{
		m_AttributeChangeUI.Draw(*m_controlledPlayer);
	}

	// 通常プレイ中
	else
	{
		hpGauge.Draw();
		mpGauge.Draw();
		m_gameMenu.Draw();

		//属性変更クールタイム表示
		float remaining = m_controlledPlayer->GetAttributeChangeCooldownTimer();
	
		float duration = m_controlledPlayer->GetAttributeChangeCooldownDuration();
	
		if (remaining > 0.0f)
		{
			//残り時間
			char cooldownText[64];
			sprintf_s(cooldownText, "ATTRIBUTE CHANGE : %.1fs", remaining);
			SHADER.m_spriteShader.DrawString(-100, 330, cooldownText, Math::Color(1, 0.7f, 0.2f, 1));

			//ゲージの割合
			float rate = 0;
			if (duration > 0.0f)
			{
				rate = remaining / duration;
			}

			if (rate < 0.0f)rate = 0.0f;
			if (rate > 1.0f)rate = 1.0f;

			//ゲージ背景色
			Math::Color bgColor(0.15f, 0.15f, 0.15f, 0.0f);

			//ゲージ本体色
			Math::Color gaugeColor(1.0f, 0.6f, 0.1f, 0.5f);

			//ゲージ背景
			SHADER.m_spriteShader.DrawBox(0, 305, 200, 12, &bgColor);

			//ゲージ本体
			SHADER.m_spriteShader.DrawBox(0, 305, 200.0f * rate, 8, &gaugeColor);

		}
		else
		{
			SHADER.m_spriteShader.DrawString(-100, 330, "ATTRIBUTE : READY", Math::Color(0.3f, 1, 0.5f, 1));
		}

	}
}

void Scene::Update()
{
	//タイトル画面中
	if (m_isTitle)
	{
		m_TitleUI.Update();

		//決定されたらタイトル画面を終了
		if (m_TitleUI.IsDecisionRequested())
		{
			int selectIndex = m_TitleUI.GetSelectIndex();

			//NEW GAME
			if (selectIndex == 0)
			{
				//タイトルの決定状態をリセット
				m_TitleUI.ResetDecisionRequest();

				//ゲーム全体を初期化
				Init();

				//タイトル画面を終了
				m_isTitle = false;

				return;
			}

			//QUIT
			else if (selectIndex == 2)
			{
				APP.End();
				m_TitleUI.ResetDecisionRequest();
				return;
			}
		}

		//タイトル画面中は本編の処理を停止
		return;
	}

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
			if (selectIndex == 0)
			{
				// 決定状態をリセット
				m_gameOverUI.ResetDecisionRequest();

				// ゲーム全体を初期化
				Init();

				// タイトル画面・ゲームオーバーを解除
				m_isTitle = false;
				m_isGameOver = false;

				return;
			}
			
			// 0：リトライ
			if (selectIndex == 0)
			{
				Init();

				m_isTitle = false;
				m_isGameOver = false;

				return;
			}

			// 1：タイトルへ
			if (selectIndex == 1)
			{
				m_isTitle = true;
				m_isGameOver = false;

				m_TitleUI.Init();

				m_gameOverUI.ResetDecisionRequest();
				m_gameOverUI.Init();

				return;
			}
			// 選択処理は後で実装
		}

		return;
	}

	// ゲームクリア中
	if (m_isGameClear)
	{
		m_gameClearUI.Update();

		if (m_gameClearUI.IsDecisionRequested())
		{
			int selectIndex = m_gameClearUI.GetSelectIndex();

			//RETURN TO TITLE ゲームクリアからタイトルへ
			if (selectIndex == 0)
			{
				m_gameClearUI.ResetDecisionRequest();

				m_isGameClear = false;
				m_isTitle = true;

				m_TitleUI.Init();

				return;
			}
		}

		return;
	}

	//ダッシュ中の砂埃
	if (m_controlledPlayer->IsDashingAndMoving())
	{
		Math::Vector2 pos = m_controlledPlayer->GetPos();

		m_effectmanager.PlayDashDust(pos.x - m_cameraPos.x, pos.y - m_cameraPos.y - 35.0f);
	}
	else
	{
		m_effectmanager.StopDashDust();
	}

	//===================================
	//属性変更画面
	//===================================

	// Xキーでスキル変更画面を開く
	if (!m_isAttributeChange && m_controlledPlayer->CanOpenAttributeChange() && (GetAsyncKeyState('X') & 0x0001))
	{
		m_isAttributeChange = true;
		m_AttributeChangeUI.Open();
	}



	//スキル変更画面を開いている間
	if (m_isAttributeChange)
	{
		m_AttributeChangeUI.Update(*m_controlledPlayer);

		//画面が閉じられたら通常プレイに戻る
		if (!m_AttributeChangeUI.IsOpen())
		{
			m_isAttributeChange = false;
		}

		//通常のゲーム処理を停止
		return;
	}

	//ゲームメニューの更新
	m_gameMenu.Update();

	//メニューを開いている間はゲーム内の時間を停止
	if (m_gameMenu.IsOpen())
	{
		return;
	}

	m_effectmanager.Update();
	m_map.Update();

	//パリィ成功エフェクトのアニメーション更新
	if (m_isParryEffectPlaying)
	{
		m_parryEffectTimer += 1.0f / 60.0f;

		//８コマ再生終了（２．０秒）
		if (m_parryEffectTimer >= 2.0f)
		{
			m_isParryEffectPlaying = false;
			m_parryEffectTimer = 0.0f;
		}
	}
	//水属性スキルのエフェクト更新
	if (m_isWaterEffectPlaying)
	{
		m_waterEffectTimer += 1.0f / 60.0f;

		if (m_waterEffectTimer >= m_waterEffectDuration)
		{
			m_isWaterEffectPlaying = false;
			m_waterEffectTimer = 0.0f;
			m_waterEffectSkillID = SkillID::None;
		}
	}
	//マップごとの移動範囲を取得
	float left, right, bottom, top;
	m_map.GetMoveBounds(m_currentMapID, left, right, bottom, top);

	//プレイヤーに移動範囲を設定
	m_controlledPlayer->SetMoveBounds(left, right, bottom, top);

	//メニューが閉じているときだけプレイヤーを操作
	if (!m_gameMenu.IsOpen())
	{
		m_controlledPlayer->Update();
	}
	// プレイヤーのダッシュ中は足元に砂埃を表示
	if (!m_gameMenu.IsOpen() && m_controlledPlayer->IsDashingAndMoving())
	{
		Math::Vector2 pos = m_controlledPlayer->GetPos();
	}
	else
	{
		m_effectmanager.StopDashDust();
	}
	//マップ１１の扉前に到達したらゲームクリア
	if (m_currentMapID == 11)
	{
		Math::Vector2 playerPos = m_controlledPlayer->GetPos();

		//扉前尾クリア判定エリア
		if (playerPos.x >= -40.0f && playerPos.x <= 40.0f && playerPos.y >= -40.0f && playerPos.y <= 40.0f)
		{
			m_isGameClear = true;
			return;
		}
	}

	//飛び道具の生成要求
	Math::Vector2 projectileDirection;
	int projectileDamage = 0;
	SkillElement projectileElement = SkillElement::None;
	SkillID projectileSkillID = SkillID::None;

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

	if (m_controlledPlayer->ConsumeProjectileRequest(
		projectileDirection,
		projectileDamage,
		projectileElement,
		projectileSkillID,
		projectileSize,
		projectileLifeTime,
		projectilePiercing)) 
	{
		OutputDebugStringA("Projectile Created!\n");

		//弾を要求
		auto projectile = std::make_unique<Projectile>();

		projectile->Init(
			m_controlledPlayer->GetPos(),
			projectileDirection,
			projectileDamage,
			projectileElement,
			projectileSkillID,
			projectileSize,
			projectileLifeTime,
			projectilePiercing
		);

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

	for (size_t i = 0; i < m_enemy.size(); i++)
	{
		auto& enemy = m_enemy[i];

		if (enemy->GetMapID() != m_currentMapID)continue;
		if (enemy->GetHP() <= 0)continue;
		
		float separationX = 0.0f;
		float separationY = 0.0f;

		Math::Vector2 enemyPos = enemy->GetPos();

		//他の敵との距離を調べる
		for (size_t j = 0; j < m_enemy.size(); j++)
		{
			if (i == j)continue;
			
			auto& other = m_enemy[j];

			if (other->GetMapID() != m_currentMapID)continue;
			if (other->GetHP() <= 0)continue;
			
			Math::Vector2 otherPos = other->GetPos();

			float dx = enemyPos.x - otherPos.x;
			float dy = enemyPos.y - otherPos.y;

			float distance = std::sqrt(dx * dx + dy * dy);

			//敵同士の最低距離
			float minDistance = 60.0f;

			//ボスが含まれる場合は間隔を広げる
			if (enemy->IsBoss() || other->IsBoss())
			{
				minDistance = 100.0f;
			}

			if (distance > 0.001f && distance < minDistance)
			{
				separationX += dx / distance;
				separationY += dy / distance;
			}
		}

		//分離方向を設定
		enemy->SetSeparationDirection(separationX, separationY);

		//敵にもマップの移動範囲を設定
		enemy->SetMoveBounds(left, right, bottom, top);

		enemy->SetTarget(m_controlledPlayer->GetX(), m_controlledPlayer->GetY());

		enemy->Update(1.0f / 60.0f);

	}


	//水属性の範囲攻撃要求
	int allEnemyDamage = 0;
	SkillElement allEnemyElement = SkillElement::None;
	SkillID allEnemySkillID = SkillID::None;
	float allEnemyRange = 0.0f;

	if (m_controlledPlayer->ConsumeAllEnemyAttackRequest(
		allEnemyDamage,
		allEnemyElement,
		allEnemySkillID,
		allEnemyRange))
	{
		//エフェクトの再生開始
		m_isWaterEffectPlaying = true;
		m_waterEffectTimer = 0.0f;
		m_waterEffectPositions.clear();
		m_waterEffectSkillID = allEnemySkillID;

		//プレイヤーの位置を取得
		Math::Vector2 playerPos = m_controlledPlayer->GetPos();

		//範囲内の敵に攻撃
		for (auto& enemy : m_enemy)
		{
			if (enemy->GetMapID() != m_currentMapID)continue;
			if (enemy->GetHP() <= 0)continue;

			//敵とプレイヤーの距離を計算
			Math::Vector2 enemyPos = enemy->GetPos();

			float dx = enemyPos.x - playerPos.x;
			float dy = enemyPos.y - playerPos.y;

			float distanceSquared = dx * dx + dy * dy;

			//攻撃範囲外ならスキップ
			if (distanceSquared > allEnemyRange * allEnemyRange)
				continue;
			m_waterEffectPositions.push_back(enemyPos);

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

	// 攻撃判定がONになった瞬間を検出
	if (playerAttack.IsActive() && !m_wasPlayerAttackActive)
	{
		// プレイヤーの位置を取得
		Math::Vector2 effectPos = m_controlledPlayer->GetPos();

		// 回転角度
		float angle = 0.0f;

		// 左右反転
		bool flip = false;

		// プレイヤーの向きに合わせて位置と角度を調整
		switch (m_controlledPlayer->GetDirection())
		{
		case 0: // 上
			effectPos.y += 45.0f;
			angle = 90.0f;
			break;

		case 1: // 下
			effectPos.y -= 45.0f;
			angle = -90.0f;
			break;

		case 2: // 左
			effectPos.x -= 45.0f;
			flip = true;
			angle = 0.0f;
			break;

		case 3: // 右
			effectPos.x += 45.0f;
			angle = 0.0f;
			break;
		}
		m_effectmanager.PlayNomalAttack(
			effectPos.x - m_cameraPos.x,
			effectPos.y - m_cameraPos.y,
			flip,
			angle,
			m_controlledPlayer->GetAttackComboStep()
		);
	}

	// 現在の攻撃状態を保存
	m_wasPlayerAttackActive = playerAttack.IsActive();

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

				//コンボ段階に応じた攻撃倍率
				float comboRate = 1.0f;

				switch (m_controlledPlayer->GetAttackComboStep())
				{
				case 1:
					comboRate = 1.0f;
					break;

				case 2:
					comboRate = 1.3f;
					break;

				case 3:
					comboRate = 1.8f;
					break;
				}

				//攻撃力と倍率からダメージ計算
				int baseDamage = static_cast<int>(
					m_controlledPlayer->GetAttack() * comboRate
					);

				//敵の防御力を考慮
				int damage = baseDamage - m_enemy[i]->GetDefensePower();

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
			//演出の再生位置を記録
			m_parryEffectPos = m_controlledPlayer->GetPos();

			//演出開始
			m_isParryEffectPlaying = true;
			m_parryEffectTimer = 0.0f;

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
			//ダメージ処理
			m_controlledPlayer->TakeDamage(enemy->GetAttackPower());

			//ノックバック方向を計算
			Math::Vector2 playerPos = m_controlledPlayer->GetPos();
			Math::Vector2 enemyPos = enemy->GetPos();

			float directionX = playerPos.x - enemyPos.x;
			float directionY = playerPos.y - enemyPos.y;

			m_controlledPlayer->StartKnockback(directionX, directionY);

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

	auto addBoss = [&](float x, float y)
		{
			auto boss = std::make_unique<Enemy>();

			boss->Init(x, y);
			boss->SetBoss(true);
			boss->SetMapID(mapID);

			CreateEnemyGauge(boss.get());

			m_enemy.push_back(std::move(boss));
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

		addBoss(500.0f, 0.0f);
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

		addBoss(500.0f, 0.0f);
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

		addBoss(500.0f, 0.0f);
		addBoss(700.0f, 0.0f);

		break;

	default:
		break;
	}
}

void Scene::Init()
{
	//初期マップに戻し、敵なども全初期化する
	m_currentMapID = 0;

	m_TitleUI.Init();

	m_party.Init();

	//主人公を操作対象にする
	m_controlledPlayer = m_party.GetBattleMember(0);

	OutputDebugStringA("Scene Init Start\n");

	charaTex.Load("プレイヤー画像.png");
	OutputDebugStringA("Player Texture Loaded\n");

	m_effectmanager.Init();
	OutputDebugStringA("Effect Manager Initialized\n");

	//パリィ成功エフェクト
	m_parryEffectTex.Load("texture/パリィ１.png");

	//水属性スキルのエフェクト
	m_waterEffectTex.Load("texture/プレイヤー攻撃画像/流撃.png");
	m_waterBlastEffectTex.Load("texture/プレイヤー攻撃画像/ウォーターブラスト.png");

	m_map.Init();
	OutputDebugStringA("Map Initialized\n");

	OutputDebugStringA("Player Initialized\n");

	//初期マップの移動範囲を設定
	float left, right, bottom, top;

	m_map.GetMoveBounds(m_currentMapID, left, right, bottom, top);

	m_controlledPlayer->SetMoveBounds(left, right, bottom, top);

	//敵の初期化
	m_enemy.clear();
	m_enemyGauges.clear();

	//敵の出現状態をリセット ※敵を倒しても新しく始めると復活する
	m_mapEnemiesSpawned.assign(12, false);

	//初期マップの敵を生成
	SpawnEnemies(m_currentMapID);

	//敵・敵ゲージ・飛び道具初期化
	m_enemy.clear();
	m_enemyGauges.clear();
	m_projectile.clear();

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
	m_isAttributeChange = false;
	m_wasPlayerAttackActive = false;
	m_isParryEffectPlaying = false;
	m_parryEffectTimer = 0.0f;
	m_parryEffectPos = { 0, 0 };
	m_isWaterEffectPlaying = false;
	m_waterEffectTimer = 0.0f;
	m_waterEffectPositions.clear();
	m_waterEffectSkillID = SkillID::None;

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
	m_parryEffectTex.Release();
	m_waterEffectTex.Release();
	m_waterBlastEffectTex.Release();

}

void Scene::ImGuiUpdate()
{
	return;

	ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiSetCond_Once);
	ImGui::SetNextWindowSize(ImVec2(200, 100), ImGuiSetCond_Once);

	//SetAnimation(15, 1.0f / 60.0f, false);
	if (ImGui::Begin("Debug Window"))
	{
		ImGui::Text("FPS : %d", APP.m_fps);
	}
	ImGui::End();
}
