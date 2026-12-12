#include "ESP.h"

#include "../Vars.h"

void CFeatures_ESP::Render()
{
	if (!I::EngineClient->IsInGame() || I::EngineVGui->IsGameUIVisible())
		return;

	const int nLocalIndex = I::EngineClient->GetLocalPlayer();

	C_TerrorPlayer* pLocal = I::EntityList->GetClientEntity(nLocalIndex)->As<C_TerrorPlayer*>();

	if (!pLocal)
		return;

	player_info_t pi;

	int x, y, w, h;
	for (int n = 1; n < (I::EntityList->GetMaxEntities() + 1); n++)
	{
		if (n == nLocalIndex)
			continue;

		IClientEntity* pEntity = I::EntityList->GetClientEntity(n);

		if (!pEntity || pEntity->IsDormant())
			continue;

		ClientClass* pCC = pEntity->GetClientClass();

		if (!pCC)
			continue;

		switch (pCC->m_ClassID)
		{
			case CTerrorPlayer:
			case SurvivorBot:
			{
				if (!Vars::Players.m_bEnabled)
					break;

				C_TerrorPlayer* pPlayer = pEntity->As<C_TerrorPlayer*>();

				const int nTeam = pPlayer->GetTeamNumber();

				if (pPlayer->deadflag() || !GetBounds(pPlayer, x, y, w, h) || !G::Util.IsValidTeam(nTeam))
					break;

				const bool bIsSurvivor = (nTeam == TEAM_SURVIVOR);

				if (Vars::Players.m_nTeams == (bIsSurvivor ? Vars::TEAMS_INFECTED : Vars::TEAMS_SURVIVORS))
					break;

				if (Vars::Players.m_bIgnoreTeam && nTeam == pLocal->GetTeamNumber())
					break;

				const int nHealth = pPlayer->GetActualHealth();
				const int nMaxHealth = pPlayer->GetMaxHealth();

				const Color clrHealth = G::Util.GetHealthColor(nHealth, nMaxHealth);
				const Color clrTeam = bIsSurvivor ? Color(15, 150, 150, 255) : Color(150, 15, 15, 255);

				if (Vars::Players.m_nLines != Vars::LINES_OFF)
					DrawLineTo(pPlayer->GetAbsOrigin(), Vars::Players.m_nLines, clrTeam);

				if (Vars::Players.m_nBox == Vars::BOX_2D)
					DrawBox2D(x, y, w, h, clrTeam);
				else if (Vars::Players.m_nBox == Vars::BOX_3D)
					DrawBox3D(pPlayer, clrTeam);

				if (Vars::Players.m_nHealth == Vars::HEALTH_BAR || Vars::Players.m_nHealth == Vars::HEALTH_BOTH)
					DrawHealthBar(x - 7, y, h, nHealth, nMaxHealth);

				//Above
				if (Vars::Players.m_bName && I::EngineClient->GetPlayerInfo(n, &pi))
					G::Draw.String(EFonts::ESP_NAME, x + (w / 2), y - 2, Vars::Players.m_clrName, TXT_TOP | TXT_CENTERX, pi.name);

				//Below
				if (Vars::Players.m_bWeapon && bIsSurvivor)
				{
					C_BaseCombatWeapon* pWeapon = pPlayer->GetActiveWeapon();

					if (pWeapon)
					{
						ClientClass* pCC = pWeapon->GetClientClass();

						if (pCC)
							G::Draw.String(EFonts::ESP_WEAPON, x + (w / 2), y + h + 2, Vars::Players.m_clrWeapon, TXT_CENTERX, pCC->m_pNetworkName);
					}
				}

				//To the right, one below the other
				const int nTextX = x + w + 4;
				int nTextY = y;

				if (Vars::Players.m_nHealth == Vars::HEALTH_TEXT || Vars::Players.m_nHealth == Vars::HEALTH_BOTH)
				{
					G::Draw.String(EFonts::ESP, nTextX, nTextY, clrHealth, TXT_DEFAULT, L"%i / %ihp", nHealth, nMaxHealth);
					nTextY += G::Draw.GetFontHeight(EFonts::ESP);
				}

				if (Vars::Players.m_bConditions)
				{
					const auto Condition = [&](const bool bActive, const wchar_t* const szName)
					{
						if (!bActive)
							return;

						G::Draw.String(EFonts::ESP, nTextX, nTextY, { 230, 255, 110, 255 }, TXT_DEFAULT, szName);
						nTextY += G::Draw.GetFontHeight(EFonts::ESP);
					};

					if (bIsSurvivor)
					{
						Condition(pPlayer->m_isHangingFromLedge() || pPlayer->m_isHangingFromTongue(), L"HANGING");
						Condition(pPlayer->m_isIncapacitated(), L"INCAPACITATED");
					}
					else
					{
						Condition(pPlayer->IsGhost(), L"GHOST");
					}
				}

				break;
			}
			case CWeaponSpawn:
			{
				if (!Vars::Items.m_bEnabled)
					break;

				C_WeaponSpawn* pSpawn = pEntity->As<C_WeaponSpawn*>();

				if (!GetBounds(pSpawn, x, y, w, h))
					break;

				const int nID = U::Math.Clamp(pSpawn->m_weaponID(), 0, 13);

				if (!ShouldDrawItem(nID))
					break;

				G::Draw.String(EFonts::ESP, x + (w / 2), y + (h / 2), g_aSpawnInfo[nID].m_Color, TXT_CENTERXY, g_aSpawnInfo[nID].m_szName);

				break;
			}
			default:
				break;
		}
	}
}

