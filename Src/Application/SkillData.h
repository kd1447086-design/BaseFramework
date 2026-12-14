#pragma once
#include<vector>
#include"CharacterID.h"
#include"SkillID.h"

enum class SkillElement
{
	None,
	Physical,
	Fire,
	Ice,
	Water,
	Earth,
	Light,
	Dark,
	Wind
};

//スキル対象
enum class SkillTarget
{
	SingleEnemy,
	AllEnemies,
	Self,
	AllAllies
};

//スキル基本情報
struct SkillData
{
	SkillID id;
	const char* name;

	int mpCost;

	SkillElement element;
	SkillTarget target;

	float powerRate;
	float duration;
};

inline std::vector<SkillID>GetInitialSkills(CharacterID id)
{
	switch (id)
	{
	case CharacterID::Player:
		return{
			SkillID::FireBlast,
			SkillID::IceBlast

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
		return{};
		break;
	}
}

inline SkillData GetSkillData(SkillID id)
{
	switch (id)
	{
	case SkillID::None:
		return{ SkillID::None,"なし",0,SkillElement::None,SkillTarget::Self,0.0f,0.0f };

	case SkillID::Heal:
		return{ id,"ヒール",15,SkillElement::None,SkillTarget::Self,0.0f,0.0f };

	case SkillID::AreaHeal:
		return{ id,"エリアヒール",30,SkillElement::None,SkillTarget::AllAllies,0.0f,0.0f };

	case SkillID::Fire:
		return{ id,"フレイム",15,SkillElement::Fire,SkillTarget::SingleEnemy,1.2f,0.0f };

	case SkillID::FireBlast:
		return{ id,"紅蓮",30,SkillElement::Fire,SkillTarget::SingleEnemy,2.0f,0.0f };

	case SkillID::Water:
		return{ id,"流撃",25,SkillElement::Water,SkillTarget::AllEnemies,0.6,0.0f };

	case SkillID::WaterBlast:
		return{ id,"ウォーターブラスト",80,SkillElement::Water,SkillTarget::AllEnemies,2.5,0.0f };

	case SkillID::Ice:
		return{ id,"アイスランス",15,SkillElement::Ice,SkillTarget::SingleEnemy,1.2f,0.0f };

	case SkillID::IceBlast:
		return{ id,"アイスブラスト",30,SkillElement::Ice,SkillTarget::SingleEnemy,2.0f,0.0f };

		//雷属性強攻撃　ライトニングスマッシュ

	case SkillID::AttackUp:
		return{ id,"攻撃力UP",20,SkillElement::None,SkillTarget::Self,0.0f,10.0f };

	case SkillID::DefenseDown:
		return{ id,"防御力ダウン",20,SkillElement::None,SkillTarget::SingleEnemy,0.0f,10.0f };

	default:
		return{ SkillID::None,"なし",0,SkillElement::None,SkillTarget::Self,0.0f,0.0f };
	}
}