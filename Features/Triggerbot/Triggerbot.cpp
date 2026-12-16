#include "Triggerbot.h"

#include "../Vars.h"
#include "../Aimbot/Aimbot.h"
#include "../Menu/Menu.h"

void CFeatures_Triggerbot::Run(C_TerrorPlayer* pLocal, C_TerrorWeapon* pWeapon, CUserCmd* pCmd)
{
	if (!ShouldRun(pLocal, pWeapon, pCmd) || !IsOnTarget(pLocal, pCmd))
	{
		m_flOnTarget = -1.0f;
		return;
	}

	if (m_flOnTarget < 0.0f)
		m_flOnTarget = I::GlobalVars->realtime;

	const float flDelay = (static_cast<float>(Vars::Triggerbot.m_nDelay) / 1000.0f);

	//Pistols only fire again after the trigger was let go, so it's only pulled when the weapon is ready
	if ((I::GlobalVars->realtime - m_flOnTarget) >= flDelay && F::Aimbot.CanFire(pLocal, pWeapon, pCmd))
		pCmd->buttons |= IN_ATTACK;
}

bool CFeatures_Triggerbot::ShouldRun(C_TerrorPlayer* pLocal, C_TerrorWeapon* pWeapon, CUserCmd* pCmd) const
{
	if (!Vars::Triggerbot.m_bEnabled || (pCmd->buttons & IN_USE))
		return false;

	//Without a key it's always on
	if (Vars::Triggerbot.m_nKey && !F::Menu.IsKeyDown(Vars::Triggerbot.m_nKey))
		return false;

	if (pLocal->GetTeamNumber() != TEAM_SURVIVOR || !pLocal->CanAttackFull())
		return false;

	ClientClass* pCC = pWeapon->GetClientClass();

	if (!pCC)
		return false;

	switch (pCC->m_ClassID)
	{
		case CSubMachinegun:
		case CAssaultRifle:
		case CSniperRifle:
		case CPistol:
		case CAutoShotgun:
		case CPumpShotgun:
			return true;
		default:
			return false;
	}
}

bool CFeatures_Triggerbot::IsOnTarget(C_TerrorPlayer* pLocal, CUserCmd* pCmd) const
{
	constexpr float flRange = 8192.0f;
	constexpr unsigned int nMask = (MASK_SHOT | CONTENTS_GRATE);

	const Vector vEye = pLocal->m_isIncapacitated() ? (pLocal->GetAbsOrigin() + pLocal->m_vecViewOffset()) : pLocal->Weapon_ShootPosition();

	//Where this command shoots at, after the aimbot
	Vector vForward = { };
	U::Math.AngleVectors(pCmd->viewangles, &vForward);

	CTraceFilterHitAll Filter(pLocal);
	trace_t Trace = { };
	G::Util.Trace(vEye, vEye + (vForward * flRange), nMask, &Filter, &Trace);

	if (!Trace.m_pEnt || (Vars::Triggerbot.m_bHeadOnly && Trace.hitgroup != HITGROUP_HEAD))
		return false;

	return IsValidTarget(Trace.m_pEnt);
}

bool CFeatures_Triggerbot::IsValidTarget(C_BaseEntity* pEntity) const
{
	ClientClass* pCC = pEntity->GetClientClass();

	if (!pCC)
		return false;

	switch (pCC->m_ClassID)
	{
		case Infected:
		{
			C_Infected* pInfected = pEntity->As<C_Infected*>();

			return (Vars::Triggerbot.m_bCommons && G::Util.IsInfectedAlive(pInfected->GetSolidFlags(), pInfected->m_nSequence()));
		}
		case Boomer:
		case Hunter:
		case Smoker:
		case Tank:
		{
			C_TerrorPlayer* pSpecial = pEntity->As<C_TerrorPlayer*>();

			return (Vars::Triggerbot.m_bSpecials && pSpecial->IsAlive() && !pSpecial->IsGhost());
		}
		case Witch:
		{
			C_Witch* pWitch = pEntity->As<C_Witch*>();

			if (!Vars::Triggerbot.m_bWitches || !G::Util.IsWitchAlive(pWitch->GetSolidFlags(), pWitch->m_nSequence()))
				return false;

			return !(Vars::Triggerbot.m_bIgnoreCalm && pWitch->m_rage() < 1.0f);
		}
		default:
			return false;
	}
}
