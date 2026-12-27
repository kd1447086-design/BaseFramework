#include "AttributeChangeUI.h"
#include <Windows.h>

void AttributeChangeUI::Init()
{
	m_isOpen = false;
	m_selectedIndex = 0;
}

void AttributeChangeUI::Open()
{
	m_isOpen = true;
	m_selectedIndex = 0;
}

void AttributeChangeUI::Close()
{
	m_isOpen = false;
}

void AttributeChangeUI::Update(Player& player)
{
	if (!m_isOpen)return;
	
	//キャンセル
	if (GetAsyncKeyState(VK_BACK) & 0x0001)
	{
		Close();
		return;
	}

	//上へ
	if (GetAsyncKeyState('W') & 0x0001)
	{
		m_selectedIndex--;

		if (m_selectedIndex < 0)
		{
			m_selectedIndex = 4;
		}
	}

	//下へ
	if (GetAsyncKeyState('S') & 0x0001)
	{
		m_selectedIndex++;

		if (m_selectedIndex > 4)
		{
			m_selectedIndex = 0;
		}
	}

	//属性決定
	if (GetAsyncKeyState(VK_RETURN) & 0x0001)
	{
		SkillElement selectedElement = SkillElement::None;

		switch (m_selectedIndex)
		{
		case 0:
		{
			selectedElement = SkillElement::Fire;
			break;
		}
		case 1:
		{
			selectedElement = SkillElement::Water;
			break;
		}
		case 2:
		{
			selectedElement = SkillElement::Ice;
			break;
		}
		case 3:
		{
			selectedElement = SkillElement::Lightning;
			break;
		}
		case 4:
		{
			selectedElement = SkillElement::Earth;
			break;
		}

		default:
			break;
		}
		//属性変更とクールタイム
		if (selectedElement != SkillElement::None)
		{
			if (player.TryChangeElement(selectedElement))
			{
				Close();
			}
		}
		
	}
}

void AttributeChangeUI::Draw(const Player& player)
{
	if (!m_isOpen)return;
	
	//画面背景
	Math::Color bgColor(0, 0, 0, 0.85f);

	KdShaderManager::GetInstance().m_spriteShader.DrawBox(0, 0, 900, 500, &bgColor);

	//タイトル
	KdShaderManager::GetInstance().m_spriteShader.DrawString(-180, 200, "ATTRIBUTE CHANGE", Math::Color(1, 1, 1, 1));

	//属性一覧
	const char* attributeNames[] =
	{
		"FIRE",
		"WATER",
		"ICE",
		"THUNDER",
		"EARTH"
	};

	const char* attributeJapanese[] =
	{
		"   炎属性",
		"  水属性",
		"    氷属性",
		"雷属性",
		"  土属性"
	};

	Math::Color selectedColor(1, 1, 0, 1);
	Math::Color normalColor(1, 1, 1, 1);

	for (int i = 0; i < 5; i++)
	{
		int posY = 120 - i * 65;

		std::string text = attributeNames[i];
		text += " ";
		text += attributeJapanese[i];

		if (i == m_selectedIndex)
		{
			text = ">" + text;
		}
		else
		{
			text = " " + text;
		}
		KdShaderManager::GetInstance().m_spriteShader.DrawString(-100, posY, text.c_str(), (i == m_selectedIndex) ? selectedColor : normalColor);
	}
	//現在の属性
	std::string currentText = "CURRENT : ";

	switch (player.GetCurrentElement())
	{
	case SkillElement::Fire:
	{
		currentText += "FIRE";
		break;
	}
	case SkillElement::Water:
	{
		currentText += "WATER";
		break;
	}
	case SkillElement::Ice:
	{
		currentText += "ICE";
		break;
	}
	case SkillElement::Lightning:
	{
		currentText += "THUNDER";
		break;
	}
	case SkillElement::Earth:
	{
		currentText += "EARTH";
		break;
	}
	default:
		currentText += "NONE";
		break;
	}

	KdShaderManager::GetInstance().m_spriteShader.DrawString(-350, -180, currentText.c_str(), Math::Color(0.5f, 0.8f, 1, 1));

	//操作説明
	KdShaderManager::GetInstance().m_spriteShader.DrawString(-300, -230, "UP / DOWN : SELECT    ENTER : CONFIRM\nBACKSPACE : CANCEL", Math::Color(0.8f, 0.8f, 0.8f, 1));
}

