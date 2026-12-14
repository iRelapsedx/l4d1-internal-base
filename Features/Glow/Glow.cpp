#include "Glow.h"

static const Color g_clrSurvivor = { 15, 150, 150, 255 };
static const Color g_clrInfected = { 255, 64, 64, 255 };
static const Color g_clrAmmo = { 240, 240, 240, 255 };

void CFeatures_Glow::Init()
{
	m_pMatColor = I::MaterialSystem->FindMaterial("dev/glow_color", TEXTURE_GROUP_OTHER);
	XASSERT(IsErrorMaterial(m_pMatColor) == true);

	m_pMatStencil = G::Util.CreateMaterial(R"("UnlitGeneric"
{
	"$basetexture" "vgui/white_additive"
})");
	XASSERT(IsErrorMaterial(m_pMatStencil) == true);

	ITexture* pFullFrame = I::MaterialSystem->FindTexture("_rt_FullFrameFB", TEXTURE_GROUP_RENDER_TARGET);
	XASSERT(pFullFrame == nullptr);

	if (!pFullFrame)
		return;

	const int w = pFullFrame->GetActualWidth();
	const int h = pFullFrame->GetActualHeight();
	constexpr unsigned int nFlags = (TEXTUREFLAGS_CLAMPS | TEXTUREFLAGS_CLAMPT | TEXTUREFLAGS_EIGHTBITALPHA);

	//The materials look their texture up by name, so it has to exist first
	I::MaterialSystem->BeginRenderTargetAllocation();
	{
		m_pBuffer1 = I::MaterialSystem->CreateNamedRenderTargetTextureEx("_rt_GlowBuffer1", w, h, RT_SIZE_FULL_FRAME_BUFFER, IMAGE_FORMAT_RGB888, MATERIAL_RT_DEPTH_SHARED, nFlags, CREATERENDERTARGETFLAGS_HDR);
		m_pBuffer2 = I::MaterialSystem->CreateNamedRenderTargetTextureEx("_rt_GlowBuffer2", w, h, RT_SIZE_FULL_FRAME_BUFFER, IMAGE_FORMAT_RGB888, MATERIAL_RT_DEPTH_SHARED, nFlags, CREATERENDERTARGETFLAGS_HDR);

		m_pMatBlurX = G::Util.CreateMaterial(R"("BlurFilterX"
{
	"$basetexture" "_rt_GlowBuffer1"
})");
		m_pMatBlurY = G::Util.CreateMaterial(R"("BlurFilterY"
{
	"$basetexture" "_rt_GlowBuffer2"
})");
		m_pMatOverlay = G::Util.CreateMaterial(R"("UnlitGeneric"
{
	"$basetexture" "_rt_GlowBuffer1"
	"$additive" "1"
})");
	}
	I::MaterialSystem->EndRenderTargetAllocation();

	XASSERT(m_pBuffer1 == nullptr);
	XASSERT(m_pBuffer2 == nullptr);
	XASSERT(IsErrorMaterial(m_pMatBlurX) == true);
	XASSERT(IsErrorMaterial(m_pMatBlurY) == true);
	XASSERT(IsErrorMaterial(m_pMatOverlay) == true);

	m_bReady = (m_pBuffer1 && m_pBuffer2
		&& !IsErrorMaterial(m_pMatColor) && !IsErrorMaterial(m_pMatStencil)
		&& !IsErrorMaterial(m_pMatBlurX) && !IsErrorMaterial(m_pMatBlurY) && !IsErrorMaterial(m_pMatOverlay));
}

void CFeatures_Glow::Render()
{
	if (!IsActive() || !I::EngineClient->IsInGame() || I::EngineVGui->IsGameUIVisible())
		return;

	const int w = G::Draw.m_nScreenW;
	const int h = G::Draw.m_nScreenH;

	if (w <= 0 || h <= 0)
		return;

	std::vector<Target_t> vecTargets;
	GetTargets(vecTargets);

	if (vecTargets.empty())
		return;

	IMatRenderContext* pContext = I::MaterialSystem->GetRenderContext();

	if (!pContext)
		return;

	const bool bSuppressLighting = Vars::Glow.m_bSuppressLighting;
	const float flOldBlend = I::RenderView->GetBlend();
	float flOldColor[3] = { };
	I::RenderView->GetColorModulation(flOldColor);

	pContext->BeginRender();
	{
		m_bDrawing = true;

		if (bSuppressLighting)
			I::ModelRender->SuppressEngineLighting(true);

		DrawStencil(pContext, vecTargets);
		DrawBuffer(pContext, vecTargets, w, h);
		SetMaterial(nullptr);

		if (bSuppressLighting)
			I::ModelRender->SuppressEngineLighting(false);

		m_bDrawing = false;

		I::RenderView->SetColorModulation(flOldColor);
		I::RenderView->SetBlend(flOldBlend);

		if (Vars::Glow.m_nStyle == Vars::GLOW_BLUR)
			BlurBuffer(pContext, w, h);

		DrawOverlay(pContext, w, h);
	}
	pContext->EndRender();
}

