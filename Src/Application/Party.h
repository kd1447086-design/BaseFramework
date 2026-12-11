#pragma once

#include <array>
#include "Src/Application/Player.h"
#include <vector>


class Party
{
public:
	//初期化
	void Init();

	//キャラクター取得
	Player* GetMember(CharacterID id);

	//戦闘メンバー取得
	Player* GetBattleMember(int index);

	//控えメンバー取得
	Player* GetReserveMember(int index);

	//仲間加入
	void JoinMember(CharacterID id);

	//戦闘メンバー数取得
	int GetBattleMemberCount() const;

	//加入人数取得
	int GetJoinedMemberCount() const;

private:
	//全キャラクター５人
	std::array<Player, 5>m_members;
	
	//加入済みキャラクター
	std::vector<CharacterID>m_joinedMembers;

	//戦闘メンバー
	std::vector<CharacterID>m_battleMembers;

	//控えメンバー
	std::vector<CharacterID>m_reserveMembers;

};