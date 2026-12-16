#include"Src/Application/main.h"
#include"map.h"
#include<cstdlib>

void Map::Init()
{
	//各マップのサイズ設定
	SetMapSize(0, 20, 3);
	SetMapSize(1, 18, 2);
	SetMapSize(2, 30, 12);

	//マップ３以降テンプレ化
	SetMapSize(3, MapSizeType::L);
	SetMapSize(4, MapSizeType::M);
	SetMapSize(5, MapSizeType::S);
	SetMapSize(6, MapSizeType::L);
	SetMapSize(7, MapSizeType::L);
	SetMapSize(8, MapSizeType::XS);
	SetMapSize(9, MapSizeType::L);
	SetMapSize(10, MapSizeType::M);
	SetMapSize(11, MapSizeType::XXS);

	//１面==========================================================-

	//休眠カプセル
	sleep_pod1.Load("texture/研究所/保存カプセル１.png");
	sleep_pod2.Load("texture/研究所/保存カプセル２.png");
	sleep_pod3.Load("texture/研究所/保存カプセル３.png");
	sleep_pod4.Load("texture/研究所/保存カプセル４.png");
	sleep_pod5.Load("texture/研究所/保存カプセル５.png");
	sleep_pod6.Load("texture/研究所/保存カプセル６.png");
	sleep_pod7.Load("texture/研究所/保存カプセル７.png");
	sleep_pod8.Load("texture/研究所/保存カプセル８.png");
	sleep_pod9.Load("texture/研究所/保存カプセル９.png");
	sleep_pod10.Load("texture/研究所/保存カプセル１０.png");
	sleep_pod11.Load("texture/研究所/保存カプセル１１.png");
	sleep_pod12.Load("texture/研究所/保存カプセル１２.png");
	sleep_pod13.Load("texture/研究所/保存カプセル１３.png");
	sleep_pod14.Load("texture/研究所/保存カプセル１４.png");
	sleep_pod15.Load("texture/研究所/保存カプセル１５.png");
	sleep_pod16.Load("texture/研究所/保存カプセル１６.png");
	sleep_pod17.Load("texture/研究所/保存カプセル１７.png");
	sleep_pod18.Load("texture/研究所/保存カプセル１８.png");

	//延命装置


	//ゴミ・廃材系
	m_trash_bag_1.Load("texture/１面/ゴミ袋１.png");
	m_trash_bag_2.Load("texture/１面/ゴミ袋２.png");
	m_trash_bag_3.Load("texture/１面/ゴミ袋３.png");
	m_trash_bag_4.Load("texture/１面/ゴミ袋４.png");
	m_trash_bag_5.Load("texture/１面/ゴミ袋５.png");
	m_trash_bag_6.Load("texture/１面/ゴミ袋６.png");
	m_trash_pile.Load("texture/ごみの山.png");
	m_cardboard_box_1.Load("texture/１面/ダンボール１.png");
	m_cardboard_box_2.Load("texture/１面/ダンボール２.png");
	m_cardboard_box_3.Load("texture/１面/ダンボール３.png");
	m_cardboard_box_4.Load("texture/１面/ダンボール４.png");
	m_cardboard_box_5.Load("texture/１面/ダンボール５.png");
	m_cardboard_box_6.Load("texture/１面/ダンボール６.png");
	m_wooden_pallet.Load("texture/１面/スノコ.png");
	m_tire.Load("texture/１面/タイヤ.png");
	//キャンプ系
	m_tent.Load("texture/１面/テント.png");
	m_firewood.Load("texture/１面/キャンプファイヤーの薪.png");
	m_sleeping_bag.Load("texture/１面/寝袋.png");
	m_lantern.Load("texture/１面/ランタン.png");
	m_backpack.Load("texture/１面/荷物.png");
	m_cooking_pot.Load("texture/１面/鍋.png");
	m_campfire_lit.Load("texture/１面/焚火.png");
	m_campfire_unlit.Load("texture/１面/焚火　消火済み.png");

	m_rock_1.Load("texture/１面/岩１.png");
	m_rock_2.Load("texture/１面/岩２.png");
	m_rock_3.Load("texture/１面/岩３.png");
	m_rock_4.Load("texture/１面/岩４.png");
	m_rock_5.Load("texture/１面/岩５.png");
	m_rock_6.Load("texture/１面/岩６.png");
	m_rock_7.Load("texture/１面/岩７.png");
	//空き容器
	m_traffic_cone.Load("texture/カラーコーン.png");
	m_bucket_1.Load("texture/１面/バケツ１.png");
	m_bucket_2.Load("texture/１面/バケツ２.png");
	m_empty_bottle_1.Load("texture/１面/空きビン１.png");
	m_empty_bottle_2.Load("texture/１面/空きビン２.png");
	m_plastic_bottle.Load("texture/１面/空きペットボトル.png");
	m_empty_can.Load("texture/１面/空き缶.png");
	m_wooden_crate.Load("texture/１面/箱.png");
	//工業設備系
	m_arm.Load("texture/アーム.png");
	m_Barm.Load("texture/ボロボロのアーム.png");
	m_Karm.Load("texture/壊れたアーム.png");
	m_gasTank.Load("texture/ガスタンク.png");
	m_BgasTank.Load("texture/ボロボロのガスタンク.png");
	m_KgasTank.Load("texture/壊れたガスタンク.png");
	m_breaker.Load("texture/ブレーカー.png");
	m_Bbreaker.Load("texture/ボロボロのブレーカー.png");
	m_Kbreaker.Load("texture/壊れたブレーカー.png");
	m_distributionBoard.Load("texture/分電盤.png");
	m_BdistributionBoard.Load("texture/ボロボロの分電盤.png");
	m_KdistributionBoard.Load("texture/壊れた分電盤.png");
	m_liquidTank.Load("texture/液体保存タンク.png");
	m_BliquidTank.Load("texture/ボロボロの液体保存タンク.png");
	m_KliquidTank.Load("texture/壊れた液体保存タンク.png");
	
	m_pipe_1.Load("texture/配管１.png");
	m_pipe_2.Load("texture/配管２.png");
	m_pipe_3.Load("texture/配管３.png");
	m_pipe_4.Load("texture/配管４.png");
	m_pipe_5.Load("texture/配管５.png");
	m_pipe_6.Load("texture/配管６.png");
	m_pipe_7.Load("texture/配管７.png");
	m_pipe_8.Load("texture/配管８.png");

	m_distributionPanel_1.Load("texture/配電盤１.png");
	m_BdistributionPanel_1.Load("texture/ボロボロの配電盤1.png");
	m_KdistributionPanel_1.Load("texture/壊れた配電盤1.png");
	m_distributionPanel_2.Load("texture/配電盤２.png");
	m_BdistributionPanel_2.Load("texture/ボロボロの配電盤2.png");
	m_KdistributionPanel_2.Load("texture/壊れた配電盤2.png");
	m_steelFrame.Load("texture/鉄骨.png");
	m_warningLight.Load("texture/警告灯.png");
	m_electricLight.Load("texture/電灯.png");
	m_ventilation.Load("texture/通気口.png");
	m_Bventilation.Load("texture/ボロボロの通気口.png");
	m_Kventilation.Load("texture/壊れた通気口.png");
	m_outdoorUnit.Load("texture/室外機.png");
	m_BoutdoorUnit.Load("texture/ボロボロの室外機.png");
	m_KoutdoorUnit.Load("texture/壊れた室外機.png");

	//壁用タイル
	m_tile_1.Load("texture/１面/タイル１.png");
	m_tile_2.Load("texture/１面/タイル２.png");
	m_tile_3.Load("texture/１面/タイル３.png");
	m_tile_4.Load("texture/１面/タイル４.png");
	m_tile_5.Load("texture/１面/タイル５.png");
	m_tile_6.Load("texture/１面/タイル６.png");
	m_tile_7.Load("texture/１面/タイル７.png");
	m_tile_8.Load("texture/１面/タイル８.png");
	m_tile_9.Load("texture/１面/タイル９.png");
	m_tile_10.Load("texture/１面/タイル１０.png");
	m_tile_11.Load("texture/１面/タイル１１.png");
	m_tile_12.Load("texture/１面/タイル１２.png");
	m_tile_13.Load("texture/１面/タイル１３.png");
	m_tile_14.Load("texture/１面/タイル１４.png");
	m_tile_15.Load("texture/１面/タイル１５.png");
	m_tile_16.Load("texture/１面/タイル１６.png");
	//床用タイル
	m_floortile_1.Load("texture/１面/床タイル１.png");
	m_floortile_2.Load("texture/１面/床タイル２.png");
	m_floortile_3.Load("texture/１面/床タイル３.png");
	m_floortile_4.Load("texture/１面/床タイル４.png");
	m_floortile_5.Load("texture/１面/床タイル５.png");
	m_floortile_6.Load("texture/１面/床タイル６.png");
	m_floortile_7.Load("texture/１面/床タイル７.png");
	m_floortile_8.Load("texture/１面/床タイル８.png");
	m_floortile_9.Load("texture/１面/床タイル９.png");
	m_floortile_10.Load("texture/１面/床タイル１０.png");
	m_floortile_11.Load("texture/１面/床タイル１１.png");
	m_floortile_12.Load("texture/１面/床タイル１２.png");
	m_floortile_13.Load("texture/１面/床タイル１３.png");
	m_floortile_14.Load("texture/１面/床タイル１４.png");
	m_floortile_15.Load("texture/１面/床タイル１５.png");
	m_floortile_16.Load("texture/１面/床タイル１６.png");
	//地下施設背景
	m_BackgroundTex.Load("texture/地下施設背景画.png");

	m_roadTex.Load("texture/ごみの山.png");

	m_doorTex.Load("texture/扉.png");
	m_frontdoor.Load("texture/研究所/正面_通常ドア.png");
	m_Gfrontdoor.Load("texture/研究所/正面_瓦礫で塞がれたドア.png");
	m_slidingdoor.Load("texture/研究所/横向き_通常ドア");
	m_Gslidingdoor.Load("texture/研究所/横向き_瓦礫で塞がれたドア");
	m_angleddoor.Load("texture/研究所/斜め横_通常ドア");
	m_Gangleddoor.Load("texture/研究所/斜め横_瓦礫で塞がれたドア");

	//追加画像
	m_bed.Load("texture/ベッド.png");
	m_Bbed.Load("texture/ボロボロのベッド.png");
	m_Kbed.Load("texture/壊れたベッド.png");
	m_tv.Load("texture/テレビ.png");
	m_Btv.Load("texture/ボロボロのテレビ.png");
	m_Ktv.Load("texture/壊れたテレビ.png");
	m_monitor.Load("texture/モニター.png");
	m_Bmonitor.Load("texture/ボロボロのモニター.png");
	m_Kmonitor.Load("texture/壊れたモニター.png");
	m_locker.Load("texture/ロッカー.png");
	m_Blocker.Load("texture/ボロボロのロッカー.png");
	m_Klocker.Load("texture/壊れたロッカー.png");
	m_chair.Load("texture/椅子.png");
	m_Bchair.Load("texture/ボロボロの椅子.png");
	m_Kchair.Load("texture/壊れた椅子.png");
	m_experimentalapparatus_1.Load("texture/実験装置１.png");
	m_Bexperimentalapparatus_1.Load("texture/ボロボロの実験装置1.png");
	m_Kexperimentalapparatus_1.Load("texture/壊れた実験装置1.png");
	m_experimentalapparatus_2.Load("texture/実験装置２.png");
	m_Bexperimentalapparatus_2.Load("texture/ボロボロの実験装置2.png");
	m_Kexperimentalapparatus_2.Load("texture/壊れた実験装置2.png");
	m_exit.Load("texture/出口.png");
	m_Bexit.Load("texture/ボロボロの出口.png");
	m_Kexit.Load("texture/壊れた出口.png");
	m_authenticationdevice.Load("texture/認証端末.png");
	m_Bauthenticationdevice.Load("texture/ボロボロの認証端末.png");
	m_Kauthenticationdevice.Load("texture/壊れた認証端末.png");
	m_analyzer.Load("texture/分析装置.png");
	m_Banalyzer.Load("texture/ボロボロの分析装置.png");
	m_Kanalyzer.Load("texture/壊れた分析装置.png");
	m_chemicalcabinet_1.Load("texture/薬品棚１.png");
	m_Bchemicalcabinet_1.Load("texture/ボロボロの薬品棚１.png");
	m_Kchemicalcabinet_1.Load("texture/壊れた薬品棚1.png");
	m_chemicalcabinet_2.Load("texture/薬品棚２.png");
	m_Bchemicalcabinet_2.Load("texture/ボロボロの薬品棚2.png");
	m_Kchemicalcabinet_2.Load("texture/壊れた薬品棚2.png");

	//マップテンプレート初期化
	InitMapTemplates();

	//マップオブジェクト配置
	InitObjects();

	m_maptransition.Init();

	//全マップ配置データ初期化
	for (int map = 0; map < 12; map++)
	{
		for (int y = 0; y < m_mapData[map].size(); y++)
		{
			for (int x = 0; x < m_mapData[map][y].size(); x++)
			{
				m_mapData[map][y][x] = 0;
			}
		}
	}
	//部屋の床を配置
	for (int y = 0; y < 3; y++)
	{
		for (int x = 0; x < 20; x++)
		{
			m_mapData[0][y][x] = 1;
		}
	}

	//マップ１の床を配置
	for (int y = 0; y < 2; y++)
	{
		for (int x = 0; x < 18; x++)
		{
			m_mapData[1][y][x] = 1;
		}
	}
	for (int y = 0; y < m_mapData[2].size(); y++)
	{
		for (int x = 0; x < m_mapData[2][y].size(); x++)
		{
			m_mapData[2][y][x] = 0;
		}
	}
	//マップ２の床を配置
	for (int y = 0; y < 12; y++)
	{
		for (int x = 0; x < 30; x++)
		{
			m_mapData[2][y][x] = 1;
		}
	}
}

