#include "Radar.h"

#include "../Menu/Menu.h"
#include "../../SDK/Avatars/Avatars.h"

static const Color g_clrSurvivor = { 15, 150, 150, 255 };
static const Color g_clrInfected = { 255, 64, 64, 255 };
static const Color g_clrAngry = { 230, 255, 110, 255 };

//Indices into g_szTexturePaths
constexpr int TEXTURE_NONE = -1;
constexpr int TEXTURE_WITCH = 9;

void CFeatures_Radar::Render()
{
	m_bVisible = false;

	if (!Vars::Radar.m_bEnabled || !I::EngineClient->IsInGame() || I::EngineVGui->IsGameUIVisible())
		return;

	const int nLocalIndex = I::EngineClient->GetLocalPlayer();
	IClientEntity* pLocalEntity = I::EntityList->GetClientEntity(nLocalIndex);

	if (!pLocalEntity)
		return;

	C_TerrorPlayer* pLocal = pLocalEntity->As<C_TerrorPlayer*>();

	Vector vAngles = { };
	I::EngineClient->GetViewAngles(vAngles);

	m_vLocal = pLocal->GetAbsOrigin();
	m_flSin = ::sinf(DEG2RADF(vAngles.y));
	m_flCos = ::cosf(DEG2RADF(vAngles.y));
	m_bVisible = true;

	DrawWindow();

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
				if (Vars::Radar.m_Players.m_bEnabled)
					DrawPlayer(pLocal, pEntity->As<C_TerrorPlayer*>(), n);

				break;
			}
			case Infected:
			{
				if (Vars::Radar.m_Commons.m_bEnabled)
					DrawCommon(pEntity->As<C_Infected*>());

				break;
			}
			case Boomer:
			case Hunter:
			case Smoker:
			case Tank:
			{
				C_TerrorPlayer* pSpecial = pEntity->As<C_TerrorPlayer*>();

				if (Vars::Radar.m_Specials.m_bEnabled && !pSpecial->deadflag())
					DrawSpecial(pSpecial, Vars::Radar.m_Specials);

				break;
			}
			case Witch:
			{
				if (Vars::Radar.m_Witches.m_bEnabled)
					DrawWitch(pEntity->As<C_Witch*>());

				break;
			}
			default:
				break;
		}
	}
}

bool CFeatures_Radar::IsInside(const int x, const int y) const
{
	if (!m_bVisible)
		return false;

	const int nX = x - Vars::Radar.m_nX;
	const int nY = y - Vars::Radar.m_nY;
	const int nSize = Vars::Radar.m_nSize;

	if (Vars::Radar.m_nStyle == Vars::RADAR_CIRCLE)
		return ((nX * nX) + (nY * nY)) < (nSize * nSize);

	return (nX >= -nSize && nX < nSize && nY >= -nSize && nY < nSize);
}

void CFeatures_Radar::MoveTo(const int x, const int y)
{
	const int nSize = Vars::Radar.m_nSize;

	//Always completely on the screen
	Vars::Radar.m_nX = U::Math.Max(nSize, U::Math.Min(x, G::Draw.m_nScreenW - nSize));
	Vars::Radar.m_nY = U::Math.Max(nSize, U::Math.Min(y, G::Draw.m_nScreenH - nSize));
}

void CFeatures_Radar::DrawWindow()
{
	//The size or the resolution might have changed
	MoveTo(Vars::Radar.m_nX, Vars::Radar.m_nY);

	const int x = Vars::Radar.m_nX;
	const int y = Vars::Radar.m_nY;
	const int nSize = Vars::Radar.m_nSize;

	const Color clrAccent = Vars::Menu.m_clrAccent;
	const Color clrLine = { clrAccent.r(), clrAccent.g(), clrAccent.b(), 200 };
	const Color clrBackground = (m_bHighlighted && F::Menu.IsOpen()) ? Color(48, 48, 48, 200) : Color(20, 20, 20, 200);

	const bool bCircle = (Vars::Radar.m_nStyle == Vars::RADAR_CIRCLE);

	if (bCircle)
		G::Draw.Circle(x, y, nSize, 64, clrBackground);
	else
		G::Draw.Rect(x - nSize, y - nSize, nSize * 2, nSize * 2, clrBackground);

	if (Vars::Radar.m_bCenterLines)
	{
		//The first pixel of a line is drawn and the last one is not, so this stays inside the outline on every side
		G::Draw.Line(x - nSize + 1, y, x + nSize - 1, y, clrLine);
		G::Draw.Line(x, y - nSize + 1, x, y + nSize - 1, clrLine);
	}

	if (bCircle)
		G::Draw.OutlinedCircle(x, y, nSize, 64, clrLine);
	else
		G::Draw.OutlinedRect(x - nSize, y - nSize, nSize * 2, nSize * 2, clrLine);
}

