
#include "SkillChangeUI.h"

//===================================
//初期化
//===================================
void SkillChangeUI::Init()
{
	m_isOpen = false;
	m_selectedSlot = 1;
	m_selectedIndex = 0;
	m_message.clear();
}

//===================================
//画面を開く
//===================================
void SkillChangeUI::Open()
{
	m_isOpen = true;
	m_selectedSlot = 1;
	m_selectedIndex = 0;
	m_message.clear();
}

//===================================
//画面を閉じる
//===================================
void SkillChangeUI::Close()
{
	m_isOpen = false;
	m_message.clear();
}

//===================================
//更新
//===================================
void SkillChangeUI::Update(Player& player)
{
	if (!m_isOpen)return;

	//キャンセル
	if (GetAsyncKeyState(VK_BACK) & 0x0001)
	{
		Close();
		return;
	}

	//変更するスキル枠を選択
	if (GetAsyncKeyState('E') & 0x0001)
	{
		m_selectedSlot = 1;
		m_message.clear();
	}

	if (GetAsyncKeyState('R') & 0x0001)
	{
		m_selectedSlot = 2;
		m_message.clear();
	}

	int skillCount = player.GetLearnedSkillCount();

	if (skillCount <= 0)return;

	//上のスキル
	if (GetAsyncKeyState(VK_UP) & 0x0001)
	{
		m_selectedIndex--;

		if (m_selectedIndex < 0)
		{
			m_selectedIndex = skillCount - 1;
		}

		m_message.clear();
	}

	//下のスキル
	if (GetAsyncKeyState(VK_DOWN) & 0x0001)
	{
		m_selectedIndex++;

		if (m_selectedIndex >= skillCount)
		{
			m_selectedIndex = 0;
		}

		m_message.clear();
	}

	//スキル変更決定
	if (GetAsyncKeyState(VK_RETURN) & 0x0001)
	{
		SkillID skill = player.GetLearnedSkill(m_selectedIndex);

		if (player.GetEquippedSkill(m_selectedSlot) == skill)
		{
			m_message = "すでに装備されています";
			return;
		}

		if (player.GetEquippedSkill(m_selectedSlot == 1 ? 2 : 1) == skill)
		{
			m_message = "もう片方の枠に装備されています";
			return;
		}

		if (player.GetMP() < 40)
		{
			m_message = "MPが足りません";
			return;
		}

		if (player.ChangeEquippedSkill(m_selectedSlot, skill))
		{
			m_message = "スキルを変更しました";
		}
	}
}


//===================================
//描画
//===================================
void SkillChangeUI::Draw(const Player& player)
{
	if (!m_isOpen)return;

	//画面背景
	Math::Color bgColor(0, 0, 0, 0.85f);

	KdShaderManager::GetInstance().m_spriteShader.DrawBox(
		0, 0, 900, 500,
		&bgColor
	);

	//タイトル
	KdShaderManager::GetInstance().m_spriteShader.DrawString(
		-180, 210, "SKILL CHANGE",
		Math::Color(1, 1, 1, 1)
	);

	//現在のMP
	std::string mpText = "MP : " + std::to_string(player.GetMP());

	KdShaderManager::GetInstance().m_spriteShader.DrawString(
		-380, 145, mpText.c_str(),
		Math::Color(0.5f, 0.8f, 1, 1)
	);

	//変更する枠
	std::string slot1 = (m_selectedSlot == 1) ? "> E : SKILL 1" : "  E : SKILL 1";
	std::string slot2 = (m_selectedSlot == 2) ? "> R : SKILL 2" : "  R : SKILL 2";

	KdShaderManager::GetInstance().m_spriteShader.DrawString(
		-350, 90, slot1.c_str(),
		Math::Color(1, 1, 0, 1)
	);

	KdShaderManager::GetInstance().m_spriteShader.DrawString(
		-350, 40, slot2.c_str(),
		Math::Color(1, 1, 0, 1)
	);

	//習得済みスキル一覧
	int skillCount = player.GetLearnedSkillCount();

	for (int i = 0; i < skillCount; i++)
	{
		SkillID skill = player.GetLearnedSkill(i);
		SkillData data = GetSkillData(skill);

		std::string text = data.name;
		text += "  MP:";
		text += std::to_string(data.mpCost);

		if (i == m_selectedIndex)
		{
			text = "> " + text;
		}
		else
		{
			text = "  " + text;
		}

		KdShaderManager::GetInstance().m_spriteShader.DrawString(
			-100, 100 - i * 45, text.c_str(),
			Math::Color(1, 1, 1, 1)
		);
	}

	//操作説明
	KdShaderManager::GetInstance().m_spriteShader.DrawString(
		-350, -230,
		"UP / DOWN : SELECT    ENTER : DECIDE    BACKSPACE : CANCEL",
		Math::Color(0.8f, 0.8f, 0.8f, 1)
	);

	//メッセージ
	if (!m_message.empty())
	{
		KdShaderManager::GetInstance().m_spriteShader.DrawString(
			-100, -170, m_message.c_str(),
			Math::Color(1, 0.7f, 0.3f, 1)
		);
	}
}
