#pragma once

#include "../SDK/SDK.h"

//Everything the menu can change. The defaults match how the base behaves without a menu.
namespace Vars
{
	enum ETeams {
		TEAMS_BOTH = 0,
		TEAMS_SURVIVORS,
		TEAMS_INFECTED
	};

	struct NoSpread_t {
		bool m_bEnabled = true;
		bool m_bSpread = true;
		bool m_bPunch = true;
	};

	struct Movement_t {
		bool m_bBunnyhop = true;
		bool m_bAutoStrafe = true;
		bool m_bAntiFallDamage = true;
	};

	struct Speed_t {
		bool m_bEnabled = true;
		int m_nKey = VK_XBUTTON1;
		int m_nExtraMoves = 5;
	};

	struct Players_t {
		bool m_bEnabled = true;
		int m_nTeams = TEAMS_BOTH;
		bool m_bName = true;
		bool m_bHealth = true;
		bool m_bWeapon = true;
		Color m_clrName = { 255, 255, 255, 255 };
		Color m_clrWeapon = { 204, 204, 204, 255 };
	};

	struct Items_t {
		bool m_bEnabled = true;
		bool m_bGuns = true;
		bool m_bHealing = true;
		bool m_bThrowables = true;
	};

	struct View_t {
		bool m_bNoVisualRecoil = true;
		bool m_bViewmodelFOV = true;
		int m_nViewmodelFOV = 100;
	};

	struct Menu_t {
		int m_nKey = VK_INSERT;
		Color m_clrAccent = { 220, 104, 48, 255 };
	};

	inline NoSpread_t NoSpread;
	inline Movement_t Movement;
	inline Speed_t Speed;
	inline Players_t Players;
	inline Items_t Items;
	inline View_t View;
	inline Menu_t Menu;

	void Reset();
}
