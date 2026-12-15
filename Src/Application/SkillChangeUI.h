
#pragma once

#include "Player.h"

#include <string>

class SkillChangeUI
{
private:

	//画面を開いているか
	bool m_isOpen = false;

	//変更するスキル枠（1 または 2）
	int m_selectedSlot = 1;

	//選択中のスキル番号
	int m_selectedIndex = 0;

	//メッセージ
	std::string m_message;

	//一覧の戦闘位置を管理する
	int m_scrollOffset = 0;

	bool m_prevW = false;
	bool m_prevS = false;
public:

	//初期化
	void Init();

	//画面を開く
	void Open();

	//画面を閉じる
	void Close();

	//更新
	void Update(Player& player);

	//描画
	void Draw(const Player& player);

	//画面を開いているか
	bool IsOpen() const
	{
		return m_isOpen;
	}
};