//毎フレーム更新
void Map::Update()
{

}

//===================================================================
//マップ描画
//===================================================================
void Map::Draw(int mapID, const Math::Vector2& cameraPos)
{
	//背景をタイル状に敷き詰める
	for (int y = -360; y <= 360; y += 100)
	{
		for (int x = -740; x <= 740; x += 100)
		{
			SHADER.m_spriteShader.DrawTex(
				&m_BackgroundTex,
				x,
				y,
				100,
				100
			);
		}
	}

	//床を描画
	DrawFloors(mapID, cameraPos);

	//テンプレートの床を描画
	DrawWalls(mapID, cameraPos);

	//天井を描画
	DrawCeilings(mapID, cameraPos);

	//設備
	DrawFacilities(mapID, cameraPos);

	//壁を描画
	DrawRoads(mapID, cameraPos);

	//瓦礫を描画
	DrawDebris(mapID, cameraPos);

	//装飾を描画
	DrawDecorations(mapID, cameraPos);

	//オブジェクトを描画
	DrawObjects(mapID, cameraPos);

}

void Map::DrawRoads(int mapID, const Math::Vector2& cameraPos)
{
	//マップID確認
	if (mapID < 0 || mapID >= 12)return;

	//マップ３以降はテンプレートの壁を使用する
	if (mapID >= 3)return;
	
	//マップサイズ取得
	Math::Vector2 mapSize = GetMapSize(mapID);

	int width = (int)mapSize.x;
	int height = (int)mapSize.y;

	if (width < 0 || height < -0)return;

	//マップの端を計算
	int left = -(width * 100) / 2;
	int right = left + width * 100;

	int top = (height * 100) / 2;
	int bottom = top - height * 100;

	//壁タイル描画
	auto DrawTile = [&](KdTexture* tex, int x, int y)
	{
		SHADER.m_spriteShader.DrawTex(tex, x - (int)cameraPos.x, y - (int)cameraPos.y, 100, 100);
	};
	KdTexture* walltiles[16] =
	{
		&m_tile_1,&m_tile_2,&m_tile_3,&m_tile_4,&m_tile_5,&m_tile_6,&m_tile_7,&m_tile_8,&m_tile_9,&m_tile_10,
		&m_tile_11,&m_tile_12,&m_tile_13,&m_tile_14,&m_tile_15,&m_tile_16
	};
	//マップ２の場合
	if (mapID == 0 || mapID == 1 || mapID == 2)
	{
		//上側の壁
		for (int x = left; x < right; x += 100)
		{
			int tileIndex = ((x - left) / 100) % 16;
			DrawTile(walltiles[tileIndex], x + 50, top + 50);
		}
		//下側の壁
		for (int x = left; x < right; x += 100)
		{
			int tileIndex = ((x - left) / 100) % 16;
			DrawTile(walltiles[tileIndex], x + 50, bottom - 50);
		}
		//左側の壁
		for (int y = bottom; y < top; y += 100)
		{
			int tileIndex = ((y - bottom) / 100) % 16;
			DrawTile(walltiles[tileIndex], left - 50, y + 50);
		}
		//右側の壁
		for (int y = bottom; y < top; y += 100)
		{
			int tileIndex = ((y - bottom) / 100) % 16;
			DrawTile(walltiles[tileIndex], right + 50, y + 50);
		}
	}
}

