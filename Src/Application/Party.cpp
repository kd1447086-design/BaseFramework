#include<algorithm>

#include"Src/Application/main.h"
#include"Party.h"

void Party::Init()
{
	//5人のキャラクターを生成・初期化
	m_members[0].Init(CharacterID::Player);
	m_members[1].Init(CharacterID::Character1);
	m_members[2].Init(CharacterID::Character2);
	m_members[3].Init(CharacterID::Character3);
	m_members[4].Init(CharacterID::Character4);

	m_joinedMembers.clear();
	m_battleMembers.clear();
	m_reserveMembers.clear();

	//最初は主人公だけ
	JoinMember(CharacterID::Player);

}
Player* Party::GetBattleMember(int index)
{
	if (index < 0 || index >= static_cast<int>(m_battleMembers.size()))
		return nullptr;

	return GetMember(m_battleMembers[index]);
}
Player* Party::GetMember(CharacterID id)
{
	switch (id)
	{
	case CharacterID::Player:
		return &m_members[0];

		break;
	case CharacterID::Character1:
		return &m_members[1];

		break;
	case CharacterID::Character2:
		return &m_members[2];

		break;
	case CharacterID::Character3:
		return &m_members[3];

		break;
	case CharacterID::Character4:
		return &m_members[4];

		break;
	default:
		break;
	}
}
void Party::JoinMember(CharacterID id)
{
	//既に加入済みなら何もしない
	for (const auto& member : m_joinedMembers)
	{
		if (member == id)
		{
			return;
		}
	}
	//加入メンバーに追加
	m_joinedMembers.push_back(id);

	//戦闘メンバーは3人未満なら戦闘枠へ
	if (m_battleMembers.size() < 3)
	{
		m_battleMembers.push_back(id);
	}
	//それ以外は控室へ
	else if (m_reserveMembers.size() < 2)
	{
		m_reserveMembers.push_back(id);
	}
}

int Party::GetBattleMemberCount()const
{
	return static_cast<int>(m_battleMembers.size());
}