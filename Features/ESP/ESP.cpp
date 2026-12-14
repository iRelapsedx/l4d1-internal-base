#include "ESP.h"

#include "../Vars.h"

static const Color g_clrSurvivor = { 15, 150, 150, 255 };
static const Color g_clrInfected = { 255, 64, 64, 255 };

void CFeatures_ESP::Render()
{
	if (!Vars::ESP.m_bEnabled || !I::EngineClient->IsInGame() || I::EngineVGui->IsGameUIVisible())
		return;

	const int nLocalIndex = I::EngineClient->GetLocalPlayer();

	C_TerrorPlayer* pLocal = I::EntityList->GetClientEntity(nLocalIndex)->As<C_TerrorPlayer*>();

	if (!pLocal)
		return;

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
				if (Vars::Players.m_bEnabled)
					RenderPlayer(pLocal, pEntity->As<C_TerrorPlayer*>(), n);

				break;
			}
			case Infected:
			{
				if (Vars::Commons.m_bEnabled)
					RenderCommon(pLocal, pEntity->As<C_Infected*>(), pCC->m_pNetworkName);

				break;
			}
			case Boomer:
			case Hunter:
			case Smoker:
			case Tank:
			{
				if (Vars::Specials.m_bEnabled)
					RenderSpecial(pLocal, pEntity->As<C_TerrorPlayer*>(), pCC->m_pNetworkName);

				break;
			}
			case Witch:
			{
				if (Vars::Witches.m_bEnabled)
					RenderWitch(pLocal, pEntity->As<C_Witch*>(), pCC->m_pNetworkName);

				break;
			}
			case CWeaponSpawn:
			{
				if (!Vars::Items.m_bEnabled || Vars::Items.m_nWeapons == Vars::ITEMS_OFF)
					break;

				C_WeaponSpawn* pSpawn = pEntity->As<C_WeaponSpawn*>();
				const int nID = U::Math.Clamp(pSpawn->m_weaponID(), 0, 13);

				if (ShouldDrawItem(nID))
					RenderItem(pSpawn, Vars::Items.m_nWeapons, g_aSpawnInfo[nID].m_szName, g_aSpawnInfo[nID].m_Color);

				break;
			}
			case CWeaponAmmoSpawn:
			{
				if (Vars::Items.m_bEnabled && Vars::Items.m_nAmmo != Vars::ITEMS_OFF)
					RenderItem(pEntity->As<C_BaseEntity*>(), Vars::Items.m_nAmmo, L"ammo pile", { 240, 240, 240, 255 });

				break;
			}
			case CPipeBombProjectile:
			{
				if (Vars::Items.m_bEnabled && Vars::Items.m_bActiveThrowables)
					RenderItem(pEntity->As<C_BaseEntity*>(), Vars::ITEMS_NAME, L"*pipebomb*", { 240, 100, 100, 255 });

				break;
			}
			case CMolotovProjectile:
			{
				if (Vars::Items.m_bEnabled && Vars::Items.m_bActiveThrowables)
					RenderItem(pEntity->As<C_BaseEntity*>(), Vars::ITEMS_NAME, L"*molotov*", { 240, 50, 50, 255 });

				break;
			}
			default:
				break;
		}
	}
}

void CFeatures_ESP::RenderPlayer(C_TerrorPlayer* pLocal, C_TerrorPlayer* pPlayer, const int nIndex)
{
	const int nTeam = pPlayer->GetTeamNumber();

	if (pPlayer->deadflag() || !G::Util.IsValidTeam(nTeam))
		return;

	const bool bIsSurvivor = (nTeam == TEAM_SURVIVOR);

	if (Vars::Players.m_nTeams == (bIsSurvivor ? Vars::TEAMS_INFECTED : Vars::TEAMS_SURVIVORS))
		return;

	if (Vars::Players.m_bIgnoreTeam && nTeam == pLocal->GetTeamNumber())
		return;

	const Color clrTeam = bIsSurvivor ? g_clrSurvivor : g_clrInfected;

	if (Vars::Players.m_bArrows && (bIsSurvivor || pPlayer->GetHealth() <= pPlayer->GetMaxHealth()))
		DrawArrow(pLocal->WorldSpaceCenter(), pPlayer->WorldSpaceCenter(), clrTeam);

	int x, y, w, h;

	if (!GetBounds(pPlayer, x, y, w, h))
		return;

	DrawLinesAndBox(pPlayer, x, y, w, h, Vars::Players.m_nLines, Vars::Players.m_nBox, clrTeam);

	player_info_t pi;

	if (Vars::Players.m_bName && I::EngineClient->GetPlayerInfo(nIndex, &pi))
		DrawName(x, y, w, Vars::Players.m_clrName, pi.name);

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

	int nTextY = y;
	DrawHealth(x, y, w, h, Vars::Players.m_nHealth, pPlayer->GetActualHealth(), pPlayer->GetMaxHealth(), nTextY);

	if (Vars::Players.m_bConditions)
	{
		if (bIsSurvivor)
		{
			if (pPlayer->m_isHangingFromLedge() || pPlayer->m_isHangingFromTongue())
				DrawCondition(x + w, nTextY, L"HANGING");

			if (pPlayer->m_isIncapacitated())
				DrawCondition(x + w, nTextY, L"INCAPACITATED");
		}
		else if (pPlayer->IsGhost())
		{
			DrawCondition(x + w, nTextY, L"GHOST");
		}
	}
}

