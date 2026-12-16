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

	//Your own avatar and Steam name, which are there outside a map too. -1 and empty for as long as Steam doesn't have them.
	int GetLocal();
	const std::wstring& GetLocalName();

private:
	bool Init();
	void Update(const unsigned int nAccountID, Avatar_t& Avatar) const;
	void Load(const SteamID_t nSteamID, Avatar_t& Avatar) const;
	void UpdateLocal();

private:
	ISteamFriends* m_pFriends = nullptr;
	ISteamUtils* m_pUtils = nullptr;
	ISteamUser* m_pUser = nullptr;
	bool m_bInitialized = false;

	std::map<unsigned int, Avatar_t> m_Avatars = { };

	//Yours, looked at again once a second
	Avatar_t m_Local = { };
	std::wstring m_strLocalName = { };
	unsigned long long m_nLocalNextCheck = 0u;
};

namespace G { inline CGlobal_Avatars Avatars; }
