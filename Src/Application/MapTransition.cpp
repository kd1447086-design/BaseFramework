
#include "MapTransition.h"

//===================================
//初期化
//===================================
void MapTransition::Init()
{
    m_mapConnections.clear();

    //扉画像読み込み
    m_doorRightTex.Load("Texture/研究所/斜め横_通常右ドア.png");
    m_doorLeftTex.Load("Texture/研究所/斜め横_通常左ドア.png");

    //0→1の落とし穴テクスチャ
    m_holeTex.Load("Texture/１面/落とし穴.png");

    InitConnections();
}
//===================================
//マップ接続情報初期化
//===================================
void MapTransition::InitConnections()
{
    m_mapConnections =
    {
        //===================================
        // マップ移動接続データ
        //===================================

        // Map0 → Map1（既存・維持）
        { 0,1,400,500,-100,0,Math::Vector2(-500,500), true},

        // Map1 → Map2（既存・維持）
        { 1,2,850,900,-50,50,Math::Vector2(-1400,0),true },

        // Map2 → Map1（既存・維持）
        { 2,1,-1500,-1450,-250,250,Math::Vector2(800,0) ,false},

        // Map2 → Map3
        { 2,3,1350,1400,50,100,Math::Vector2(-1400,0), true },

        // Map3 → Map2
        { 3,2,-1500,-1450,-50,50,Math::Vector2(1350,75), false },

        // Map3 → Map4
        { 3,4,1450,1500,-50,50,Math::Vector2(-900,0) ,true},

        // Map4 → Map3
        { 4,3,-1000,-950,-50,50,Math::Vector2(1400,0),false },

        // Map4 → Map5
        { 4,5,950,1000,-50,50,Math::Vector2(-650,0),true },

        // Map5 → Map4
        { 5,4,-750,-700,-50,50,Math::Vector2(900,0) ,false},

        // Map5 → Map6
        { 5,6,700,750,-50,50,Math::Vector2(-1400,0) ,true},

        // Map6 → Map5
        { 6,5,-1500,-1450,-50,50,Math::Vector2(650,0) ,false},

        // Map6 → Map7
        { 6,7,1450,1500,-50,50,Math::Vector2(-1400,0) ,true},

        // Map7 → Map6
        { 7,6,-1500,-1450,-50,50,Math::Vector2(1400,0) ,false},

        // Map7 → Map8
        { 7,8,1450,1500,-50,50,Math::Vector2(-400,0) ,true},

        // Map8 → Map7
        { 8,7,-500,-450,-50,50,Math::Vector2(1400,0) ,false},

        // Map8 → Map9
        { 8,9,450,500,-50,50,Math::Vector2(-1400,0) ,true},

        // Map9 → Map8
        { 9,8,-1500,-1450,-50,50,Math::Vector2(400,0) ,false},

        // Map9 → Map10
        { 9,10,1450,1500,-50,50,Math::Vector2(-900,0) ,true},

        // Map10 → Map9
        { 10,9,-1000,-950,-50,50,Math::Vector2(1400,0) ,false},

        // Map10 → Map11
        { 10,11,950,1000,-50,50,Math::Vector2(-150,0) ,true},

        // Map11 → Map10
        { 11,10,-250,-200,-50,50,Math::Vector2(900,0) ,false},
    };
}

//===================================
//マップ移動判定
//===================================
bool MapTransition::CheckTransition(
    int currentMapID,
    const Math::Vector2& playerPos,
    int& nextMapID,
    Math::Vector2& spawnPos
) const
{
    for (const auto& connection : m_mapConnections)
    {
        if (connection.fromMapID != currentMapID)
        {
            continue;
        }

        if (playerPos.x >= connection.minX &&
            playerPos.x <= connection.maxX &&
            playerPos.y >= connection.minY &&
            playerPos.y <= connection.maxY)
        {
            nextMapID = connection.toMapID;
            spawnPos = connection.spawnPos;

            return true;
        }
    }

    return false;
}
//===================================
//接続扉の描画
//===================================
void MapTransition::Draw(
    int currentMapID,
    const Math::Vector2& cameraPos
)
{
    if (!m_showDebugDoor)return;

    for (const auto& connection : m_mapConnections)
    {
        //現在のマップ以外は描画しない
        if (connection.fromMapID != currentMapID)
        {
            continue;
        }

        //移動判定範囲の中心座標
        float centerX = (connection.minX + connection.maxX) / 2.0f;
        float centerY = (connection.minY + connection.maxY) / 2.0f;

        //描画するテクスチャ
        KdTexture* doorTex = nullptr;

        //Map0 → Map1 は落とし穴
        if (connection.fromMapID == 0 &&
            connection.toMapID == 1)
        {
            doorTex = &m_holeTex;
        }
        else
        {
            //通常の扉
            if (connection.isRightDoor)
            {
                doorTex = &m_doorRightTex;
            }
            else
            {
                doorTex = &m_doorLeftTex;
            }
        }

        //描画
        SHADER.m_spriteShader.DrawTex(
            doorTex,
            (int)(centerX - cameraPos.x),
            (int)(centerY - cameraPos.y),
            100,
            100
        );

    }
}