void CFeatures_ESP::RenderCommon(C_TerrorPlayer* pLocal, C_Infected* pInfected, const char* const szName)
{
	const int nSequence = pInfected->m_nSequence();

	if (!G::Util.IsInfectedAlive(pInfected->GetSolidFlags(), nSequence))
		return;

	if (Vars::Commons.m_bArrows)
		DrawArrow(pLocal->WorldSpaceCenter(), pInfected->WorldSpaceCenter(), g_clrInfected);

	int x, y, w, h;

	if (!GetBounds(pInfected, x, y, w, h))
		return;

	DrawLinesAndBox(pInfected, x, y, w, h, Vars::Commons.m_nLines, Vars::Commons.m_nBox, g_clrInfected);

	if (Vars::Commons.m_bName)
		DrawName(x, y, w, { 255, 255, 255, 255 }, szName);

	if (Vars::Commons.m_bConditions)
	{
		int nTextY = y;

		if (pInfected->m_mobRush())
			DrawCondition(x + w, nTextY, L"RUSHING");

		//The two animations they play while on fire
		if (nSequence == 74 || nSequence == 75)
			DrawCondition(x + w, nTextY, L"BURNING");
	}
}

void CFeatures_ESP::RenderSpecial(C_TerrorPlayer* pLocal, C_TerrorPlayer* pSpecial, const char* const szName)
{
	if (pSpecial->deadflag())
		return;

	if (Vars::Specials.m_bArrows && pSpecial->GetHealth() <= pSpecial->GetMaxHealth())
		DrawArrow(pLocal->WorldSpaceCenter(), pSpecial->WorldSpaceCenter(), g_clrInfected);

	int x, y, w, h;

	if (!GetBounds(pSpecial, x, y, w, h))
		return;

	DrawLinesAndBox(pSpecial, x, y, w, h, Vars::Specials.m_nLines, Vars::Specials.m_nBox, g_clrInfected);

	if (Vars::Specials.m_bName)
		DrawName(x, y, w, { 255, 255, 255, 255 }, szName);

	int nTextY = y;
	DrawHealth(x, y, w, h, Vars::Specials.m_nHealth, pSpecial->GetActualHealth(), pSpecial->GetMaxHealth(), nTextY);
}

void CFeatures_ESP::RenderWitch(C_TerrorPlayer* pLocal, C_Witch* pWitch, const char* const szName)
{
	//Every animation after this one is her dying
	constexpr int nLastAliveSequence = 70;

	if ((pWitch->GetSolidFlags() & FSOLID_NOT_SOLID) || pWitch->m_nSequence() > nLastAliveSequence)
		return;

	if (Vars::Witches.m_bArrows)
		DrawArrow(pLocal->WorldSpaceCenter(), pWitch->WorldSpaceCenter(), g_clrInfected);

	int x, y, w, h;

	if (!GetBounds(pWitch, x, y, w, h))
		return;

	DrawLinesAndBox(pWitch, x, y, w, h, Vars::Witches.m_nLines, Vars::Witches.m_nBox, g_clrInfected);

	if (Vars::Witches.m_bName)
		DrawName(x, y, w, { 255, 255, 255, 255 }, szName);

	int nTextY = y;

	if (Vars::Witches.m_bConditions && pWitch->m_rage() >= 1.0f)
		DrawCondition(x + w, nTextY, L"HOES MAD");
}

