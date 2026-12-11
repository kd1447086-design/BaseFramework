#include"main.h"
#include"Party.h"

//初期化
void Party::Init()
{
	//５人のキャラクターを生成・初期化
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
//キャラクター取得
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

//戦闘メンバー取得
Player* Party::GetBattleMember(int index)
{
	if (index < 0 || index >=static_cast<int>(m_battleMembers.size()))
		return nullptr;

	return GetMember(m_battleMembers[index]);
}
//控えメンバー取得
Player* Party::GetReserveMember(int index)
{
	if (index < 0 || index >= static_cast<int>(m_reserveMembers.size()))
		return nullptr;

	return GetMember(m_reserveMembers[index]);
}
//仲間加入
void Party::JoinMember(CharacterID id)
{
	//すでに加入している場合は何もしない
	for (auto member:m_joinedMembers)
	{
		if (member == id)
			return;
	}
	//最大５人
	if (m_joinedMembers.size() >= 5)
		return;

	m_joinedMembers.push_back(id);
	//戦闘メンバーは最大３人
	if (m_battleMembers.size() < 3)
	{
		m_battleMembers.push_back(id);
	}
	//控えは最大２人
	else if (m_reserveMembers.size() < 2)
	{
		m_reserveMembers.push_back(id);
	}
}
//戦闘メンバー数取得
int Party::GetBattleMemberCount() const
{
	return static_cast<int>(m_battleMembers.size());
}
//加入人数取得
int Party::GetJoinedMemberCount() const
{
	return static_cast<int>(m_joinedMembers.size());
}