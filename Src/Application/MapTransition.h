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

    //扉の向き
    bool isRightDoor = true;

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

    //接続扉の描画
    void Draw(int currentMapID, const Math::Vector2& cameraPos);

    //接続情報の取得
    const std::vector<MapConnection>& GetConnections() const
    {
        return m_mapConnections;
    }

private:

    //マップ接続情報
    std::vector<MapConnection> m_mapConnections;

    //扉画像
    KdTexture m_doorRightTex;
    KdTexture m_doorLeftTex;
    
    //落とし穴用テクスチャ
    KdTexture m_holeTex;

    //デバッグ扉表示
    bool m_showDebugDoor = true;

    //接続情報の初期化
    void InitConnections();
};