void Map::DrawFloors(int mapID, const Math::Vector2& cameraPos)
{
	//マップIDの確認
	if (mapID < 0 || mapID >= 12)return;
	
	//床タイル描画
	auto DrawFloor = [&](KdTexture* tex, int x, int y)
	{
		SHADER.m_spriteShader.DrawTex(tex, x - (int)cameraPos.x, y - (int)cameraPos.y, 100, 100);
	};
	//テンプレートによる床描画

	//テンプレートが登録されているか確認
	if (mapID >= 3 && mapID < m_mapTemplates.size())
	{
		MapTemplate& mapTemplate = m_mapTemplates[mapID];

		//床を前面に敷く設定の場合
		if (mapTemplate.fillFloor && !mapTemplate.floorTextures.empty())
		{
			//マップサイズ取得
			int height = (int)m_mapData[mapID].size();
			int width = 0;

			if (height > 0)
			{
				width = (int)m_mapData[mapID][0].size();
			}

			//床の描画開始位置
			int startX = -width * 50 + 50;
			int startY = -height * 50 + 50;

			//床を全面に描画
			for (int y = 0; y < height; y++)
			{
				for (int x = 0; x < width; x++)
				{
					//テンプレートの床画像から選択
					int textureCount = (int)mapTemplate.floorTextures.size();
					int tileIndex = (x + y * 3) % textureCount;
					KdTexture* tile = mapTemplate.floorTextures[tileIndex];

					DrawFloor(tile, startX + x * 100, startY + y * 100);
				}
			}

		}
	}
	//床タイル１６種類
	KdTexture* floortiles[16] =
	{
		&m_floortile_1,
		&m_floortile_2,
		&m_floortile_3,
		&m_floortile_4,
		&m_floortile_5,
		&m_floortile_6,
		&m_floortile_7,
		&m_floortile_8,
		&m_floortile_9,
		&m_floortile_10,
		&m_floortile_11,
		&m_floortile_12,
		&m_floortile_13,
		&m_floortile_14,
		&m_floortile_15,
		&m_floortile_16
	};

	//基本の床タイル
	KdTexture* basictiles[9] =
	{
		floortiles[1],  //2
		floortiles[3],  //4
		floortiles[5],  //6
		floortiles[6],  //7
		floortiles[9],  //10
		floortiles[11], //12
		floortiles[12], //13
		floortiles[14], //15
		floortiles[15], //16
	};
	//瓦礫タイルを敷き詰める
	KdTexture* damagetiles[2] =
	{
		floortiles[4],  //5
		floortiles[10], //11
	};
	//金属・通気口タイルを敷き詰める
	KdTexture* metaltiles[5] =
	{
		floortiles[0],  //1
		floortiles[2],  //3
		floortiles[7],  //8
		floortiles[8],  //9
		floortiles[13], //14
	};

	//背景タイル（仮）
	KdTexture* backgroundTile = &m_floortile_1;

	//床がないマスにも背景を描画
	for (int y = 0; y < m_mapData[mapID].size(); y++)
	{
		for (int x = 0; x < m_mapData[mapID][y].size(); x++)
		{
			if (m_mapData[mapID][y][x] == 0)
			{
				int startX = -(int)m_mapData[mapID][y].size() * 50 + 50;
				int startY = -(int)m_mapData[mapID].size() * 50 + 50;

				DrawFloor(backgroundTile, startX + x * 100, startY + y * 100);
			}
		}
	}

	//床タイルを敷き詰める
	for (int y = 0; y < m_mapData[mapID].size(); y++)
	{
		for (int x = 0; x < m_mapData[mapID][y].size(); x++)
		{
			KdTexture* tile = basictiles[(x + y * 3) % 9];

			if (mapID == 0)
			{
				if ((x == 4 && y == 3) || (x == 12 && y == 8))
				{
					tile = damagetiles[(x + y) % 2];
				}
			}
			if (mapID == 1)
			{
				if (x % 6 == 0 && y % 4 == 1)
				{
					tile = damagetiles[(x + y) % 2];
				}
			}
			if (mapID == 2)
			{
				if (x % 5 == 2 && y % 4 == 2)
				{
					tile = metaltiles[(x + y) % 5];
				}
			}
			if (mapID == 3)
			{
				if ((x + y) % 11 == 0)
				{
					tile = damagetiles[(x + y) % 2];
				}
			}
			if (mapID == 4)
			{
				if ((x * 2 + y) % 13 == 0)
				{
					tile = damagetiles[(x + y) % 2];
				}
			}
			if (mapID == 5)
			{
				if ((x + y * 2) % 7 == 0)
				{
					tile = damagetiles[(x + y) % 2];
				}
			}
			if (mapID == 6)
			{
				if ((x * 3 + y * 2) % 17 == 0)
				{
					tile = damagetiles[(x + y) % 2];
				}
			}
			if (mapID == 7)
			{
				if ((x + y * 3) % 9 == 0)
				{
					tile = damagetiles[(x + y) % 2];
				}
			}
			if (mapID == 8)
			{
				if ((x + y) % 6 == 0)
				{
					tile = metaltiles[(x + y) % 5];
				}
			}
			if (mapID == 9)
			{
				if ((x * 2 + y) % 7 == 0)
				{
					tile = metaltiles[(x + y) % 5];
				}
			}
			if (mapID == 10)
			{
				if ((x + y * 2) % 15 == 0)
				{
					tile = metaltiles[(x + y) % 5];
				}
			}
			if (mapID == 11)
			{
				if ((x + y) % 3 == 0)
				{
					tile = metaltiles[(x + y) % 5];
				}
				else if ((x * 2 + y) % 11 == 0)
				{
					tile = damagetiles[(x + y) % 2];
				}
			}
			//マップサイズに合わせた床の描画開始位置
			int startX = -(int)m_mapData[mapID][y].size() * 50 + 50;
			int startY = -(int)m_mapData[mapID].size() * 50 + 50;

			//床が配置されてるマスだけ描画
			if (m_mapData[mapID][y][x] == 1)
			{
				DrawFloor(tile, startX + x * 100, startY + y * 100);
			}

		}
	}
}

