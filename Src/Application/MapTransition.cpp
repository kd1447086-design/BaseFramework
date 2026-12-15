
#include "MapTransition.h"

//===================================
//初期化
//===================================
void MapTransition::Init()
{
    m_mapConnections.clear();

    InitConnections();
}

//===================================
//マップ接続情報初期化
//===================================

void MapTransition::InitConnections()
{
    m_mapConnections =
    {
        //縦移動===========================================
        { 0,1,400,500,-100,0,Math::Vector2(-500,500) },
        { 1,2,850,900,-50,50,Math::Vector2(0,500) },
        { 2,1,-900,-850,-50,50,Math::Vector2(500,-450) },
        { 2,3,850,900,-50,50,Math::Vector2(0,500) },
        { 3,2,-900,-850,-50,50,Math::Vector2(500,-450) },
        { 3,4,850,900,-50,50,Math::Vector2(0,500) },
        { 4,3,-900,-850,-50,50,Math::Vector2(500,-450) },
        { 4,5,850,900,-50,50,Math::Vector2(0,500) },
        { 5,4,-900,-850,-50,50,Math::Vector2(500,-450) },
        { 5,6,850,900,-50,50,Math::Vector2(0,500) },
        { 6,5,-900,-850,-50,50,Math::Vector2(500,-450) },
        { 6,7,850,900,-50,50,Math::Vector2(0,500) },
        { 7,6,-900,-850,-50,50,Math::Vector2(500,-450) },
        { 7,8,850,900,-50,50,Math::Vector2(0,500) },
        { 8,7,-900,-850,-50,50,Math::Vector2(500,-450) },

        //上下移動===========================================
        { 8,9,300,400,-550,-450,Math::Vector2(0,500) },
        { 9,8,450,550,500,600,Math::Vector2(500,-450) },

        //縦移動===========================================
        { 9,10,850,900,-50,50,Math::Vector2(0,500) },
        { 10,9,-900,-850,-50,50,Math::Vector2(500,-450) },
        { 10,11,850,900,-50,50,Math::Vector2(0,500) },
        { 11,10,-900,-850,-50,50,Math::Vector2(500,-450) },
        { 11,12,850,900,-50,50,Math::Vector2(0,500) },
        { 12,11,-900,-850,-50,50,Math::Vector2(500,-450) }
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