bool CFeatures_ESP::ShouldDrawItem(const int nID)
{
	//Same order as g_aSpawnInfo
	switch (nID)
	{
		case 1: case 2: case 3: case 4: case 5: case 6:
			return Vars::Items.m_bGuns;
		case 8: case 12:
			return Vars::Items.m_bHealing;
		case 9: case 10:
			return Vars::Items.m_bThrowables;
		default:
			return true;
	}
}

void CFeatures_ESP::DrawBox2D(const int x, const int y, const int w, const int h, const Color& clr)
{
	const Color clrOutline = { 0, 0, 0, 200 };

	G::Draw.OutlinedRect(x - 1, y - 1, w + 2, h + 2, clrOutline);
	G::Draw.OutlinedRect(x + 1, y + 1, w - 2, h - 2, clrOutline);
	G::Draw.OutlinedRect(x, y, w, h, clr);
}

void CFeatures_ESP::DrawBox3D(C_BaseEntity* pBaseEntity, const Color& clr)
{
	Vector vCorners[8];
	U::Math.BuildTransformedBox(vCorners, pBaseEntity->m_vecMins(), pBaseEntity->m_vecMaxs(), pBaseEntity->RenderableToWorldTransform(), 0.0f);

	DrawEdges(vCorners, clr);
}

void CFeatures_ESP::DrawEdges(const Vector* vCorners, const Color& clr)
{
	Vector vScreen[8];

	for (int n = 0; n < 8; n++)
	{
		if (!G::Util.W2S(vCorners[n], vScreen[n]))
			return;
	}

	//Each bit of the index is one axis, so corners that share an edge differ by a single bit
	for (int n = 0; n < 8; n++)
	{
		for (int nAxis = 1; nAxis < 8; nAxis <<= 1)
		{
			if (n & nAxis)
				continue;

			const Vector& vFrom = vScreen[n];
			const Vector& vTo = vScreen[n | nAxis];

			G::Draw.Line(static_cast<int>(vFrom.x), static_cast<int>(vFrom.y), static_cast<int>(vTo.x), static_cast<int>(vTo.y), clr);
		}
	}
}

void CFeatures_ESP::DrawHealthBar(const int x, const int y, const int h, const int nHealth, const int nMaxHealth)
{
	if (nMaxHealth <= 0)
		return;

	const int nFilled = (h * U::Math.Clamp(nHealth, 0, nMaxHealth)) / nMaxHealth;

	G::Draw.Rect(x, y - 1, 4, h + 2, { 0, 0, 0, 200 });
	G::Draw.Rect(x + 1, y + h - nFilled, 2, nFilled, G::Util.GetHealthColor(nHealth, nMaxHealth));
}

void CFeatures_ESP::DrawLineTo(const Vector& vOrigin, const int nFrom, const Color& clr)
{
	Vector vScreen;

	if (!G::Util.W2S(vOrigin, vScreen))
		return;

	int y = G::Draw.m_nScreenH;

	if (nFrom == Vars::LINES_TOP)
		y = 0;
	else if (nFrom == Vars::LINES_CENTER)
		y /= 2;

	G::Draw.Line(G::Draw.m_nScreenW / 2, y, static_cast<int>(vScreen.x), static_cast<int>(vScreen.y), clr);
}

bool CFeatures_ESP::GetBounds(C_BaseEntity* pBaseEntity, int& x, int& y, int& w, int& h)
{
	Vector vPoints[8];
	U::Math.BuildTransformedBox(vPoints, pBaseEntity->m_vecMins(), pBaseEntity->m_vecMaxs(), pBaseEntity->RenderableToWorldTransform(), 0.0f);

	Vector flb, brt, blb, frt, frb, brb, blt, flt;
	if (G::Util.W2S(vPoints[3], flb) && G::Util.W2S(vPoints[5], brt)
		&& G::Util.W2S(vPoints[0], blb) && G::Util.W2S(vPoints[4], frt)
		&& G::Util.W2S(vPoints[2], frb) && G::Util.W2S(vPoints[1], brb)
		&& G::Util.W2S(vPoints[6], blt) && G::Util.W2S(vPoints[7], flt)
		&& G::Util.W2S(vPoints[6], blt) && G::Util.W2S(vPoints[7], flt))
	{
		const Vector vTransformed[8] = { flb, brt, blb, frt, frb, brb, blt, flt };

		float left = flb.x;
		float top = flb.y;
		float righ = flb.x;
		float bottom = flb.y;

		for (int n = 1; n < 8; n++)
		{
			if (left > vTransformed[n].x)
				left = vTransformed[n].x;

			if (top < vTransformed[n].y)
				top = vTransformed[n].y;

			if (righ < vTransformed[n].x)
				righ = vTransformed[n].x;

			if (bottom > vTransformed[n].y)
				bottom = vTransformed[n].y;
		}

		x = static_cast<int>(left);
		y = static_cast<int>(bottom);
		w = static_cast<int>(righ - left);
		h = static_cast<int>(top - bottom);

		return !(x > G::Draw.m_nScreenW || (x + w) < 0 || y > G::Draw.m_nScreenH || (y + h) < 0);
	}

	return false;
}