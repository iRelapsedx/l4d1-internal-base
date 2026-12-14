#include "Chams.h"

#include <algorithm>

static const Color g_clrSurvivor = { 15, 150, 150, 255 };
static const Color g_clrInfected = { 255, 64, 64, 255 };

void CFeatures_Chams::Init()
{
	m_pMatDebug = I::MaterialSystem->FindMaterial("debug/debugambientcube", TEXTURE_GROUP_MODEL);
	XASSERT(IsErrorMaterial(m_pMatDebug) == true);

	m_pMatShaded = G::Util.CreateMaterial(R"("VertexLitGeneric"
{
	"$basetexture" "vgui/white_additive"
	"$bumpmap" "vgui/white_additive"
	"$selfillum" "1"
	"$selfillumfresnel" "1"
	"$selfillumfresnelminmaxexp" "[-0.25 1 1]"
})");
	XASSERT(IsErrorMaterial(m_pMatShaded) == true);

	m_pMatShiny = G::Util.CreateMaterial(R"("VertexLitGeneric"
{
	"$basetexture" "vgui/white_additive"
	"$bumpmap" "vgui/white_additive"
	"$envmap" "cubemaps/cubemap_sheen001"
	"$selfillum" "1"
	"$selfillumfresnel" "1"
	"$selfillumfresnelminmaxexp" "[-0.25 1 1]"
})");
	XASSERT(IsErrorMaterial(m_pMatShiny) == true);

	m_pMatFlat = G::Util.CreateMaterial(R"("UnlitGeneric"
{
	"$basetexture" "vgui/white_additive"
})");
	XASSERT(IsErrorMaterial(m_pMatFlat) == true);
}

void CFeatures_Chams::Render()
{
	m_vecDrawn.clear();
	m_nFrame = I::GlobalVars->framecount;

	if (!Vars::Chams.m_bEnabled || !I::EngineClient->IsInGame() || I::EngineVGui->IsGameUIVisible())
		return;

	const int nLocalIndex = I::EngineClient->GetLocalPlayer();
	C_TerrorPlayer* pLocal = I::EntityList->GetClientEntity(nLocalIndex)->As<C_TerrorPlayer*>();

	if (!pLocal)
		return;

	const Vector vLocal = pLocal->GetAbsOrigin();
	std::vector<Target_t> vecPlayers, vecCommons, vecSpecials, vecWitches;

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
				C_TerrorPlayer* pPlayer = pEntity->As<C_TerrorPlayer*>();

				if (!Vars::Chams.m_Players.m_bEnabled || !ShouldDrawPlayer(pLocal, pPlayer) || !IsInView(vLocal, pPlayer->GetAbsOrigin()))
					break;

				const bool bSurvivor = (pPlayer->GetTeamNumber() == TEAM_SURVIVOR);
				const Color clrTeam = bSurvivor ? g_clrSurvivor : g_clrInfected;

				vecPlayers.push_back({ pPlayer, clrTeam });

				//The infected only have their claws
				if (Vars::Chams.m_bActiveWeapon && bSurvivor)
				{
					C_BaseCombatWeapon* pWeapon = pPlayer->GetActiveWeapon();

					if (pWeapon && pWeapon->ShouldDraw())
						vecPlayers.push_back({ pWeapon, clrTeam });
				}

				break;
			}
			case Infected:
			{
				C_Infected* pInfected = pEntity->As<C_Infected*>();

				if (Vars::Chams.m_Commons.m_bEnabled && G::Util.IsInfectedAlive(pInfected->GetSolidFlags(), pInfected->m_nSequence()) && IsInView(vLocal, pInfected->GetAbsOrigin()))
					vecCommons.push_back({ pInfected, g_clrInfected });

				break;
			}
			case Boomer:
			case Hunter:
			case Smoker:
			case Tank:
			{
				C_TerrorPlayer* pSpecial = pEntity->As<C_TerrorPlayer*>();

				if (Vars::Chams.m_Specials.m_bEnabled && !pSpecial->deadflag() && pSpecial->GetHealth() <= pSpecial->GetMaxHealth() && IsInView(vLocal, pSpecial->GetAbsOrigin()))
					vecSpecials.push_back({ pSpecial, g_clrInfected });

				break;
			}
			case Witch:
			{
				C_Witch* pWitch = pEntity->As<C_Witch*>();

				if (Vars::Chams.m_Witches.m_bEnabled && ShouldDrawWitch(pWitch) && IsInView(vLocal, pWitch->GetAbsOrigin()))
					vecWitches.push_back({ pWitch, g_clrInfected });

				break;
			}
			default:
				break;
		}
	}

	IMatRenderContext* pContext = I::MaterialSystem->GetRenderContext();

	if (!pContext)
		return;

	const bool bSuppressLighting = Vars::Chams.m_bSuppressLighting;

	pContext->BeginRender();
	{
		m_bDrawing = true;

		if (bSuppressLighting)
			I::ModelRender->SuppressEngineLighting(true);

		DrawGroup(pContext, Vars::Chams.m_Players, vecPlayers);
		DrawGroup(pContext, Vars::Chams.m_Commons, vecCommons);
		DrawGroup(pContext, Vars::Chams.m_Specials, vecSpecials);
		DrawGroup(pContext, Vars::Chams.m_Witches, vecWitches);

		if (bSuppressLighting)
			I::ModelRender->SuppressEngineLighting(false);

		m_bDrawing = false;
	}
	pContext->EndRender();
}

