#pragma once

#include "../../SDK/SDK.h"
#include "../../SDK/L4D/Entities/C_Infected.h"
#include "../Vars.h"

class CFeatures_Radar
{
public:
	//Called every frame from EngineVGui::Paint
	void Render();

	//The menu uses these to let the radar be dragged around
	bool IsInside(const int x, const int y) const;
	void MoveTo(const int x, const int y);

	inline void SetHighlighted(const bool bHighlighted) {
		m_bHighlighted = bHighlighted;
	}

private:
	void DrawWindow();
	void DrawPlayer(C_TerrorPlayer* pLocal, C_TerrorPlayer* pPlayer, const int nIndex);
	void DrawCommon(C_Infected* pInfected);
	void DrawSpecial(C_TerrorPlayer* pSpecial, const Vars::RadarIcon_t& Icon, const int nAvatar = -1);
	void DrawWitch(C_Witch* pWitch);

	//An avatar is drawn instead of the texture if there is one
	void DrawIcon(const Vector& vOrigin, const int nTexture, const Vars::RadarIcon_t& Icon, const Color& clrFill, const Color& clrOutline, const int nAvatar = -1);
	void WorldToRadar(const Vector& vOrigin, float& x, float& y) const;

private:
	bool m_bVisible = false;
	bool m_bHighlighted = false;

	//Where we are and which way we look
	Vector m_vLocal = { };
	float m_flSin = 0.0f;
	float m_flCos = 1.0f;
};

namespace F { inline CFeatures_Radar Radar; }