void CFeatures_ESP::RenderItem(C_BaseEntity* pItem, const int nMode, const wchar_t* const szName, const Color& clr)
{
	int x, y, w, h;

	if (!GetBounds(pItem, x, y, w, h))
		return;

	if (nMode == Vars::ITEMS_NAME)
	{
		G::Draw.String(EFonts::ESP, x + (w / 2), y + (h / 2), clr, TXT_CENTERXY, szName);
		return;
	}

	DrawLinesAndBox(pItem, x, y, w, h, Vars::LINES_OFF, (nMode == Vars::ITEMS_2D) ? Vars::BOX_2D : Vars::BOX_3D, clr);
	G::Draw.String(EFonts::ESP, x + (w / 2), y - 2, clr, TXT_TOP | TXT_CENTERX, szName);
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

void CFeatures_ESP::DrawLinesAndBox(C_BaseEntity* pBaseEntity, const int x, const int y, const int w, const int h, const int nLines, const int nBox, const Color& clr)
{
	if (nLines != Vars::LINES_OFF)
		DrawLineTo(pBaseEntity->GetAbsOrigin(), nLines, clr);

	if (nBox == Vars::BOX_2D)
		DrawBox2D(x, y, w, h, clr);
	else if (nBox == Vars::BOX_3D)
		DrawBox3D(pBaseEntity, clr);
}

void CFeatures_ESP::DrawHealth(const int x, const int y, const int w, const int h, const int nMode, const int nHealth, const int nMaxHealth, int& nTextY)
{
	if (nMode == Vars::HEALTH_BAR || nMode == Vars::HEALTH_BOTH)
		DrawHealthBar(x - 7, y, h, nHealth, nMaxHealth);

	if (nMaxHealth > 0 && (nMode == Vars::HEALTH_TEXT || nMode == Vars::HEALTH_BOTH))
	{
		G::Draw.String(EFonts::ESP, x + w + 4, nTextY, G::Util.GetHealthColor(nHealth, nMaxHealth), TXT_DEFAULT, L"%i / %ihp", nHealth, nMaxHealth);
		nTextY += G::Draw.GetFontHeight(EFonts::ESP);
	}
}

void CFeatures_ESP::DrawName(const int x, const int y, const int w, const Color& clr, const char* const szName)
{
	G::Draw.String(EFonts::ESP_NAME, x + (w / 2), y - 2, clr, TXT_TOP | TXT_CENTERX, "%s", szName);
}

void CFeatures_ESP::DrawCondition(const int x, int& y, const wchar_t* const szName)
{
	G::Draw.String(EFonts::ESP, x + 4, y, { 230, 255, 110, 255 }, TXT_DEFAULT, szName);
	y += G::Draw.GetFontHeight(EFonts::ESP);
}

void CFeatures_ESP::DrawArrow(const Vector& vFrom, const Vector& vTo, const Color& clr)
{
	if (vFrom.DistTo(vTo) > static_cast<float>(Vars::ESP.m_nArrowDistance))
		return;

	const float flScreenW = static_cast<float>(G::Draw.m_nScreenW);
	const float flScreenH = static_cast<float>(G::Draw.m_nScreenH);

	//The position is still usable when it's behind us, it just ends up far outside of the screen
	Vector vScreen;
	const bool bInFront = G::Util.W2S(vTo, vScreen);

	if (bInFront && vScreen.x >= 0.0f && vScreen.x <= flScreenW && vScreen.y >= 0.0f && vScreen.y <= flScreenH)
		return;

	const float flAngle = ::atan2f((flScreenH * 0.5f) - vScreen.y, (flScreenW * 0.5f) - vScreen.x);
	const float flRadius = static_cast<float>(Vars::ESP.m_nArrowRadius);

	const float x = (flScreenW * 0.5f) - (::cosf(flAngle) * flRadius);
	const float y = (flScreenH * 0.5f) - (::sinf(flAngle) * flRadius);

	//Points to the left until it's rotated
	Vector2D vTriangle[3] = { { x + 10.0f, y + 10.0f }, { x - 8.0f, y }, { x + 10.0f, y - 10.0f } };

	U::Math.RotateTriangle(vTriangle, flAngle * 57.2957795f);
	G::Draw.Triangle(vTriangle, clr);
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