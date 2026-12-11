#pragma once
#include<vector>
#include"CharacterID.h"
#include"SkillID.h"

inline std::vector<SkillID>GetInitialSkills(CharacterID id)
{
	switch (id)
	{
	case CharacterID::Player:
		return{
			SkillID::Heal,
			SkillID::Fire

		};

		break;
	case CharacterID::Character1:
		return{
			SkillID::Ice,
			SkillID::AttackUp
		};
		break;
	case CharacterID::Character2:
		return{
			SkillID::AreaHeal,
			SkillID::DefenseDown
		};
		break;
	case CharacterID::Character3:
		return{
			SkillID::FireBlast,
			SkillID::Ice
		};
		break;
	case CharacterID::Character4:
		return{
			SkillID::Heal,
			SkillID::AttackUp
		};
		break;
	default:
		break;
	}
}