void Map::DrawWalls(int mapID, const Math::Vector2& cameraPos)
{
	//マップIDの確認
	if (mapID < 3 || mapID >= 12)return;

	//テンプレートの確認
	if (mapID >= m_mapTemplates.size())return;

	MapTemplate& mapTemplate = m_mapTemplates[mapID];

	//壁を配置する設定か確認
	if (!mapTemplate.surroundWithWalls)return;
	
	//壁画像が登録されているか確認
	if (mapTemplate.wallTextures.empty())return;
	
	//マップデータの存在確認
	if (mapID < 0 || mapID >= 12)return;

	//マップサイズ取得
	int height = (int)m_mapData[mapID].size();
	if (height <= 0)return;
	
	int width = (int)m_mapData[mapID][0].size();
	if (width <= 0)return;
	
	//壁画像の数
	int textureCount = (int)mapTemplate.wallTextures.size();

	//マップの描画開始位置
	int startX = -width * 50 + 50;
	int startY = -height * 50 + 50;

	//壁の描画
	auto DrawWall = [&](int x, int y, int tileIndex)
	{
		int index = tileIndex % textureCount;

		KdTexture* tex = mapTemplate.wallTextures[index];
		if (tex == nullptr)return;

		SHADER.m_spriteShader.DrawTex(tex, x - (int)cameraPos.x, y - (int)cameraPos.y, 100, 100);
	};
	//上下の壁
	for (int x = 0; x < width; x++)
	{
		DrawWall(startX + x * 100, startY - 100, x);
		DrawWall(startX + x * 100, startY + height * 100, x);
	}
	//左右の壁
	for (int y = 0; y < height; y++)
	{
		DrawWall(startX - 100, startY + y * 100, y);
		DrawWall(startX + width * 100, startY + y * 100, y);
	}

}

void Map::DrawCeilings(int mapID, const Math::Vector2& cameraPos)
{
	if (mapID < 0 || mapID >= m_ceilingObjects.size())
	{
		return;
	}
	for (const auto& obj : m_ceilingObjects[mapID])
	{
		if (obj.tex != nullptr)
		{
			SHADER.m_spriteShader.DrawTex(obj.tex, obj.pos.x - cameraPos.x, obj.pos.y - cameraPos.y, obj.width, obj.height);
		}
	}
}

