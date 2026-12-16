#pragma once
#include<vector>
#include"MapTransition.h"

//マップオブジェクト
struct MapObject
{
	KdTexture* tex = nullptr;
	Math::Vector2 pos;
	int width = 0;
	int height = 0;
};

//マップごとのデータ
struct MapData
{
	//壁
	std::vector<MapObject> walls;
	//床
	std::vector<MapObject> floors;
	//天井
	std::vector<MapObject> ceilings;
	//配線・設備
	std::vector<MapObject> facilities;
	//破損・瓦礫
	std::vector<MapObject> debris;
	//装飾
	std::vector<MapObject> decorations;
};

//マップサイズテンプレート
enum class MapSizeType
{
	XXS,     // 5  4　小さな部屋
	XS,      //10  6　小部屋
	S,       //15 10　通常の部屋
	M,       //20 15　中規模エリア
	L,       //30 20　広いエリア
	XL,      //30 40　大型エリア
	XXL      //50 50　巨大エリア
};
//マップテンプレートの種類
enum class MapTemplateType
{
	Custom,              //個別設定
	ResearchFacility,    //研究所
	Factory,             //工場
	SmallRoom,           //小部屋
	LargeRoom,           //大部屋
};
//マップの当たり判定
struct MapCollision
{
	Math::Vector2 pos;
	float width;
	float height;

	bool isBlocking = true;
};
//マップテンプレート
struct MapTemplate
{
	//マップサイズ
	MapSizeType sizeType = MapSizeType::M;
	//地面タイルの画像
	std::vector<KdTexture*>floorTextures;
	//壁のタイル画像
	std::vector<KdTexture*>wallTextures;
	//床を前面に敷くかどうか
	bool fillFloor = true;
	//外周に壁を配置するかどうか
	bool surroundWithWalls = true;
	//当たり判定
	std::vector<MapCollision>collisions;
};
class Map
{
public:

	//初期設定
	void Init();

	//毎フレーム更新
	void Update();

	//マップ描画
	void Draw(int mapID, const Math::Vector2& cameraPos);

	void DrawTransition(int mapID, const Math::Vector2& cameraPos)
	{
		m_maptransition.Draw(mapID, cameraPos);
	}

	//マップデータの解放
	void Release();

	void AddWall(int mapID, int x, int y, int width, int height);

	//マップサイズ設定
	void SetMapSize(int mapID, int width, int height);

	//マップサイズ取得
	Math::Vector2 GetMapSize(int mapID)const
	{
		if (mapID < 0 || mapID >= 12)
		{
			return Math::Vector2(0, 0);
		}

		int height = (int)m_mapData[mapID].size();

		int widht = 0;
		if (height > 0)
		{
			widht = (int)m_mapData[mapID][0].size();
		}
		return Math::Vector2((float)widht, (float)height);
	}

	//テンプレートによるマップサイズ設定
	void SetMapSize(int mapID, MapSizeType sizeType);
	//マップテンプレートの設定
	void SetMapTemplate(int mapID, MapTemplateType templateType);
	//マップテンプレートの取得
	const MapTemplate* GetMapTemplate(int mapID)const;

	//プレイヤーの移動範囲を計算
	void GetMoveBounds(int mapID, float& left, float& right, float& bottom, float& top);

	//マップ移動判定
	bool CheckTransition(
		int currentMapID,
		const Math::Vector2& playerPos,
		int& nextMapID,
		Math::Vector2& spawnPos
	) const;

private:
	//===================================================
	//マップ内の画像　　　　　　ここから
	//===================================================

	//休眠カプセル画像

	KdTexture sleep_pod1;
	KdTexture sleep_pod2;
	KdTexture sleep_pod3;
	KdTexture sleep_pod4;
	KdTexture sleep_pod5;
	KdTexture sleep_pod6;
	KdTexture sleep_pod7;
	KdTexture sleep_pod8;
	KdTexture sleep_pod9;
	KdTexture sleep_pod10;
	KdTexture sleep_pod11;
	KdTexture sleep_pod12;
	KdTexture sleep_pod13;
	KdTexture sleep_pod14;
	KdTexture sleep_pod15;
	KdTexture sleep_pod16;
	KdTexture sleep_pod17;
	KdTexture sleep_pod18;

	//保存カプセル


	//ゴミ・廃材系

	KdTexture m_trash_bag_1;           //ゴミ袋１
	KdTexture m_trash_bag_2;           //ゴミ袋２
	KdTexture m_trash_bag_3;           //ゴミ袋３
	KdTexture m_trash_bag_4;           //ゴミ袋４
	KdTexture m_trash_bag_5;           //ゴミ袋５
	KdTexture m_trash_bag_6;           //ゴミ袋６
	KdTexture m_trash_pile;            //ゴミの山
	KdTexture m_cardboard_box_1;       //ダンボール１
	KdTexture m_cardboard_box_2;       //ダンボール２
	KdTexture m_cardboard_box_3;       //ダンボール３
	KdTexture m_cardboard_box_4;       //ダンボール４
	KdTexture m_cardboard_box_5;       //ダンボール５
	KdTexture m_cardboard_box_6;       //ダンボール６
	KdTexture m_wooden_pallet;         //スノコ
	KdTexture m_tire;                  //タイヤ

