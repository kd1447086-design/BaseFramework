#pragma once
#include "Src/Application/CharacterID.h"

struct CharacterData
{
	CharacterID id;

	const char* name;

	int maxHP;
	int maxMP;

	int attack;
	int defense;

};

inline CharacterData GetCharacterData(CharacterID id)
{
	switch (id)
	{
	case CharacterID::Player:
		return { id,"ålŒö",100,100,10,5 };

		break;
	case CharacterID::Character1:
		return { id,"’‡ŠÔ‚P",150,50,15,8 };

		break;
	case CharacterID::Character2:
		return { id,"’‡ŠÔ‚Q",80,180,8,3 };

		break;
	case CharacterID::Character3:
		return { id,"’‡ŠÔ‚R",120,120,12,6 };

		break;
	case CharacterID::Character4:
		return { id,"’‡ŠÔ‚S",100,100,10,5 };

		break;
	default:
		return { CharacterID::Player,"ålŒö",100,100,10,5 };

		break;
	}
}