void Map::DrawFacilities(int mapID, const Math::Vector2& cameraPos)
{
	if (mapID < 0 || mapID >= m_facilityObjects.size())
	{
		return;
	}
	for (const auto& obj : m_facilityObjects[mapID])
	{
		if (obj.tex != nullptr)
		{
			SHADER.m_spriteShader.DrawTex(obj.tex, obj.pos.x - cameraPos.x, obj.pos.y - cameraPos.y, obj.width, obj.height);
		}
	}
}
void Map::DrawDebris(int mapID, const Math::Vector2& cameraPos)
{
	if (mapID < 0 || mapID >= m_debrisObjects.size())
	{
		return;
	}
	for (const auto& obj : m_debrisObjects[mapID])
	{
		if (obj.tex != nullptr)
		{
			SHADER.m_spriteShader.DrawTex(obj.tex, obj.pos.x - cameraPos.x, obj.pos.y - cameraPos.y, obj.width, obj.height);
		}
	}
}
void Map::DrawDecorations(int mapID, const Math::Vector2& cameraPos)
{
	if (mapID < 0 || mapID >= m_decorationObjects.size())
	{
		return;
	}
	for (const auto& obj : m_decorationObjects[mapID])
	{
		if (obj.tex != nullptr)
		{
			SHADER.m_spriteShader.DrawTex(obj.tex, obj.pos.x - cameraPos.x, obj.pos.y - cameraPos.y, obj.width, obj.height);
		}
	}
}
void Map::GetMoveBounds(int mapID, float& left, float& right, float& bottom, float& top)
{
	//関数の初期値
	left = -650.0f;
	right = 850.0f;
	bottom = -50.0f;
	top = 50.0f;

	//マップIDの確認
	if (mapID < 0 || mapID >= 12)return;
	
	//マップデータの確認
	int height = (int)m_mapData[mapID].size();
	if (height <= 0)return;
	
	int width = (int)m_mapData[mapID][0].size();
	if (width <= 0)return;
	
	//マップの端の座標を計算
	left = -width * 50.0f + 50.0f;
	right = width * 50.0f - 50.0f;
	bottom = -height * 50.0f + 50.0f;
	top = height * 50.0f - 50.0f;

}
void Map::InitObjects()
{
	m_mapObjects.clear();

	//マップID０～９９９の配置リストを用意
	m_mapObjects.resize(1000);

	m_floorObjects.clear();
	m_floorObjects.resize(12);
	for (int i = 0; i < 12; i++)
	{
		m_floorObjects[i] = {};
	}

	m_ceilingObjects.clear();
	m_ceilingObjects.resize(12);
	for (int i = 0; i < 12; i++)
	{
		m_ceilingObjects[i] = {};
	}

	m_facilityObjects.clear();
	m_facilityObjects.resize(12);
	for (int i = 0; i < 12; i++)
	{
		m_facilityObjects[i] = {};
	}

	m_debrisObjects.clear();
	m_debrisObjects.resize(12);
	for (int i = 0; i < 12; i++)
	{
		m_debrisObjects[i] = {};
	}

	m_decorationObjects.clear();
	m_decorationObjects.resize(12);
	for (int i = 0; i < 12; i++)
	{
		m_decorationObjects[i] = {};
	}

	//============================================
	//１面
	//============================================
	// m_mapObjects　　　　一般オブジェクト
	// m_floorobjects　　　床
	// m_ceilingobjects　　天井
	// m_facilityObjects　 配線・設備
	// m_debrisObjects　　 瓦礫
	// m_decorations　　　 装飾

	//マップ０
	m_mapObjects[0] =
	{
		//またあとで決める
		{ &m_trash_bag_1,Math::Vector2(-500,100),100,80 },

		//保存カプセル
		{ &sleep_pod16,Math::Vector2(-950,150),100,200 },
		{ &sleep_pod12,Math::Vector2(-850,150),100,200 },
		{ &sleep_pod13,Math::Vector2(-750,150),100,200 },
		{ &sleep_pod17,Math::Vector2(-600,150),100,200 },

		//延命装置



		//{ &sleep_pod6,Math::Vector2(-750,150),100,200 },

		/*
		{ &sleep_pod4,Math::Vector2(-350,0),100,200 },
		{ &sleep_pod5,Math::Vector2(-250,0),100,200 },
		{ &sleep_pod6,Math::Vector2(-150,0),100,200 },
		{ &sleep_pod7,Math::Vector2(-50,0),100,200 },
		{ &sleep_pod8,Math::Vector2(50,0),100,200 },
		{ &sleep_pod9,Math::Vector2(150,0),100,200 },
		*/

	};
	m_floorObjects[0] =
	{

	};
	m_ceilingObjects[0] =
	{

	};
	m_facilityObjects[0] =
	{

	};
	m_debrisObjects[0] =
	{

	};
	m_decorationObjects[0] =
	{

	};

	m_mapObjects[1] =
	{
		//ゴミの山があるエリア

		//ゴミの山＆ゴミ
		{ &m_trash_pile,Math::Vector2(-500,140),1000,500 },
		{ &m_trash_bag_1,Math::Vector2(300,100),100,100 },
		{ &m_trash_bag_2,Math::Vector2(600,110),100,100 },
		{ &m_trash_bag_3,Math::Vector2(400,130),100,100 },
		{ &m_trash_bag_3,Math::Vector2(100,130),100,100 },
		{ &m_trash_bag_3,Math::Vector2(200,80),100,100 },
		{ &m_trash_bag_3,Math::Vector2(300,-55),100,100 },
		{ &m_trash_bag_4,Math::Vector2(600,-55),100,100 },
		{ &m_trash_bag_5,Math::Vector2(700,-50),100,100 },
		//カラーコーン
		{ &m_traffic_cone,Math::Vector2(500,100),100,100 },
		{ &m_traffic_cone,Math::Vector2(100,-50),100,100 },
		// バケツ
		{ &m_bucket_1,Math::Vector2(750,100),50,50 },
		{ &m_bucket_2,Math::Vector2(850,-75),50,50 },
		// 空きビン
		{ &m_empty_bottle_1,Math::Vector2(350,-80),30,50 },
		{ &m_empty_bottle_2,Math::Vector2(450,100),30,50 },
		// ペットボトル
		{ &m_plastic_bottle,Math::Vector2(650,-80),30,50 },
		// 空き缶
		{ &m_empty_can,Math::Vector2(60,-70),50,50 },
		// 木箱
		{ &m_wooden_crate,Math::Vector2(850,100),100,100 },
	};
	m_floorObjects[1] =
	{

	};
	m_ceilingObjects[1] =
	{

	};
	m_facilityObjects[1] =
	{

	};
	m_debrisObjects[1] =
	{

	};
	m_decorationObjects[1] =
	{

	};


	//============================================
	// Map2：電気設備・配管エリア
	//============================================
	m_mapObjects[2] =
	{
		{ &m_gasTank, Math::Vector2(-1200,-350),200,300 },
		{ &m_liquidTank, Math::Vector2(1200,-350),250,300 },
		{ &m_arm, Math::Vector2(0,-350),250,250 },
		{ &m_steelFrame, Math::Vector2(-500,0),200,300 },
		{ &m_steelFrame, Math::Vector2(500,0),200,300 },
		{ &m_Gfrontdoor,Math::Vector2(1200,675),150,150 },
	};
	m_floorObjects[2] = {};
	m_ceilingObjects[2] = {};
	m_facilityObjects[2] =
	{
		//上側の配管
		{ &m_pipe_1,Math::Vector2(-1000,450),400,100 },
		{ &m_pipe_2,Math::Vector2(-600,450),400,100 },
		{ &m_pipe_3,Math::Vector2(-200,450),400,100 },
		{ &m_pipe_4,Math::Vector2(200,450),400,100 },
		{ &m_pipe_5,Math::Vector2(600,450),400,100 },
		{ &m_pipe_6,Math::Vector2(1000,450),400,100 },

		//電気設備
		{ &m_distributionPanel_1,Math::Vector2(-1200,250),200,200 },
		{ &m_distributionPanel_2,Math::Vector2(-850,200),200,200 },
		{ &m_distributionBoard,Math::Vector2(900,250),200,200 },
		{ &m_breaker,Math::Vector2(-650,-100),150,200 },
		{ &m_distributionPanel_1,Math::Vector2(-250,-250),200,200 },
		{ &m_breaker,Math::Vector2(300,-150),150,200 },
		{ &m_distributionBoard,Math::Vector2(750,-250),200,200 },

		//壁際の設備
		{ &m_ventilation,Math::Vector2(-1400,350),150,100 },
		{ &m_outdoorUnit,Math::Vector2(1350,350),200,150 },
		{ &m_electricLight,Math::Vector2(-500,500),100,100 },
		{ &m_warningLight,Math::Vector2(500,500),100,100 },
	};
	m_debrisObjects[2] =
	{
		{ &m_rock_1,Math::Vector2(-1000,-450),150,100 },
		{ &m_rock_3,Math::Vector2(900,-450),150,100 },
		{ &m_rock_5,Math::Vector2(-300,-450),150,100 },
		{ &m_rock_7,Math::Vector2(500,-450),150,100 },
	};
	m_decorationObjects[2] =
	{
		{ &m_traffic_cone,Math::Vector2(-1100,-300),50,70 },
		{ &m_traffic_cone,Math::Vector2(1100,-300),50,70 },
		{ &m_empty_can,Math::Vector2(-700,-450),30,30 },
		{ &m_empty_bottle_1,Math::Vector2(700,-450),30,50 },
	};

	//============================================
	// Map3：崩落した通路
	//============================================
	m_mapObjects[3] =
	{
		{ &m_steelFrame,Math::Vector2(-1200,700),250,300 },
		{ &m_steelFrame,Math::Vector2(1200,700),250,300 },
		{ &m_outdoorUnit,Math::Vector2(-1000,-700),200,150 },
		{ &m_ventilation,Math::Vector2(1000,-700),150,100 },
		{ &m_gasTank,Math::Vector2(700,700),200,300 },
	};
	m_floorObjects[3] = {};
	m_ceilingObjects[3] = {};
	m_facilityObjects[3] =
	{
		{ &m_pipe_1,Math::Vector2(-1000,850),400,100 },
		{ &m_pipe_2,Math::Vector2(-600,850),400,100 },
		{ &m_pipe_3,Math::Vector2(-200,850),400,100 },
		{ &m_pipe_4,Math::Vector2(200,850),400,100 },
		{ &m_pipe_5,Math::Vector2(600,850),400,100 },
		{ &m_pipe_6,Math::Vector2(1000,850),400,100 },
		{ &m_electricLight,Math::Vector2(-500,900),100,100 },
		{ &m_warningLight,Math::Vector2(500,900),100,100 },
	};
	m_debrisObjects[3] =
	{
		{ &m_rock_1,Math::Vector2(-1200,-700),250,180 },
		{ &m_rock_2,Math::Vector2(-850,-750),200,150 },
		{ &m_rock_4,Math::Vector2(850,-750),250,180 },
		{ &m_rock_6,Math::Vector2(1200,-650),200,150 },
		{ &m_rock_7,Math::Vector2(0,-850),300,150 },
	};
	m_decorationObjects[3] =
	{
		{ &m_traffic_cone,Math::Vector2(-650,-700),50,70 },
		{ &m_traffic_cone,Math::Vector2(650,-700),50,70 },
		{ &m_empty_can,Math::Vector2(-300,-850),30,30 },
	};

	//============================================
	// Map4：機械整備区画
	//============================================
	m_mapObjects[4] =
	{
		{ &m_arm,Math::Vector2(-650,300),250,250 },
		{ &m_arm,Math::Vector2(650,300),250,250 },
		{ &m_gasTank,Math::Vector2(-750,-450),200,300 },
		{ &m_liquidTank,Math::Vector2(750,-450),250,300 },
		{ &m_outdoorUnit,Math::Vector2(0,500),200,150 },
		{ &m_wooden_crate,Math::Vector2(-400,-500),100,100 },
		{ &m_wooden_crate,Math::Vector2(400,-500),100,100 },
	};
	m_floorObjects[4] = {};
	m_ceilingObjects[4] = {};
	m_facilityObjects[4] =
	{
		{ &m_pipe_1,Math::Vector2(-700,650),400,100 },
		{ &m_pipe_2,Math::Vector2(-300,650),400,100 },
		{ &m_pipe_3,Math::Vector2(100,650),400,100 },
		{ &m_pipe_4,Math::Vector2(500,650),400,100 },
		{ &m_distributionPanel_1,Math::Vector2(-850,0),180,180 },
		{ &m_distributionPanel_2,Math::Vector2(850,0),180,180 },
		{ &m_ventilation,Math::Vector2(-850,450),150,100 },
		{ &m_electricLight,Math::Vector2(0,650),100,100 },
	};
	m_debrisObjects[4] =
	{
		{ &m_rock_2,Math::Vector2(-850,-600),150,100 },
		{ &m_rock_5,Math::Vector2(850,-600),150,100 },
	};
	m_decorationObjects[4] =
	{
		{ &m_warningLight,Math::Vector2(-500,500),80,80 },
		{ &m_warningLight,Math::Vector2(500,500),80,80 },
		{ &m_empty_can,Math::Vector2(-250,-550),30,30 },
		{ &m_empty_bottle_2,Math::Vector2(250,-550),30,50 },
	};

	//============================================
	// Map5：廃棄物保管区画
	//============================================
	m_mapObjects[5] =
	{
		{ &m_wooden_crate,Math::Vector2(-550,250),120,120 },
		{ &m_wooden_crate,Math::Vector2(-400,250),120,120 },
		{ &m_wooden_crate,Math::Vector2(550,250),120,120 },
		{ &m_wooden_pallet,Math::Vector2(-550,-250),150,70 },
		{ &m_tire,Math::Vector2(500,-250),100,100 },
		{ &m_gasTank,Math::Vector2(0,250),180,250 },
		{ &m_liquidTank,Math::Vector2(0,-250),180,250 },
	};
	m_floorObjects[5] = {};
	m_ceilingObjects[5] = {};
	m_facilityObjects[5] =
	{
		{ &m_pipe_2,Math::Vector2(-400,400),400,100 },
		{ &m_pipe_3,Math::Vector2(0,400),400,100 },
		{ &m_pipe_4,Math::Vector2(400,400),400,100 },
		{ &m_distributionBoard,Math::Vector2(-650,0),150,150 },
		{ &m_breaker,Math::Vector2(650,0),120,160 },
	};
	m_debrisObjects[5] =
	{
		{ &m_rock_1,Math::Vector2(-650,-350),180,120 },
		{ &m_rock_3,Math::Vector2(650,-350),180,120 },
		{ &m_rock_6,Math::Vector2(0,-400),200,120 },
	};
	m_decorationObjects[5] =
	{
		{ &m_trash_bag_1,Math::Vector2(-250,-300),80,80 },
		{ &m_trash_bag_3,Math::Vector2(250,-300),80,80 },
		{ &m_empty_can,Math::Vector2(-100,-400),30,30 },
		{ &m_traffic_cone,Math::Vector2(500,0),50,70 },
	};

	//============================================
	// Map6：電力管理区画
	//============================================
	m_mapObjects[6] =
	{
		{ &m_gasTank,Math::Vector2(-1200,-650),200,300 },
		{ &m_gasTank,Math::Vector2(1200,-650),200,300 },
		{ &m_arm,Math::Vector2(-900,500),250,250 },
		{ &m_arm,Math::Vector2(900,500),250,250 },
		{ &m_liquidTank,Math::Vector2(0,-700),250,300 },
	};
	m_floorObjects[6] = {};
	m_ceilingObjects[6] = {};
	m_facilityObjects[6] =
	{
		{ &m_distributionPanel_1,Math::Vector2(-1300,200),200,200 },
		{ &m_distributionPanel_2,Math::Vector2(-900,200),200,200 },
		{ &m_distributionBoard,Math::Vector2(900,200),200,200 },
		{ &m_breaker,Math::Vector2(1300,200),150,200 },
		{ &m_pipe_1,Math::Vector2(-1000,850),400,100 },
		{ &m_pipe_2,Math::Vector2(-600,850),400,100 },
		{ &m_pipe_3,Math::Vector2(-200,850),400,100 },
		{ &m_pipe_4,Math::Vector2(200,850),400,100 },
		{ &m_pipe_5,Math::Vector2(600,850),400,100 },
		{ &m_pipe_6,Math::Vector2(1000,850),400,100 },
		{ &m_warningLight,Math::Vector2(-500,900),100,100 },
		{ &m_electricLight,Math::Vector2(500,900),100,100 },
	};
	m_debrisObjects[6] =
	{
		{ &m_rock_2,Math::Vector2(-1200,-800),200,150 },
		{ &m_rock_4,Math::Vector2(1200,-800),200,150 },
		{ &m_rock_7,Math::Vector2(0,-850),250,150 },
	};
	m_decorationObjects[6] =
	{
		{ &m_traffic_cone,Math::Vector2(-700,-700),50,70 },
		{ &m_traffic_cone,Math::Vector2(700,-700),50,70 },
		{ &m_empty_bottle_1,Math::Vector2(-300,-800),30,50 },
		{ &m_empty_can,Math::Vector2(300,-800),30,30 },
	};

	//============================================
	// Map7：研究区画
	//============================================
	m_mapObjects[7] =
	{
		{ &sleep_pod1,Math::Vector2(-1200,350),100,200 },
		{ &sleep_pod2,Math::Vector2(-1050,350),100,200 },
		{ &sleep_pod3,Math::Vector2(-900,350),100,200 },
		{ &sleep_pod4,Math::Vector2(900,350),100,200 },
		{ &sleep_pod5,Math::Vector2(1050,350),100,200 },
		{ &sleep_pod6,Math::Vector2(1200,350),100,200 },
		{ &sleep_pod7,Math::Vector2(-1200,-350),100,200 },
		{ &sleep_pod8,Math::Vector2(-1050,-350),100,200 },
		{ &sleep_pod9,Math::Vector2(1050,-350),100,200 },
		{ &sleep_pod10,Math::Vector2(1200,-350),100,200 },
		{ &m_liquidTank,Math::Vector2(0,700),250,300 },
	};
	m_floorObjects[7] = {};
	m_ceilingObjects[7] = {};
	m_facilityObjects[7] =
	{
		{ &m_pipe_1,Math::Vector2(-1000,850),400,100 },
		{ &m_pipe_2,Math::Vector2(-600,850),400,100 },
		{ &m_pipe_3,Math::Vector2(-200,850),400,100 },
		{ &m_pipe_4,Math::Vector2(200,850),400,100 },
		{ &m_pipe_5,Math::Vector2(600,850),400,100 },
		{ &m_pipe_6,Math::Vector2(1000,850),400,100 },
		{ &m_distributionPanel_1,Math::Vector2(-1350,0),150,150 },
		{ &m_distributionBoard,Math::Vector2(1350,0),150,150 },
		{ &m_ventilation,Math::Vector2(-500,850),150,100 },
		{ &m_electricLight,Math::Vector2(500,850),100,100 },
	};
	m_debrisObjects[7] =
	{
		{ &m_rock_1,Math::Vector2(-1300,-700),200,150 },
		{ &m_rock_5,Math::Vector2(1300,-700),200,150 },
	};
	m_decorationObjects[7] =
	{
		{ &m_warningLight,Math::Vector2(-700,700),80,80 },
		{ &m_warningLight,Math::Vector2(700,700),80,80 },
		{ &m_empty_can,Math::Vector2(-400,-700),30,30 },
	};

	//============================================
	// Map8：狭い配管通路
	//============================================
	m_mapObjects[8] =
	{
		{ &m_gasTank,Math::Vector2(-350,100),150,220 },
		{ &m_outdoorUnit,Math::Vector2(350,100),180,130 },
		{ &m_wooden_crate,Math::Vector2(-350,-150),100,100 },
		{ &m_tire,Math::Vector2(350,-150),90,90 },
	};
	m_floorObjects[8] = {};
	m_ceilingObjects[8] = {};
	m_facilityObjects[8] =
	{
		{ &m_pipe_1,Math::Vector2(-300,250),300,80 },
		{ &m_pipe_2,Math::Vector2(0,250),300,80 },
		{ &m_pipe_3,Math::Vector2(300,250),300,80 },
		{ &m_pipe_5,Math::Vector2(-300,-250),300,80 },
		{ &m_pipe_6,Math::Vector2(0,-250),300,80 },
		{ &m_pipe_7,Math::Vector2(300,-250),300,80 },
		{ &m_ventilation,Math::Vector2(0,200),120,80 },
		{ &m_warningLight,Math::Vector2(-400,0),70,70 },
	};
	m_debrisObjects[8] =
	{
		{ &m_rock_2,Math::Vector2(-400,-100),120,90 },
		{ &m_rock_6,Math::Vector2(400,-100),120,90 },
	};
	m_decorationObjects[8] =
	{
		{ &m_empty_can,Math::Vector2(-200,-150),25,25 },
		{ &m_empty_bottle_2,Math::Vector2(200,-150),25,40 },
	};

	//============================================
	// Map9：大型設備区画
	//============================================
	m_mapObjects[9] =
	{
		{ &m_gasTank,Math::Vector2(-1200,600),250,350 },
		{ &m_gasTank,Math::Vector2(1200,600),250,350 },
		{ &m_liquidTank,Math::Vector2(-1200,-600),250,350 },
		{ &m_liquidTank,Math::Vector2(1200,-600),250,350 },
		{ &m_arm,Math::Vector2(-700,650),250,250 },
		{ &m_arm,Math::Vector2(700,650),250,250 },
		{ &m_outdoorUnit,Math::Vector2(0,700),250,180 },
	};
	m_floorObjects[9] = {};
	m_ceilingObjects[9] = {};
	m_facilityObjects[9] =
	{
		{ &m_pipe_1,Math::Vector2(-1000,850),400,100 },
		{ &m_pipe_2,Math::Vector2(-600,850),400,100 },
		{ &m_pipe_3,Math::Vector2(-200,850),400,100 },
		{ &m_pipe_4,Math::Vector2(200,850),400,100 },
		{ &m_pipe_5,Math::Vector2(600,850),400,100 },
		{ &m_pipe_6,Math::Vector2(1000,850),400,100 },
		{ &m_distributionPanel_1,Math::Vector2(-1400,0),180,180 },
		{ &m_distributionPanel_2,Math::Vector2(1400,0),180,180 },
		{ &m_breaker,Math::Vector2(-900,-500),150,200 },
		{ &m_distributionBoard,Math::Vector2(900,-500),180,180 },
		{ &m_electricLight,Math::Vector2(-500,900),100,100 },
		{ &m_warningLight,Math::Vector2(500,900),100,100 },
	};
	m_debrisObjects[9] =
	{
		{ &m_rock_1,Math::Vector2(-1300,-800),200,150 },
		{ &m_rock_3,Math::Vector2(1300,-800),200,150 },
		{ &m_rock_5,Math::Vector2(-500,-850),200,150 },
		{ &m_rock_7,Math::Vector2(500,-850),200,150 },
	};
	m_decorationObjects[9] =
	{
		{ &m_traffic_cone,Math::Vector2(-1000,-700),50,70 },
		{ &m_traffic_cone,Math::Vector2(1000,-700),50,70 },
		{ &m_empty_can,Math::Vector2(0,-850),30,30 },
	};

	//============================================
	// Map10：最終研究区画
	//============================================
	m_mapObjects[10] =
	{
		{ &sleep_pod11,Math::Vector2(-800,350),100,200 },
		{ &sleep_pod12,Math::Vector2(-650,350),100,200 },
		{ &sleep_pod13,Math::Vector2(-500,350),100,200 },
		{ &sleep_pod14,Math::Vector2(500,350),100,200 },
		{ &sleep_pod15,Math::Vector2(650,350),100,200 },
		{ &sleep_pod16,Math::Vector2(800,350),100,200 },
		{ &m_liquidTank,Math::Vector2(-750,-400),200,280 },
		{ &m_gasTank,Math::Vector2(750,-400),200,280 },
		{ &m_arm,Math::Vector2(0,450),250,250 },
	};
	m_floorObjects[10] = {};
	m_ceilingObjects[10] = {};
	m_facilityObjects[10] =
	{
		{ &m_pipe_1,Math::Vector2(-700,650),400,100 },
		{ &m_pipe_2,Math::Vector2(-300,650),400,100 },
		{ &m_pipe_3,Math::Vector2(100,650),400,100 },
		{ &m_pipe_4,Math::Vector2(500,650),400,100 },
		{ &m_distributionPanel_1,Math::Vector2(-850,0),180,180 },
		{ &m_distributionPanel_2,Math::Vector2(850,0),180,180 },
		{ &m_breaker,Math::Vector2(-700,-550),150,200 },
		{ &m_distributionBoard,Math::Vector2(700,-550),180,180 },
		{ &m_warningLight,Math::Vector2(0,650),80,80 },
	};
	m_debrisObjects[10] =
	{
		{ &m_rock_2,Math::Vector2(-850,-600),150,100 },
		{ &m_rock_4,Math::Vector2(850,-600),150,100 },
	};
	m_decorationObjects[10] =
	{
		{ &m_empty_bottle_1,Math::Vector2(-300,-600),30,50 },
		{ &m_empty_can,Math::Vector2(300,-600),30,30 },
		{ &m_traffic_cone,Math::Vector2(0,-500),50,70 },
	};

	//============================================
	// Map11：ボスエリア
	//============================================
	m_mapObjects[11] =
	{
		{ &m_arm,Math::Vector2(-150,100),150,150 },
		{ &m_arm,Math::Vector2(150,100),150,150 },
		{ &m_gasTank,Math::Vector2(-150,-100),100,150 },
		{ &m_liquidTank,Math::Vector2(150,-100),100,150 },
	};
	m_floorObjects[11] = {};
	m_ceilingObjects[11] = {};
	m_facilityObjects[11] =
	{
		{ &m_pipe_1,Math::Vector2(-150,150),200,60 },
		{ &m_pipe_2,Math::Vector2(50,150),200,60 },
		{ &m_warningLight,Math::Vector2(0,150),60,60 },
	};
	m_debrisObjects[11] =
	{
		{ &m_rock_2,Math::Vector2(-200,-150),100,70 },
		{ &m_rock_6,Math::Vector2(200,-150),100,70 },
	};
	m_decorationObjects[11] =
	{
		{ &m_empty_can,Math::Vector2(-100,-150),25,25 },
		{ &m_empty_bottle_1,Math::Vector2(100,-150),25,40 },
	};


	//================================================
	//２面
	//================================================
	/*
	m_mapObjects[12] =
	{

	};
	m_mapObjects[13] =
	{

	};
	m_mapObjects[14] =
	{

	};
	m_mapObjects[15] =
	{

	};
	m_mapObjects[16] =
	{

	};
	m_mapObjects[17] =
	{

	};
	m_mapObjects[18] =
	{

	};
	m_mapObjects[19] =
	{

	};
	m_mapObjects[20] =
	{

	};
	m_mapObjects[21] =
	{

	};
	m_mapObjects[22] =
	{

	};
	m_mapObjects[23] =
	{

	};
	m_mapObjects[24] =
	{

	};
	m_mapObjects[25] =
	{

	};
	m_mapObjects[26] =
	{

	};
	m_mapObjects[27] =
	{

	};
	m_mapObjects[28] =
	{

	};
	m_mapObjects[29] =
	{

	};
	m_mapObjects[30] =
	{

	};
	m_mapObjects[31] =
	{

	};
	m_mapObjects[32] =
	{

	};
	m_mapObjects[33] =
	{

	};
	m_mapObjects[34] =
	{

	};
	m_mapObjects[35] =
	{

	};
	m_mapObjects[36] =
	{

	};
	m_mapObjects[37] =
	{

	};
	m_mapObjects[38] =
	{

	};
	m_mapObjects[39] =
	{

	};
	m_mapObjects[40] =
	{

	};
	m_mapObjects[41] =
	{

	};
	m_mapObjects[42] =
	{

	};
	m_mapObjects[43] =
	{

	};
	m_mapObjects[44] =
	{

	};
	m_mapObjects[45] =
	{

	};
	m_mapObjects[46] =
	{

	};
	m_mapObjects[47] =
	{

	};
	m_mapObjects[48] =
	{

	};
	m_mapObjects[49] =
	{

	};
	m_mapObjects[50] =
	{

	};
	m_mapObjects[51] =
	{

	};
	m_mapObjects[52] =
	{

	};
	m_mapObjects[53] =
	{

	};
	m_mapObjects[54] =
	{

	};
	m_mapObjects[55] =
	{

	};
	m_mapObjects[56] =
	{

	};
	m_mapObjects[57] =
	{

	};
	m_mapObjects[58] =
	{

	};
	m_mapObjects[59] =
	{

	};
	m_mapObjects[60] =
	{

	};
	m_mapObjects[61] =
	{

	};
	m_mapObjects[62] =
	{

	};
	m_mapObjects[63] =
	{

	};
	m_mapObjects[64] =
	{

	};
	m_mapObjects[65] =
	{

	};
	m_mapObjects[66] =
	{

	};
	m_mapObjects[67] =
	{

	};
	m_mapObjects[68] =
	{

	};
	m_mapObjects[69] =
	{

	};
	m_mapObjects[70] =
	{

	};
	m_mapObjects[71] =
	{

	};
	m_mapObjects[72] =
	{

	};
	m_mapObjects[73] =
	{

	};
	m_mapObjects[74] =
	{

	};
	m_mapObjects[75] =
	{

	};
	m_mapObjects[76] =
	{

	};
	m_mapObjects[77] =
	{

	};
	m_mapObjects[78] =
	{

	};
	m_mapObjects[79] =
	{

	};
	m_mapObjects[80] =
	{

	};
	m_mapObjects[81] =
	{

	};
	m_mapObjects[82] =
	{

	};
	m_mapObjects[83] =
	{

	};
	m_mapObjects[84] =
	{

	};
	m_mapObjects[85] =
	{

	};
	m_mapObjects[86] =
	{

	};
	m_mapObjects[87] =
	{

	};
	m_mapObjects[88] =
	{

	};
	m_mapObjects[89] =
	{

	};
	m_mapObjects[90] =
	{

	};
	m_mapObjects[91] =
	{

	};
	m_mapObjects[92] =
	{

	};
	m_mapObjects[93] =
	{

	};
	m_mapObjects[94] =
	{

	};
	m_mapObjects[95] =
	{

	};
	m_mapObjects[96] =
	{

	};
	m_mapObjects[97] =
	{

	};
	m_mapObjects[98] =
	{

	};
	m_mapObjects[99] =
	{

	};
	m_mapObjects[100] =
	{

	};
	*/

}

