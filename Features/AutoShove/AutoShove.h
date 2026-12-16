#pragma once

#include "../../SDK/SDK.h"
#include "../../SDK/L4D/Entities/C_Infected.h"

class CFeatures_AutoShove
{
public:
	//Called from CreateMove, after the aimbot and the triggerbot
	void Run(C_TerrorPlayer* pLocal, CUserCmd* pCmd);

private:
	bool ShouldRun(C_TerrorPlayer* pLocal, CUserCmd* pCmd) const;
	bool IsValidTarget(IClientEntity* pEntity) const;
	bool IsVisible(C_TerrorPlayer* pLocal, const Vector& vEye, IClientEntity* pEntity, const Vector& vPos) const;
};

namespace F { inline CFeatures_AutoShove AutoShove; }
