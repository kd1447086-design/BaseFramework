#pragma once

class Effect
{
private:
    KdTexture m_texture;
    Math::Vector2 m_pos = { 0.0f, 0.0f };

    float m_age = 0.0f;
    float m_lifetime = 0.3f;
    float m_size = 128.0f;

    bool m_active = false;

    bool m_loop = false;

    //スプライトシート用
    int m_frameCount = 1;
    int m_currentframe = 0;
    float m_frameTimer = 0.0f;
    float m_frameInterval = 0.0f;

    int m_spriteWidth = 0;
    int m_spriteHeight = 0;

    bool m_isAnimsted = false;
    bool m_flipX = false;

public:
    void Init(const char* fileName, float lifetime, float size);
    void Release();
    void Update();
    void Draw();

    void Play(float x, float y, bool loop = false);
    void Stop()
    {
        m_active = false;
        m_loop = false;
    }

    void SetPos(float x, float y)
    {
        m_pos.x = x;
        m_pos.y = y;
    }

    bool IsActive() const { return m_active; }

    //スプライトシート設定
    void InitAnimation(int frameCount, int spriteWidth, int spriteHeight, float frameInterval);

    void SetFlip(bool flip)
    {
        m_flipX = flip;
    }
};