void CFeatures_Radar::DrawPlayer(C_TerrorPlayer* pLocal, C_TerrorPlayer* pPlayer, const int nIndex)
{
	const int nTeam = pPlayer->GetTeamNumber();

	if (pPlayer->deadflag() || !G::Util.IsValidTeam(nTeam))
		return;

	if (Vars::Radar.m_bIgnoreTeam && nTeam == pLocal->GetTeamNumber())
		return;

	const int nAvatar = (Vars::Radar.m_nIconType == Vars::ICON_AVATAR) ? G::Avatars.Get(nIndex) : -1;

	if (nTeam != TEAM_SURVIVOR)
	{
		DrawSpecial(pPlayer, Vars::Radar.m_Players, nAvatar);
		return;
	}

	//Bill, Zoey, Francis and Louis
	const int nCharacter = pPlayer->m_survivorCharacter();

	DrawIcon(pPlayer->GetAbsOrigin(), (nCharacter >= 0 && nCharacter <= 3) ? nCharacter : TEXTURE_NONE, Vars::Radar.m_Players, g_clrSurvivor, g_clrSurvivor, nAvatar);
}

void CFeatures_Radar::DrawCommon(C_Infected* pInfected)
{
	if (!G::Util.IsInfectedAlive(pInfected->GetSolidFlags(), pInfected->m_nSequence()))
		return;

	DrawIcon(pInfected->GetAbsOrigin(), TEXTURE_NONE, Vars::Radar.m_Commons, g_clrInfected, { 0, 0, 0, 255 });
}

void CFeatures_Radar::DrawSpecial(C_TerrorPlayer* pSpecial, const Vars::RadarIcon_t& Icon, const int nAvatar)
{
	if (pSpecial->GetHealth() > pSpecial->GetMaxHealth())
		return;

	//Smoker, Boomer, Hunter, Witch and Tank start at 1, their textures at 4
	const int nClass = pSpecial->m_zombieClass();

	DrawIcon(pSpecial->GetAbsOrigin(), (nClass >= 1 && nClass <= 5) ? (nClass + 3) : TEXTURE_NONE, Icon, g_clrInfected, g_clrInfected, nAvatar);
}

void CFeatures_Radar::DrawWitch(C_Witch* pWitch)
{
	//Every animation after this one is her dying
	constexpr int nLastAliveSequence = 70;

	if ((pWitch->GetSolidFlags() & FSOLID_NOT_SOLID) || pWitch->m_nSequence() > nLastAliveSequence)
		return;

	DrawIcon(pWitch->GetAbsOrigin(), TEXTURE_WITCH, Vars::Radar.m_Witches, g_clrInfected, (pWitch->m_rage() >= 1.0f) ? g_clrAngry : g_clrInfected);
}

void CFeatures_Radar::DrawIcon(const Vector& vOrigin, const int nTexture, const Vars::RadarIcon_t& Icon, const Color& clrFill, const Color& clrOutline, const int nAvatar)
{
	float flX, flY;
	WorldToRadar(vOrigin, flX, flY);

	const int nSize = Icon.m_nSize;
	const int x = Vars::Radar.m_nX + static_cast<int>(flX) - (nSize / 2);
	const int y = Vars::Radar.m_nY + static_cast<int>(flY) - (nSize / 2);

	if (nAvatar != -1)
		G::Draw.TextureID(x, y, nSize, nAvatar);
	else if (nTexture == TEXTURE_NONE)
		G::Draw.Rect(x, y, nSize, nSize, clrFill);
	else
		G::Draw.Texture(x, y, nSize, nTexture);

	if (Icon.m_bOutlines)
		G::Draw.OutlinedRect(x, y, nSize, nSize, clrOutline);
}

void CFeatures_Radar::WorldToRadar(const Vector& vOrigin, float& x, float& y) const
{
	const float flSize = static_cast<float>(Vars::Radar.m_nSize);
	const float flScale = flSize / static_cast<float>(Vars::Radar.m_nRange);

	const float flDeltaX = (vOrigin.x - m_vLocal.x) * flScale;
	const float flDeltaY = (vOrigin.y - m_vLocal.y) * flScale;

	//Rotated so whatever is in front of us ends up above the center
	x = (flDeltaX * m_flSin) - (flDeltaY * m_flCos);
	y = -(flDeltaX * m_flCos) - (flDeltaY * m_flSin);

	const float flDistance = (Vars::Radar.m_nStyle == Vars::RADAR_CIRCLE) ? ::sqrtf((x * x) + (y * y)) : U::Math.Max(::fabsf(x), ::fabsf(y));

	//Whatever is out of range stays on the edge
	if (flDistance > flSize)
	{
		x *= (flSize / flDistance);
		y *= (flSize / flDistance);
	}
}
