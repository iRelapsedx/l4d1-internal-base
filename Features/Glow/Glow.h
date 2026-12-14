#pragma once

#include "../../SDK/SDK.h"
#include "../../SDK/L4D/Entities/C_Infected.h"
#include "../Vars.h"

class CFeatures_Glow
{
public:
	//Creates the materials and finds the render targets
	void Init();

	//Called every frame from DoPostScreenSpaceEffects, after the chams
	void Render();

	//False if the game is missing something we need
	inline bool IsReady() const {
		return m_bReady;
	}

	//The game's own outlines are left out while ours are on
	inline bool IsActive() const {
		return (m_bReady && Vars::Glow.m_bEnabled);
	}

	inline bool IsDrawing() const {
		return m_bDrawing;
	}

	//True if the game tries to replace the material we are drawing with
	inline bool IsBlocked(const IMaterial* pMaterial) const {
		return (m_pMaterial && pMaterial != m_pMaterial);
	}

private:
	struct Target_t {
		C_BaseEntity* m_pEntity;
		Color m_Color;
		int m_nAlpha;
	};

	void GetTargets(std::vector<Target_t>& vecTargets) const;
	bool ShouldDrawPlayer(C_TerrorPlayer* pLocal, C_TerrorPlayer* pPlayer) const;

	//In the order they are called
	void DrawStencil(IMatRenderContext* pContext, const std::vector<Target_t>& vecTargets);
	void DrawBuffer(IMatRenderContext* pContext, const std::vector<Target_t>& vecTargets, const int w, const int h);
	void BlurBuffer(IMatRenderContext* pContext, const int w, const int h) const;
	void DrawOverlay(IMatRenderContext* pContext, const int w, const int h) const;

	void DrawQuad(IMatRenderContext* pContext, IMaterial* pMaterial, const int x, const int y, const int w, const int h) const;
	void SetMaterial(IMaterial* pMaterial);

private:
	IMaterial* m_pMatColor = nullptr;
	IMaterial* m_pMatStencil = nullptr;
	IMaterial* m_pMatBlurX = nullptr;
	IMaterial* m_pMatBlurY = nullptr;
	IMaterial* m_pMatOverlay = nullptr;
	ITexture* m_pBuffer1 = nullptr;
	ITexture* m_pBuffer2 = nullptr;

	bool m_bReady = false;
	bool m_bDrawing = false;
	IMaterial* m_pMaterial = nullptr; //What we are drawing with
};

namespace F { inline CFeatures_Glow Glow; }
