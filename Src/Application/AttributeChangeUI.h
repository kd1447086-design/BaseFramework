#pragma once
#include "Player.h"

class AttributeChangeUI
{
public:
	void Init();

	void Open();

	void Close();

	void Update(Player& player);

	void Draw(const Player& player);

	bool IsOpen()const
	{
		return m_isOpen;
	}

private:
	bool m_isOpen = false;

	//‘I‘ğ’†‚Ì‘®«
	int m_selectedIndex = 0;

};