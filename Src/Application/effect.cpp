#include "main.h"
#include "Effect.h"

void Effect::Init(const char* fileName, float lifetime, float size)
{
    m_lifetime = lifetime;
    m_size = size;
    m_age = 0.0f;
    m_active = false;

    m_texture.Load(fileName);
}

void Effect::Release()
{
    m_texture.Release();
}

void Effect::Play(float x, float y, bool loop)
{
    m_pos.x = x;
    m_pos.y = y;

    m_age = 0.0f;
    m_active = true;
    m_loop = loop;

    m_currentframe = 0;
    m_frameTimer = 0.0f;
}

void Effect::Update()
{
    if (!m_active) return;

    float deltaTime = 1.0f / 60.0f;

    m_age += deltaTime;

    if (m_isAnimsted)
    {
        m_frameTimer += deltaTime;

        if (m_frameTimer >= m_frameInterval)
        {
            m_frameTimer = 0.0f;
            m_currentframe++;

            if (m_currentframe >= m_frameCount)
            {
                if (m_loop)
                {
                    m_currentframe = 0;
                }
                else
                {
                    m_active = false;
                    return;
                }
            }
        }
    }

    if (m_age >= m_lifetime)
    {
        if (m_loop)
        {
            m_age = 0.0f;
        }
        else
        {
            m_active = false;
        }
    }
}

void Effect::Draw()
{
    if (!m_active) return;

    float alpha = 1.0f;
        
    if (!m_loop)
    {
        alpha = 1.0f - (m_age / m_lifetime);
    }

    if (alpha < 0.0f) alpha = 0.0f;
    if (alpha > 1.0f) alpha = 1.0f;

    Math::Color color(1.0f, 1.0f, 1.0f, alpha);

    if (m_isAnimsted)
    {
        Math::Rectangle srcRect =
        {
            m_currentframe * m_spriteWidth,0,m_spriteWidth,m_spriteHeight
        };


        SHADER.m_spriteShader.DrawTex(
            &m_texture,
            (int)m_pos.x,
            (int)m_pos.y,
            (int)m_size,
            (int)m_size,
            &srcRect,
            &color
        );
    }
    else
    {
        SHADER.m_spriteShader.DrawTex(&m_texture, (int)m_pos.x, (int)m_pos.y, (int)m_size, (int)m_size, nullptr, &color);
    }
}

void Effect::InitAnimation(int frameCount, int spriteWidth, int spriteHeight, float frameInterval)
{
    m_frameCount = frameCount;
    m_spriteWidth = spriteWidth;
    m_spriteHeight = spriteHeight;
    m_frameInterval = frameInterval;

    m_currentframe = 0;
    m_frameTimer = 0.0f;
    m_isAnimsted = true;

}