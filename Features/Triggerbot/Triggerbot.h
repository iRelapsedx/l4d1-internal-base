#pragma once

#include "../../SDK/SDK.h"
#include "../../SDK/L4D/Entities/C_Infected.h"

class CFeatures_Triggerbot
{
public:
	//Called from CreateMove, after the aimbot
	void Run(C_TerrorPlayer* pLocal, C_TerrorWeapon* pWeapon, CUserCmd* pCmd);

private:
	bool ShouldRun(C_TerrorPlayer* pLocal, C_TerrorWeapon* pWeapon, CUserCmd* pCmd) const;
	bool IsOnTarget(C_TerrorPlayer* pLocal, CUserCmd* pCmd) const;
	bool IsValidTarget(C_BaseEntity* pEntity) const;

private:
	float m_flOnTarget = -1.0f; //When the crosshair got onto the target, -1 while it isn't on one
};

namespace F { inline CFeatures_Triggerbot Triggerbot; }
