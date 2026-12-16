#include "AutoShove.h"

#include "../Vars.h"

void CFeatures_AutoShove::Run(C_TerrorPlayer* pLocal, CUserCmd* pCmd)
{
	if (!ShouldRun(pLocal, pCmd))
		return;

	const Vector vEye = pLocal->Weapon_ShootPosition();
	const int nLocalIndex = I::EngineClient->GetLocalPlayer();

	float flClosest = static_cast<float>(Vars::AutoShove.m_nRange);
	Vector vTarget = { };
	bool bFound = false;

	for (int n = 1; n < (I::EntityList->GetMaxEntities() + 1); n++)
	{
		if (n == nLocalIndex)
			continue;

		IClientEntity* pEntity = I::EntityList->GetClientEntity(n);

		if (!pEntity || pEntity->IsDormant() || !IsValidTarget(pEntity))
			continue;

		const Vector vPos = pEntity->As<C_BaseEntity*>()->WorldSpaceCenter();
		const float flDistance = (vPos - vEye).Lenght();

		if (flDistance > flClosest || !IsVisible(pLocal, vEye, pEntity, vPos))
			continue;

		flClosest = flDistance;
		vTarget = vPos;
		bFound = true;
	}

	if (!bFound)
		return;

	//Turn to it for this command only, the shove goes where the command looks
	Vector vAngles = { };
	U::Math.VectorAngles(vTarget - vEye, vAngles);
	U::Math.ClampAngles(vAngles);

	G::Util.FixMovement(vAngles, pCmd);
	pCmd->viewangles = vAngles;
	pCmd->buttons |= IN_ATTACK2;
}

bool CFeatures_AutoShove::ShouldRun(C_TerrorPlayer* pLocal, CUserCmd* pCmd) const
{
	if (!Vars::AutoShove.m_bEnabled || (pCmd->buttons & IN_USE))
		return false;

	if (pLocal->GetTeamNumber() != TEAM_SURVIVOR || pLocal->m_isIncapacitated())
		return false;

	//Shoving again has to wait a little, longer the more often it was done
	return pLocal->IsReadyToShove();
}

bool CFeatures_AutoShove::IsValidTarget(IClientEntity* pEntity) const
{
	ClientClass* pCC = pEntity->GetClientClass();

	if (!pCC)
		return false;

	switch (pCC->m_ClassID)
	{
		case Infected:
		{
			C_Infected* pInfected = pEntity->As<C_Infected*>();

			return (Vars::AutoShove.m_bCommons && G::Util.IsInfectedAlive(pInfected->GetSolidFlags(), pInfected->m_nSequence()));
		}
		//A tank can't be shoved
		case Boomer:
		case Hunter:
		case Smoker:
		{
			C_TerrorPlayer* pSpecial = pEntity->As<C_TerrorPlayer*>();

			return (Vars::AutoShove.m_bSpecials && pSpecial->IsAlive() && !pSpecial->IsGhost());
		}
		default:
			return false;
	}
}

bool CFeatures_AutoShove::IsVisible(C_TerrorPlayer* pLocal, const Vector& vEye, IClientEntity* pEntity, const Vector& vPos) const
{
	CTraceFilterHitAll Filter(pLocal);
	trace_t Trace = { };
	G::Util.Trace(vEye, vPos, MASK_SHOT, &Filter, &Trace);

	return (!Trace.DidHit() || Trace.m_pEnt == pEntity);
}
