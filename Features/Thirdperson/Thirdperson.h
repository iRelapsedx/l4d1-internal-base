#pragma once

#include "../../SDK/SDK.h"

class CFeatures_Thirdperson
{
public:
	//Called right after the game's own camera update (CAM_Think), which takes thirdperson away again when sv_cheats is off
	void Run(IInput* pInput);

	inline bool IsActive() const {
		return m_bForced;
	}

private:
	bool ShouldRun(C_TerrorPlayer* pLocal) const;
	float GetDistance(C_TerrorPlayer* pLocal, const Vector& vAngles) const;

private:
	bool m_bToggled = false;
	bool m_bKeyDown = false;
	bool m_bForced = false; //The camera is ours, so it has to be handed back when we're done
};

namespace F { inline CFeatures_Thirdperson Thirdperson; }