//=======================================================
//マップオブジェクト描画
//=======================================================
void Map::DrawObjects(int MapID, const Math::Vector2& cameraPos)
{
	//マップIDは範囲外なら描画しない
	if (MapID < 0 || MapID >= (int)m_mapObjects.size())
	{
		return;
	}
	//現在のマップに登録されているオブジェクトを描画
	for (const auto& obj : m_mapObjects[MapID])
	{
		if (obj.tex == nullptr)continue;
		SHADER.m_spriteShader.DrawTex(obj.tex, (int)(obj.pos.x - cameraPos.x), (int)(obj.pos.y - cameraPos.y), obj.width, obj.height);
	}
}

//===================================================
//マップ移動
//===================================================
void Map::Release()
{
	m_BackgroundTex.Release();
}

//===================================
//サイズ設定処理
//===================================
void Map::SetMapSize(int mapID, int width, int height)
{
	if (mapID < 0 || mapID >= 12)return;
	if (width <= 0 || height <= 0)return;

	m_mapData[mapID].resize(height);

	for (int y = 0; y < height; y++)
	{
		m_mapData[mapID][y].resize(width, 0);
	}

}
void Map::SetMapSize(int mapID, MapSizeType sizeType)
{
	if (mapID < 0 || mapID >= 12)return;
	{
		int width = 0;
		int height = 0;

		switch (sizeType)
		{
		case MapSizeType::XXS:
			width = 5;
			height = 4;
			break;

		case MapSizeType::XS:
			width = 10;
			height = 6;
			break;

		case MapSizeType::S:
			width = 15;
			height = 10;
			break;

		case MapSizeType::M:
			width = 20;
			height = 15;
			break;

		case MapSizeType::L:
			width = 30;
			height = 20;
			break;

		case MapSizeType::XL:
			width = 30;
			height = 40;
			break;

		case MapSizeType::XXL:
			width = 50;
			height = 50;
			break;

		default:
			break;
		}

		SetMapSize(mapID, width, height);
	}
}
//===================================
//マップテンプレート初期化
//===================================
void Map::InitMapTemplates()
{
	//全マップの保存領域を確保
	m_mapTemplates.resize(12);

	//マップ３を工場テンプレートに設定
	SetMapTemplate(3, MapTemplateType::Factory);
	SetMapTemplate(4, MapTemplateType::LargeRoom);
	SetMapTemplate(5, MapTemplateType::SmallRoom);
	SetMapTemplate(6, MapTemplateType::Factory);
	SetMapTemplate(7, MapTemplateType::Factory);
	SetMapTemplate(8, MapTemplateType::SmallRoom);
	SetMapTemplate(9, MapTemplateType::Factory);
	SetMapTemplate(10, MapTemplateType::LargeRoom);
	SetMapTemplate(11, MapTemplateType::SmallRoom);
}
//================================================
//マップテンプレート設定
//================================================
void Map::SetMapTemplate(int mapID, MapTemplateType templateType)
{
	if (mapID < 0 || mapID >= 12)return;
	//保存領域が無ければ確保
	if (m_mapTemplates.size() < 12)
	{
		m_mapTemplates.resize(12);
	}

	MapTemplate& data = m_mapTemplates[mapID];

	//初期化
	data = MapTemplate{};
	data.fillFloor = false;
	data.surroundWithWalls = false;

	switch (templateType)
	{
	case MapTemplateType::Custom:
		break;
	case MapTemplateType::ResearchFacility:
		break;
	case MapTemplateType::Factory:
		//床描画
		data.floorTextures =
		{
			&m_floortile_1, &m_floortile_2, &m_floortile_3, &m_floortile_4,
			&m_floortile_5, &m_floortile_6, &m_floortile_7, &m_floortile_8,
			&m_floortile_9, &m_floortile_10, &m_floortile_11, &m_floortile_12,
			&m_floortile_13, &m_floortile_14, &m_floortile_15, &m_floortile_16
		};
		//壁画像
		data.wallTextures =
		{
			&m_tile_1, &m_tile_2, &m_tile_3, &m_tile_4,
			&m_tile_5, &m_tile_6, &m_tile_7, &m_tile_8,
			&m_tile_9, &m_tile_10, &m_tile_11, &m_tile_12,
			&m_tile_13, &m_tile_14, &m_tile_15, &m_tile_16
		};

		//床・壁の描画を有効化
		data.fillFloor = true;
		data.surroundWithWalls = true;

		break;
	case MapTemplateType::SmallRoom:
		//床描画
		data.floorTextures =
		{
			&m_floortile_1, &m_floortile_2, &m_floortile_3, &m_floortile_4,
			&m_floortile_5, &m_floortile_6, &m_floortile_7, &m_floortile_8,
			&m_floortile_9, &m_floortile_10, &m_floortile_11, &m_floortile_12,
			&m_floortile_13, &m_floortile_14, &m_floortile_15, &m_floortile_16
		};
		//壁画像
		data.wallTextures =
		{
			&m_tile_1, &m_tile_2, &m_tile_3, &m_tile_4,
			&m_tile_5, &m_tile_6, &m_tile_7, &m_tile_8,
			&m_tile_9, &m_tile_10, &m_tile_11, &m_tile_12,
			&m_tile_13, &m_tile_14, &m_tile_15, &m_tile_16
		};

		//床・壁の描画を有効化
		data.fillFloor = true;
		data.surroundWithWalls = true;

		break;
	case MapTemplateType::LargeRoom:
		//床描画
		data.floorTextures =
		{
			&m_floortile_1, &m_floortile_2, &m_floortile_3, &m_floortile_4,
			&m_floortile_5, &m_floortile_6, &m_floortile_7, &m_floortile_8,
			&m_floortile_9, &m_floortile_10, &m_floortile_11, &m_floortile_12,
			&m_floortile_13, &m_floortile_14, &m_floortile_15, &m_floortile_16
		};
		//壁画像
		data.wallTextures =
		{
			&m_tile_1, &m_tile_2, &m_tile_3, &m_tile_4,
			&m_tile_5, &m_tile_6, &m_tile_7, &m_tile_8,
			&m_tile_9, &m_tile_10, &m_tile_11, &m_tile_12,
			&m_tile_13, &m_tile_14, &m_tile_15, &m_tile_16
		};

		data.fillFloor = true;
		data.surroundWithWalls = true;
		break;
	default:
		break;
	}
}
//===================================
//マップ移動判定
//===================================
bool Map::CheckTransition(
	int currentMapID,
	const Math::Vector2& playerPos,
	int& nextMapID,
	Math::Vector2& spawnPos
) const
{
	return m_maptransition.CheckTransition(
		currentMapID,
		playerPos,
		nextMapID,
		spawnPos
	);
}