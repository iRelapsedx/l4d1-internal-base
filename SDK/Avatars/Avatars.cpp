#include "Avatars.h"

int CGlobal_Avatars::Get(const int nIndex)
{
	player_info_t Info = { };

	//Bots don't have an account
	if (!I::EngineClient->GetPlayerInfo(nIndex, &Info) || !Info.friendsID)
		return -1;

	if (!Init())
		return -1;

	Avatar_t& Avatar = m_Avatars[Info.friendsID];

	//Steam might still be downloading it, or the player picked a new one
	if (I::GlobalVars->realtime >= Avatar.m_flNextCheck)
	{
		constexpr float flInterval = 1.0f;

		Update(Info.friendsID, Avatar);
		Avatar.m_flNextCheck = (I::GlobalVars->realtime + flInterval);
	}

	return Avatar.m_nTexture;
}

int CGlobal_Avatars::GetLocal()
{
	UpdateLocal();
	return m_Local.m_nTexture;
}

const std::wstring& CGlobal_Avatars::GetLocalName()
{
	UpdateLocal();
	return m_strLocalName;
}

bool CGlobal_Avatars::Init()
{
	if (m_bInitialized)
		return (m_pFriends && m_pUtils);

	m_bInitialized = true;

	const HMODULE hSteam = GetModuleHandleA("steam_api.dll");

	if (!hSteam)
		return false;

	const auto pfClient = reinterpret_cast<ISteamClient*(__cdecl*)()>(GetProcAddress(hSteam, "SteamClient"));
	const auto pfUser = reinterpret_cast<int(__cdecl*)()>(GetProcAddress(hSteam, "SteamAPI_GetHSteamUser"));
	const auto pfPipe = reinterpret_cast<int(__cdecl*)()>(GetProcAddress(hSteam, "SteamAPI_GetHSteamPipe"));

	if (!pfClient || !pfUser || !pfPipe)
		return false;

	ISteamClient* const pClient = pfClient();

	if (!pClient)
		return false;

	m_pFriends = pClient->GetISteamFriends(pfUser(), pfPipe(), "SteamFriends005");
	m_pUtils = pClient->GetISteamUtils(pfPipe(), "SteamUtils004");

	//Only needed for your own avatar
	m_pUser = reinterpret_cast<ISteamUser*>(pClient->GetISteamUser(pfUser(), pfPipe(), "SteamUser013"));

	return (m_pFriends && m_pUtils);
}

void CGlobal_Avatars::Update(const unsigned int nAccountID, Avatar_t& Avatar) const
{
	//An individual account, on the desktop
	const unsigned int nAccountType = ((static_cast<unsigned int>(m_pUtils->GetConnectedUniverse()) << 24) | (1u << 20) | 1u);
	const SteamID_t nSteamID = ((static_cast<SteamID_t>(nAccountType) << 32) | nAccountID);

	Load(nSteamID, Avatar);
}

void CGlobal_Avatars::Load(const SteamID_t nSteamID, Avatar_t& Avatar) const
{
	constexpr int nSmall = 0;
	constexpr unsigned int nMaxSize = 256u;

	const int nImage = m_pFriends->GetFriendAvatar(nSteamID, nSmall);

	if (nImage <= 0 || nImage == Avatar.m_nImage)
		return;

	unsigned int w = 0u, h = 0u;

	if (!m_pUtils->GetImageSize(nImage, &w, &h) || !w || !h || w > nMaxSize || h > nMaxSize)
		return;

	std::vector<unsigned char> vecPixels(w * h * 4u);

	if (!m_pUtils->GetImageRGBA(nImage, vecPixels.data(), static_cast<int>(vecPixels.size())))
		return;

	if (Avatar.m_nTexture == -1)
		Avatar.m_nTexture = I::MatSystemSurface->CreateNewTextureID(true);

	I::MatSystemSurface->DrawSetTextureRGBA(Avatar.m_nTexture, vecPixels.data(), static_cast<int>(w), static_cast<int>(h), 0, false);
	Avatar.m_nImage = nImage;
}

void CGlobal_Avatars::UpdateLocal()
{
	const unsigned long long nNow = GetTickCount64();

	if (nNow < m_nLocalNextCheck || !Init())
		return;

	//Steam might still be downloading the avatar, or you picked a new one or a new name
	constexpr unsigned long long nInterval = 1000u;
	m_nLocalNextCheck = (nNow + nInterval);

	if (const char* const szName = m_pFriends->GetPersonaName())
	{
		//Steam names are UTF-8
		wchar_t wszName[128] = { '\0' };

		if (MultiByteToWideChar(CP_UTF8, 0, szName, -1, wszName, 128) > 0)
			m_strLocalName = wszName;
	}

	if (!m_pUser)
		return;

	SteamID_t nSteamID = 0u;
	m_pUser->GetSteamID(&nSteamID);

	if (nSteamID)
		Load(nSteamID, m_Local);
}
