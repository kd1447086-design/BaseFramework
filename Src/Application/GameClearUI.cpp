#include "main.h"
#include "GameClearUI.h"

// ‰Šú‰»
void GameClearUI::Init()
{
    m_selectIndex = 0;

    m_isDecisionRequested = false;

    m_prevUp = false;
    m_prevDown = false;
    m_prevF = false;

    // ”wŒi‰æ‘œ‚ğ“Ç‚İ‚Ş
    m_backgroundTex.Load("Texture/GameClear_Background.png");
}
