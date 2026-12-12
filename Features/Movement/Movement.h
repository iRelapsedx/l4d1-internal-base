#pragma once

#include "../../SDK/SDK.h"

class CFeatures_Movement
{
public:
	void Run(C_TerrorPlayer* pLocal, CUserCmd* pCmd);

private:
	void Bunnyhop(CUserCmd* pCmd);
	void AutoStrafe(CUserCmd* pCmd);
	void AntiFallDamage(C_TerrorPlayer* pLocal, CUserCmd* pCmd);
};

namespace F { inline CFeatures_Movement Movement; }
