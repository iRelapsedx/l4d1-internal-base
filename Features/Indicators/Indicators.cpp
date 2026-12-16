#include "Indicators.h"

#include "../Vars.h"
#include "../Menu/Menu.h"
#include "../Thirdperson/Thirdperson.h"

//The observer modes that watch through someone else. 6 (roaming) flies around on its own.
constexpr int OBS_MODE_IN_EYE = 4;
constexpr int OBS_MODE_CHASE = 5;

std::vector<CFeatures_Indicators::Keybind_t> CFeatures_Indicators::GetKeybinds() const
{
	std::vector<Keybind_t> vecKeybinds;

	//Hold keys only count while held, and like the features themselves, not while the menu is open
	if (Vars::Aimbot.m_bEnabled && Vars::Aimbot.m_nKey)
		vecKeybinds.push_back({ "Aimbot", Vars::Aimbot.m_nKey, F::Menu.IsKeyDown(Vars::Aimbot.m_nKey) });

	if (Vars::Triggerbot.m_bEnabled && Vars::Triggerbot.m_nKey)
		vecKeybinds.push_back({ "Triggerbot", Vars::Triggerbot.m_nKey, F::Menu.IsKeyDown(Vars::Triggerbot.m_nKey) });

	if (Vars::Speed.m_bEnabled && Vars::Speed.m_nKey)
		vecKeybinds.push_back({ "Speed", Vars::Speed.m_nKey, F::Menu.IsKeyDown(Vars::Speed.m_nKey) });

	if (Vars::Thirdperson.m_bEnabled && Vars::Thirdperson.m_nKey)
		vecKeybinds.push_back({ "Thirdperson", Vars::Thirdperson.m_nKey, F::Thirdperson.IsActive() });

	return vecKeybinds;
}

std::vector<std::string> CFeatures_Indicators::GetSpectators() const
{
	std::vector<std::string> vecNames;

	if (!I::EngineClient || !I::EntityList || !I::EngineClient->IsInGame())
		return vecNames;

	const int nLocalIndex = I::EngineClient->GetLocalPlayer();
	const int nMaxClients = I::EngineClient->GetMaxClients();

	for (int n = 1; n <= nMaxClients; n++)
	{
		if (n == nLocalIndex)
			continue;

		IClientEntity* pEntity = I::EntityList->GetClientEntity(n);

		if (!pEntity || pEntity->IsDormant())
			continue;

		C_BasePlayer* pPlayer = pEntity->As<C_BasePlayer*>();
		const int nMode = pPlayer->m_iObserverMode();

		if (nMode != OBS_MODE_IN_EYE && nMode != OBS_MODE_CHASE)
			continue;

		//Only the handle's entry part is the entity index, the rest is a serial number
		if (CBaseHandle(static_cast<unsigned long>(pPlayer->m_hObserverTarget())).GetEntryIndex() != nLocalIndex)
			continue;

		player_info_t Info = { };

		if (I::EngineClient->GetPlayerInfo(n, &Info))
			vecNames.push_back(Info.name);
	}

	return vecNames;
}