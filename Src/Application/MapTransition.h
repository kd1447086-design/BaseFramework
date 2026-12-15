
#pragma once

#include <vector>

//マップ接続情報
struct MapConnection
{
    int fromMapID = 0;
    int toMapID = 0;

    float minX = 0.0f;
    float maxX = 0.0f;
    float minY = 0.0f;
    float maxY = 0.0f;

    Math::Vector2 spawnPos;
};

class MapTransition
{
public:

    //初期化
    void Init();

    //マップ移動判定
    bool CheckTransition(
        int currentMapID,
        const Math::Vector2& playerPos,
        int& nextMapID,
        Math::Vector2& spawnPos
    ) const;

    //接続情報の取得
    const std::vector<MapConnection>& GetConnections() const
    {
        return m_mapConnections;
    }

private:

    //マップ接続情報
    std::vector<MapConnection> m_mapConnections;

    //接続情報の初期化
    void InitConnections();
};