void CFeatures_Chams::DrawGroup(IMatRenderContext* pContext, const Vars::ChamsGroup_t& Group, const std::vector<Target_t>& vecTargets)
{
	if (vecTargets.empty())
		return;

	float flWhite[3] = { 1.0f, 1.0f, 1.0f };

	m_pMaterial = GetMaterial(Group.m_nMaterial);

	if (m_pMaterial)
		I::ModelRender->ForcedMaterialOverride(m_pMaterial);

	I::RenderView->SetBlend(static_cast<float>(Group.m_nAlpha) / 100.0f);

	//Squeezed in front of everything else
	if (Group.m_bIgnoreZ)
		pContext->DepthRange(0.0f, 0.2f);

	for (const Target_t& Target : vecTargets)
	{
		float flColor[3] = { 1.0f, 1.0f, 1.0f };

		//The original textures keep their own colors
		if (m_pMaterial)
		{
			flColor[0] = static_cast<float>(Target.m_Color.r()) / 255.0f;
			flColor[1] = static_cast<float>(Target.m_Color.g()) / 255.0f;
			flColor[2] = static_cast<float>(Target.m_Color.b()) / 255.0f;
		}

		I::RenderView->SetColorModulation(flColor);

		const RenderableInstance_t Instance = { 255u };
		Target.m_pEntity->DrawModel(STUDIO_RENDER, Instance);

		m_vecDrawn.push_back(static_cast<IClientEntity*>(Target.m_pEntity));
	}

	if (Group.m_bIgnoreZ)
		pContext->DepthRange(0.0f, 1.0f);

	I::RenderView->SetBlend(1.0f);
	I::RenderView->SetColorModulation(flWhite);

	if (m_pMaterial)
	{
		m_pMaterial = nullptr;
		I::ModelRender->ForcedMaterialOverride(nullptr);
	}
}

bool CFeatures_Chams::IsHidden(const IClientEntity* pEntity) const
{
	if (!pEntity || m_bDrawing || m_bGameGlow)
		return false;

	//Everything comes back on its own if we ever stop being called
	if ((I::GlobalVars->framecount - m_nFrame) > 1)
		return false;

	return (std::find(m_vecDrawn.begin(), m_vecDrawn.end(), pEntity) != m_vecDrawn.end());
}

bool CFeatures_Chams::ShouldDrawPlayer(C_TerrorPlayer* pLocal, C_TerrorPlayer* pPlayer) const
{
	const int nTeam = pPlayer->GetTeamNumber();

	if (pPlayer->deadflag() || !G::Util.IsValidTeam(nTeam) || !pPlayer->ShouldDraw())
		return false;

	if (Vars::Chams.m_bIgnoreTeam && nTeam == pLocal->GetTeamNumber())
		return false;

	if (nTeam == TEAM_INFECTED)
		return (pPlayer->GetHealth() <= pPlayer->GetMaxHealth() && !pPlayer->IsGhost());

	return true;
}

bool CFeatures_Chams::ShouldDrawWitch(C_Witch* pWitch) const
{
	//Every animation after this one is her dying
	constexpr int nLastAliveSequence = 70;

	return (!(pWitch->GetSolidFlags() & FSOLID_NOT_SOLID) && pWitch->m_nSequence() <= nLastAliveSequence);
}

bool CFeatures_Chams::IsInView(const Vector& vLocal, const Vector& vOrigin) const
{
	const float flDeltaX = vOrigin.x - vLocal.x;
	const float flDeltaY = vOrigin.y - vLocal.y;
	const float flDeltaZ = vOrigin.z - vLocal.z;

	//Too close to judge by a few points
	constexpr float flNear = 300.0f;

	if (((flDeltaX * flDeltaX) + (flDeltaY * flDeltaY) + (flDeltaZ * flDeltaZ)) < (flNear * flNear))
		return true;

	//Feet, waist and head
	return (G::Util.IsOnScreen(vOrigin)
		|| G::Util.IsOnScreen({ vOrigin.x, vOrigin.y, vOrigin.z + 36.0f })
		|| G::Util.IsOnScreen({ vOrigin.x, vOrigin.y, vOrigin.z + 72.0f }));
}

IMaterial* CFeatures_Chams::GetMaterial(const int nMaterial) const
{
	IMaterial* pMaterial = nullptr;

	switch (nMaterial)
	{
		case Vars::MATERIAL_DEBUG: pMaterial = m_pMatDebug; break;
		case Vars::MATERIAL_SHADED: pMaterial = m_pMatShaded; break;
		case Vars::MATERIAL_SHINY: pMaterial = m_pMatShiny; break;
		case Vars::MATERIAL_FLAT: pMaterial = m_pMatFlat; break;
		default: break;
	}

	//The original material is still better than a purple checkerboard
	return IsErrorMaterial(pMaterial) ? nullptr : pMaterial;
}
