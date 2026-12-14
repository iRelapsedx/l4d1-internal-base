#pragma once

#include "../DrawManager/DrawManager.h"
#include "../L4D/Interfaces/Steam.h"

class CGlobal_Avatars
{
private:
	struct Avatar_t {
		int m_nImage = 0;
		int m_nTexture = -1;
		float m_flNextCheck = 0.0f;
	};

public:
	//The texture with a player's Steam avatar, -1 for bots and for as long as Steam doesn't have it
	int Get(const int nIndex);

private:
	bool Init();
	void Update(const unsigned int nAccountID, Avatar_t& Avatar) const;

private:
	ISteamFriends* m_pFriends = nullptr;
	ISteamUtils* m_pUtils = nullptr;
	bool m_bInitialized = false;

	std::map<unsigned int, Avatar_t> m_Avatars = { };
};

namespace G { inline CGlobal_Avatars Avatars; }