	//キャンプ系

	KdTexture m_tent;                  //テント
	KdTexture m_firewood;              //キャンプファイヤー
	KdTexture m_sleeping_bag;          //寝袋
	KdTexture m_lantern;               //ランタン
	KdTexture m_backpack;              //荷物
	KdTexture m_cooking_pot;           //鍋
	KdTexture m_campfire_lit;          //焚火
	KdTexture m_campfire_unlit;        //焚火　消火済み

	//岩・自然物系

	KdTexture m_rock_1;                //岩１
	KdTexture m_rock_2;                //岩２
	KdTexture m_rock_3;                //岩３
	KdTexture m_rock_4;                //岩４
	KdTexture m_rock_5;                //岩５
	KdTexture m_rock_6;                //岩６
	KdTexture m_rock_7;                //岩７

	//空き容器

	KdTexture m_traffic_cone;          //カラーコーン
	KdTexture m_bucket_1;              //バケツ１
	KdTexture m_bucket_2;              //バケツ２
	KdTexture m_empty_bottle_1;        //空きビン１
	KdTexture m_empty_bottle_2;        //空きビン２
	KdTexture m_plastic_bottle;        //ペットボトル
	KdTexture m_empty_can;             //空きビン
	KdTexture m_wooden_crate;          //箱

	//工場設備費

	KdTexture m_arm;                   //アーム
	KdTexture m_Barm;				   //ボロボロのアーム
	KdTexture m_Karm;				   //壊れたアーム
	KdTexture m_gasTank;               //ガスタンク
	KdTexture m_BgasTank;			   //ボロボロのガスタンク
	KdTexture m_KgasTank;			   //壊れたガスタンク
	KdTexture m_breaker;               //ブレーカー
	KdTexture m_Bbreaker;			   //ボロボロのブレーカー
	KdTexture m_Kbreaker;			   //壊れたブレーカー
	KdTexture m_distributionBoard;     //分電盤
	KdTexture m_BdistributionBoard;	   //ボロボロの分電盤
	KdTexture m_KdistributionBoard;	   //壊れた分電盤
	KdTexture m_liquidTank;              //液体保存タンク
	KdTexture m_BliquidTank;			 //ボロボロの液体保存タンク
	KdTexture m_KliquidTank;			 //壊れた液体保存タンク

	KdTexture m_pipe_1;                //配管１
	KdTexture m_pipe_2;                //配管２
	KdTexture m_pipe_3;                //配管３
	KdTexture m_pipe_4;                //配管４
	KdTexture m_pipe_5;                //配管５
	KdTexture m_pipe_6;                //配管６
	KdTexture m_pipe_7;                //配管７
	KdTexture m_pipe_8;                //配管８

	KdTexture m_distributionPanel_1;   //配電盤１
	KdTexture m_BdistributionPanel_1;  //ボロボロの配電盤１
	KdTexture m_KdistributionPanel_1;  //壊れた配電盤１
	KdTexture m_distributionPanel_2;   //配電盤２
	KdTexture m_BdistributionPanel_2;  //ボロボロの配電盤２
	KdTexture m_KdistributionPanel_2;  //壊れた配電盤２
	KdTexture m_steelFrame;            //鉄骨
	KdTexture m_warningLight;          //警告灯
	KdTexture m_electricLight;         //電灯
	KdTexture m_ventilation;           //通気口
	KdTexture m_Bventilation;          //ボロボロの通気口
	KdTexture m_Kventilation;          //壊れた通気口
	KdTexture m_outdoorUnit;           //室外機
	KdTexture m_BoutdoorUnit;          //ボロボロの室外機
	KdTexture m_KoutdoorUnit;          //壊れた室外機

	//壁用タイル

	KdTexture m_tile_1;
	KdTexture m_tile_2;
	KdTexture m_tile_3;
	KdTexture m_tile_4;
	KdTexture m_tile_5;
	KdTexture m_tile_6;
	KdTexture m_tile_7;
	KdTexture m_tile_8;
	KdTexture m_tile_9;
	KdTexture m_tile_10;
	KdTexture m_tile_11;
	KdTexture m_tile_12;
	KdTexture m_tile_13;
	KdTexture m_tile_14;
	KdTexture m_tile_15;
	KdTexture m_tile_16;

	//床用タイル

	KdTexture m_floortile_1;
	KdTexture m_floortile_2;
	KdTexture m_floortile_3;
	KdTexture m_floortile_4;
	KdTexture m_floortile_5;
	KdTexture m_floortile_6;
	KdTexture m_floortile_7;
	KdTexture m_floortile_8;
	KdTexture m_floortile_9;
	KdTexture m_floortile_10;
	KdTexture m_floortile_11;
	KdTexture m_floortile_12;
	KdTexture m_floortile_13;
	KdTexture m_floortile_14;
	KdTexture m_floortile_15;
	KdTexture m_floortile_16;
	//道用タイル
	KdTexture m_roadTex;