void CFeatures_Glow::GetTargets(std::vector<Target_t>& vecTargets) const
{
	const int nLocalIndex = I::EngineClient->GetLocalPlayer();
	C_TerrorPlayer* pLocal = I::EntityList->GetClientEntity(nLocalIndex)->As<C_TerrorPlayer*>();

	if (!pLocal)
		return;

	const Vars::Glow_t& Glow = Vars::Glow;
	const Vector vLocal = pLocal->GetAbsOrigin();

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

				if (!Glow.m_Players.m_bEnabled || !ShouldDrawPlayer(pLocal, pPlayer) || !G::Util.IsInView(vLocal, pPlayer->GetAbsOrigin()))
					break;

				const bool bSurvivor = (pPlayer->GetTeamNumber() == TEAM_SURVIVOR);
				Color clrPlayer = bSurvivor ? g_clrSurvivor : g_clrInfected;

				if (Glow.m_nColor == Vars::GLOW_HEALTH && pPlayer->GetMaxHealth() > 0)
					clrPlayer = G::Util.GetHealthColor(pPlayer->GetActualHealth(), pPlayer->GetMaxHealth());

				vecTargets.push_back({ pPlayer, clrPlayer, Glow.m_Players.m_nAlpha });

				//The infected only have their claws
				if (Glow.m_bActiveWeapon && bSurvivor)
				{
					C_BaseCombatWeapon* pWeapon = pPlayer->GetActiveWeapon();

					if (pWeapon && pWeapon->ShouldDraw())
						vecTargets.push_back({ pWeapon, clrPlayer, Glow.m_Players.m_nAlpha });
				}

				break;
			}
			case Infected:
			{
				C_Infected* pInfected = pEntity->As<C_Infected*>();

				if (Glow.m_Commons.m_bEnabled && G::Util.IsInfectedAlive(pInfected->GetSolidFlags(), pInfected->m_nSequence()) && G::Util.IsInView(vLocal, pInfected->GetAbsOrigin()))
					vecTargets.push_back({ pInfected, g_clrInfected, Glow.m_Commons.m_nAlpha });

				break;
			}
			case Boomer:
			case Hunter:
			case Smoker:
			case Tank:
			{
				C_TerrorPlayer* pSpecial = pEntity->As<C_TerrorPlayer*>();

				if (Glow.m_Specials.m_bEnabled && !pSpecial->deadflag() && pSpecial->GetHealth() <= pSpecial->GetMaxHealth() && G::Util.IsInView(vLocal, pSpecial->GetAbsOrigin()))
					vecTargets.push_back({ pSpecial, g_clrInfected, Glow.m_Specials.m_nAlpha });

				break;
			}
			case Witch:
			{
				C_Witch* pWitch = pEntity->As<C_Witch*>();

				if (Glow.m_Witches.m_bEnabled && G::Util.IsWitchAlive(pWitch->GetSolidFlags(), pWitch->m_nSequence()) && G::Util.IsInView(vLocal, pWitch->GetAbsOrigin()))
					vecTargets.push_back({ pWitch, g_clrInfected, Glow.m_Witches.m_nAlpha });

				break;
			}
			case CWeaponSpawn:
			{
				C_WeaponSpawn* pSpawn = pEntity->As<C_WeaponSpawn*>();

				if (Glow.m_bWeaponSpawns && pSpawn->ShouldDraw() && G::Util.IsInView(vLocal, pSpawn->GetAbsOrigin()))
					vecTargets.push_back({ pSpawn, g_aSpawnInfo[U::Math.Clamp(pSpawn->m_weaponID(), 0, 13)].m_Color, Glow.m_nItemAlpha });

				break;
			}
			case CWeaponAmmoSpawn:
			{
				C_BaseEntity* pAmmo = pEntity->As<C_BaseEntity*>();

				if (Glow.m_bAmmoSpawns && pAmmo->ShouldDraw() && G::Util.IsInView(vLocal, pAmmo->GetAbsOrigin()))
					vecTargets.push_back({ pAmmo, g_clrAmmo, Glow.m_nItemAlpha });

				break;
			}
			default:
				break;
		}
	}
}

bool CFeatures_Glow::ShouldDrawPlayer(C_TerrorPlayer* pLocal, C_TerrorPlayer* pPlayer) const
{
	const int nTeam = pPlayer->GetTeamNumber();

	if (pPlayer->deadflag() || !G::Util.IsValidTeam(nTeam) || !pPlayer->ShouldDraw())
		return false;

	if (Vars::Glow.m_bIgnoreTeam && nTeam == pLocal->GetTeamNumber())
		return false;

	if (nTeam == TEAM_INFECTED)
		return (pPlayer->GetHealth() <= pPlayer->GetMaxHealth() && !pPlayer->IsGhost());

	return true;
}

