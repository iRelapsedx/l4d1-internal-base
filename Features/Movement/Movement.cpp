#include "Movement.h"

#include "../Vars.h"

#include <limits>

void CFeatures_Movement::Run(C_TerrorPlayer* pLocal, CUserCmd* pCmd)
{
	//Everything here only matters while in the air
	if (pLocal->m_fFlags() & FL_ONGROUND)
		return;

	if (Vars::Movement.m_bBunnyhop)
		Bunnyhop(pCmd);

	if (Vars::Movement.m_bAutoStrafe)
		AutoStrafe(pCmd);

	if (Vars::Movement.m_bAntiFallDamage)
		AntiFallDamage(pLocal, pCmd);
}

void CFeatures_Movement::Bunnyhop(CUserCmd* pCmd)
{
	//Letting go of jump in the air makes the held key count as a new press on landing
	pCmd->buttons &= ~IN_JUMP;
}

void CFeatures_Movement::AutoStrafe(CUserCmd* pCmd)
{
	constexpr float flMaxSideMove = 450.0f;

	//Strafe towards the side we're turning to
	if (pCmd->mousedx != 0)
		pCmd->sidemove = (pCmd->mousedx < 0) ? -flMaxSideMove : flMaxSideMove;
}

void CFeatures_Movement::AntiFallDamage(C_TerrorPlayer* pLocal, CUserCmd* pCmd)
{
	constexpr float flMinFallVelocity = 500.0f;
	constexpr float flInterval = 0.5f;

	static float flNextTime = 0.0f;

	if (pLocal->GetFallVelocity() <= flMinFallVelocity || I::GlobalVars->realtime <= flNextTime)
		return;

	//An invalid move makes the game reset our velocity
	pCmd->forwardmove = std::numeric_limits<float>::quiet_NaN();
	flNextTime = I::GlobalVars->realtime + flInterval;
}
