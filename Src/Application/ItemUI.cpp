#include"main.h"
#include"ItemUI.h"

//初期化
void ItemUI::Init()
{
	m_selectIndex = 0;
	m_isDetailOpen = false;
	m_isCloseRequested = false;

	m_prevUp = false;
	m_prevDown = false;
	m_prevF = false;
	m_prevBack = false;

}

//更新
void ItemUI::Update()
{
	bool upNow = (GetAsyncKeyState('W') & 0x8000) != 0;
	bool downNow = (GetAsyncKeyState('S') & 0x8000) != 0;
	bool fNow = (GetAsyncKeyState('F') & 0x8000) != 0;
	bool backNow = (GetAsyncKeyState(VK_BACK) & 0x8000) != 0;

	if (m_isDetailOpen)
	{
		if (backNow && !m_prevBack)
		{
			m_isDetailOpen = false;
		}
	}
	else
	{
		if (upNow && !m_prevUp)
		{
			m_selectIndex--;

			if (m_selectIndex < 0)
			{
				m_selectIndex = m_itemCount - 1;
			}
		}

		if (downNow && !m_prevDown)
		{
			m_selectIndex++;

			if (m_selectIndex >= m_itemCount)
			{
				m_selectIndex = 0;
			}
		}

		if (fNow && !m_prevF)
		{
			m_isDetailOpen = true;
		}

		if (backNow && !m_prevBack)
		{
			m_isCloseRequested = true;
		}
	}

	m_prevUp = upNow;
	m_prevDown = downNow;
	m_prevF = fNow;
	m_prevBack = backNow;

}

//描画
void ItemUI::Draw()
{
	if (m_isDetailOpen)
	{
		const ItemData& item = m_items[m_selectIndex];

		SHADER.m_spriteShader.DrawString(-100, 200, "ITEM DETAIL", Math::Color(1, 1, 1, 1));

		SHADER.m_spriteShader.DrawString(-100, 120, item.name, Math::Color(1, 1, 0, 1));

		char amountText[64];
		sprintf_s(amountText, "Amount : %d", item.amount);

		SHADER.m_spriteShader.DrawString(-100, 60, amountText, Math::Color(1, 1, 1, 1));

		SHADER.m_spriteShader.DrawString(-100, 0, item.description, Math::Color(1, 1, 1, 1));

		SHADER.m_spriteShader.DrawString(-180, -250, "Backspace : Return", Math::Color(1, 1, 1, 1));

		return;
	}

	SHADER.m_spriteShader.DrawString(0, 250, "ITEM", Math::Color(1, 1, 1, 1));

	SHADER.m_spriteShader.DrawString(-180, -250, "W / S : Select", Math::Color(1, 1, 1, 1));

	SHADER.m_spriteShader.DrawString(250, -250, "F : Detail", Math::Color(1, 1, 1, 1));

	SHADER.m_spriteShader.DrawString(-180, -270, "Backspace : Return", Math::Color(1, 1, 1, 1));

	for (int i = 0; i < m_itemCount; i++)
	{
		int posY = 150 - i * 70;

		if (m_selectIndex == i)
		{
			SHADER.m_spriteShader.DrawString(-100, posY, ">", Math::Color(1, 1, 0, 1));
		}

		SHADER.m_spriteShader.DrawString(-50, posY, m_items[i].name, Math::Color(1, 1, 1, 1));

		char amountText[64];
		sprintf_s(amountText, "x %d", m_items[i].amount);

		SHADER.m_spriteShader.DrawString(250, posY, amountText, Math::Color(1, 1, 1, 1));

	}
}

//状態をリセット
void ItemUI::Reset()
{
	m_selectIndex = 0;
	m_isDetailOpen = false;
	m_isCloseRequested = false;

	m_prevUp   = false;
	m_prevDown = false;
	m_prevF    = false;
	m_prevBack = false;

}