void CFeatures_Glow::DrawStencil(IMatRenderContext* pContext, const std::vector<Target_t>& vecTargets)
{
	//Marks everything the models cover, even behind walls, so only what sticks out of them glows
	ShaderStencilState_t State = { };
	State.m_bEnable = true;
	State.m_nReferenceValue = 1;
	State.m_PassOp = STENCILOPERATION_REPLACE;
	State.m_ZFailOp = STENCILOPERATION_REPLACE;
	pContext->SetStencilState(State);

	//Too faint to be seen, the game has already drawn the models
	const float flBlack[3] = { 0.0f, 0.0f, 0.0f };
	SetMaterial(m_pMatStencil);
	I::RenderView->SetColorModulation(flBlack);
	I::RenderView->SetBlend(1.0f / 255.0f);

	const RenderableInstance_t Instance = { 255u };

	for (const Target_t& Target : vecTargets)
		Target.m_pEntity->DrawModel(STUDIO_RENDER, Instance);

	pContext->SetStencilState(ShaderStencilState_t());
}

void CFeatures_Glow::DrawBuffer(IMatRenderContext* pContext, const std::vector<Target_t>& vecTargets, const int w, const int h)
{
	SetMaterial(m_pMatColor);

	pContext->PushRenderTargetAndViewport();
	pContext->SetRenderTarget(m_pBuffer1);
	pContext->Viewport(0, 0, w, h);
	pContext->ClearColor4ub(0u, 0u, 0u, 0u);
	pContext->ClearBuffers(true, false, false);

	const RenderableInstance_t Instance = { 255u };

	for (const Target_t& Target : vecTargets)
	{
		const float flColor[3] = {
			static_cast<float>(Target.m_Color.r()) / 255.0f,
			static_cast<float>(Target.m_Color.g()) / 255.0f,
			static_cast<float>(Target.m_Color.b()) / 255.0f
		};

		I::RenderView->SetColorModulation(flColor);
		I::RenderView->SetBlend(static_cast<float>(Target.m_nAlpha) / 100.0f);

		Target.m_pEntity->DrawModel(STUDIO_RENDER | STUDIO_NOSHADOWS, Instance);
	}

	pContext->PopRenderTargetAndViewport();
}

void CFeatures_Glow::BlurBuffer(IMatRenderContext* pContext, const int w, const int h) const
{
	bool bFound = false;
	IMaterialVar* pBloomAmount = m_pMatBlurY->FindVar("$bloomamount", &bFound);

	if (pBloomAmount && bFound)
		pBloomAmount->SetFloatValue(static_cast<float>(Vars::Glow.m_nScale) / 10.0f);

	pContext->PushRenderTargetAndViewport();
	pContext->Viewport(0, 0, w, h);

	//Sideways into the second buffer, then up and down back into the first one
	pContext->SetRenderTarget(m_pBuffer2);
	DrawQuad(pContext, m_pMatBlurX, 0, 0, w, h);

	pContext->SetRenderTarget(m_pBuffer1);
	DrawQuad(pContext, m_pMatBlurY, 0, 0, w, h);

	pContext->PopRenderTargetAndViewport();
}

void CFeatures_Glow::DrawOverlay(IMatRenderContext* pContext, const int w, const int h) const
{
	//Only where DrawStencil left nothing
	ShaderStencilState_t State = { };
	State.m_bEnable = true;
	State.m_nReferenceValue = 0;
	State.m_CompareFunc = STENCILCOMPARISONFUNCTION_EQUAL;
	State.m_nWriteMask = 0u;
	pContext->SetStencilState(State);

	switch (Vars::Glow.m_nStyle)
	{
		case Vars::GLOW_OUTLINE:
		{
			//One pixel to every side
			DrawQuad(pContext, m_pMatOverlay, -1, 0, w, h);
			DrawQuad(pContext, m_pMatOverlay, 1, 0, w, h);
			DrawQuad(pContext, m_pMatOverlay, 0, -1, w, h);
			DrawQuad(pContext, m_pMatOverlay, 0, 1, w, h);
			break;
		}
		case Vars::GLOW_TF2:
		{
			DrawQuad(pContext, m_pMatOverlay, -2, -1, w, h);
			DrawQuad(pContext, m_pMatOverlay, 2, 1, w, h);
			break;
		}
		default:
		{
			DrawQuad(pContext, m_pMatOverlay, 0, 0, w, h);
			break;
		}
	}

	pContext->SetStencilState(ShaderStencilState_t());
}

void CFeatures_Glow::DrawQuad(IMatRenderContext* pContext, IMaterial* pMaterial, const int x, const int y, const int w, const int h) const
{
	pContext->DrawScreenSpaceRectangle(pMaterial, x, y, w, h, 0.0f, 0.0f, static_cast<float>(w - 1), static_cast<float>(h - 1), w, h);
}

void CFeatures_Glow::SetMaterial(IMaterial* pMaterial)
{
	m_pMaterial = pMaterial;
	I::ModelRender->ForcedMaterialOverride(pMaterial);
}