	//背景用タイル
	KdTexture m_BackgroundTex;

	//追加画像
	KdTexture m_bed;				  //ベッド
	KdTexture m_Bbed;				  //ボロボロのベッド
	KdTexture m_Kbed;				  //壊れたベッド
	KdTexture m_tv;					  //テレビ
	KdTexture m_Btv;				  //ボロボロのテレビ
	KdTexture m_Ktv;				  //壊れたテレビ
	KdTexture m_monitor;			  //モニター
	KdTexture m_Bmonitor;			  //ボロボロのモニター
	KdTexture m_Kmonitor;			  //壊れたモニター
	KdTexture m_locker;				  //ロッカー
	KdTexture m_Blocker;			  //ボロボロのロッカー
	KdTexture m_Klocker;			  //壊れたロッカー
	KdTexture m_chair;				  //椅子
	KdTexture m_Bchair;				  //ボロボロの椅子
	KdTexture m_Kchair;				  //壊れた椅子
	KdTexture m_experimentalapparatus_1;  //実験装置1
	KdTexture m_Bexperimentalapparatus_1; //ボロボロの実験装置1
	KdTexture m_Kexperimentalapparatus_1; //壊れた実験装置1
	KdTexture m_experimentalapparatus_2;  //実験装置2
	KdTexture m_Bexperimentalapparatus_2; //ボロボロの実験装置2
	KdTexture m_Kexperimentalapparatus_2; //壊れた実験装置2
	KdTexture m_exit;				  //出口
	KdTexture m_Bexit;				  //ボロボロの出口
	KdTexture m_Kexit;				  //壊れた出口
	KdTexture m_authenticationdevice; //認証端末
	KdTexture m_Bauthenticationdevice; //ボロボロの認証端末
	KdTexture m_Kauthenticationdevice; //壊れた認証端末
	KdTexture m_analyzer;			  //分析装置
	KdTexture m_Banalyzer;			  //ボロボロの分析装置
	KdTexture m_Kanalyzer;			  //壊れた分析装置
	KdTexture m_chemicalcabinet_1;	  //薬品棚1
	KdTexture m_Bchemicalcabinet_1;	  //ボロボロの薬品棚1
	KdTexture m_Kchemicalcabinet_1;	  //壊れた薬品棚1
	KdTexture m_chemicalcabinet_2;	  //薬品棚2
	KdTexture m_Bchemicalcabinet_2;	  //ボロボロの薬品棚2
	KdTexture m_Kchemicalcabinet_2;	  //壊れた薬品棚2


	//テクスチャ管理
	std::vector<KdTexture> m_textures;

	//マップデータ
	std::vector<MapData> m_maps;

	//マップテンプレート管理
	std::vector<MapTemplate>m_mapTemplates;

	//接続位置に表示させる扉
	KdTexture m_doorTex;
	KdTexture m_frontdoor;			  //正面ドア
	KdTexture m_Gfrontdoor;			  //瓦礫で防がれた正面ドア
	KdTexture m_slidingdoor;		  //横向きドア
	KdTexture m_Gslidingdoor;		  //瓦礫で防がれた横向きドア
	KdTexture m_angleddoor;			  //斜め横ドア
	KdTexture m_Gangleddoor;		  //瓦礫で防がれた斜め横ドア

	//=====================================================================
	//マップ内の画像　　　　　　ここまで
	//=====================================================================

	//マップデータ
	std::vector<std::vector<MapObject>> m_mapObjects;

	//オブジェクト配置初期化
	void InitObjects();

	//オブジェクト描画
	void DrawObjects(int MapID, const Math::Vector2& cameraPos);

	//道の描画
	void DrawRoads(int mapID, const Math::Vector2& cameraPos);
	void DrawFloors(int mapID, const Math::Vector2& cameraPos);
	void DrawWalls(int mapID, const Math::Vector2& cameraPos);
	void DrawCeilings(int mapID, const Math::Vector2& cameraPos);
	void DrawFacilities(int mapID, const Math::Vector2& cameraPos);
	void DrawDebris(int mapID, const Math::Vector2& cameraPos);
	void DrawDecorations(int mapID, const Math::Vector2& cameraPos);

	//マップテンプレート初期化
	void InitMapTemplates();

	std::vector<std::vector<MapObject>>m_floorObjects;
	std::vector<std::vector<MapObject>>m_ceilingObjects;
	std::vector<std::vector<MapObject>>m_facilityObjects;
	std::vector<std::vector<MapObject>>m_debrisObjects;
	std::vector<std::vector<MapObject>>m_decorationObjects;

	//=======================================
	//マップ配置データ　　重要！！
	//=======================================
	std::vector<std::vector<int>> m_mapData[12];

	MapTransition m_maptransition;

};