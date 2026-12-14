#pragma once

#include "../../SDK/SDK.h"
#include "../../SDK/L4D/Entities/C_Infected.h"
#include "../Vars.h"

class CFeatures_Chams
{
public:
	//Creates the materials
	void Init();

	//Called every frame from DoPostScreenSpaceEffects, the game has drawn its own models by then
	void Render();

	//True if we draw the entity ourselves, the game has to skip it or it would cover ours
	bool IsHidden(const IClientEntity* pEntity) const;

	//True if the game tries to replace the material we are drawing with
	inline bool IsBlocked(const IMaterial* pMaterial) const {
		return (m_pMaterial && pMaterial != m_pMaterial);
	}

	//The game's own outlines are made from the models we hide
	inline void SetGameGlow(const bool bGameGlow) {
		m_bGameGlow = bGameGlow;
	}

private:
	struct Target_t {
		C_BaseAnimating* m_pEntity;
		Color m_Color;
	};

	void DrawGroup(IMatRenderContext* pContext, const Vars::ChamsGroup_t& Group, const std::vector<Target_t>& vecTargets);

	bool ShouldDrawPlayer(C_TerrorPlayer* pLocal, C_TerrorPlayer* pPlayer) const;
	bool ShouldDrawWitch(C_Witch* pWitch) const;
	bool IsInView(const Vector& vLocal, const Vector& vOrigin) const;

	IMaterial* GetMaterial(const int nMaterial) const;

private:
	IMaterial* m_pMatDebug = nullptr;
	IMaterial* m_pMatShaded = nullptr;
	IMaterial* m_pMatShiny = nullptr;
	IMaterial* m_pMatFlat = nullptr;

	bool m_bDrawing = false;
	bool m_bGameGlow = false;
	IMaterial* m_pMaterial = nullptr; //What we are drawing with, if it's not the original one

	//What we drew last, only ever compared since the entities might be gone already
	std::vector<const void*> m_vecDrawn;
	int m_nFrame = 0;
};

namespace F { inline CFeatures_Chams Chams; }
