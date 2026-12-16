#include "Aimbot.h"

#include "../Vars.h"
#include "../Menu/Menu.h"

void CFeatures_Aimbot::Run(C_TerrorPlayer* pLocal, C_TerrorWeapon* pWeapon, CUserCmd* pCmd)
{
	const bool bCanFire = CanFire(pLocal, pWeapon, pCmd);

	if (!ShouldRun(pLocal, pWeapon, pCmd))
		return;

	View_t View = { };
	View.m_pLocal = pLocal;
	View.m_vEye = GetEyePosition(pLocal);
	I::EngineClient->GetViewAngles(View.m_vAngles);

	Target_t Target = { };

	if (!FindTarget(View, Target))
		return;

	const bool bSmooth = (Vars::Aimbot.m_nMethod == Vars::METHOD_SMOOTH);
	const int nButtons = pCmd->buttons;

	if (Vars::Aimbot.m_bAutoShoot)
		pCmd->buttons |= IN_ATTACK;

	//These fire once per click
	const int nClassID = pWeapon->GetClientClass()->m_ClassID;

	if (Vars::Aimbot.m_bAutoPistol && (nClassID == CPistol || nClassID == CSniperRifle) && (pCmd->buttons & IN_ATTACK))
	{
		m_bRelease = !m_bRelease;

		if (m_bRelease)
			pCmd->buttons &= ~IN_ATTACK;
	}

	//Smooth is still on its way, only the player decides to shoot until it gets there
	if (!Aim(View, Target, pCmd, bCanFire) && bSmooth)
		pCmd->buttons = nButtons;
}

bool CFeatures_Aimbot::ShouldLeaveAngles(C_TerrorPlayer* pLocal, C_TerrorWeapon* pWeapon, CUserCmd* pCmd)
{
	return (Vars::Aimbot.m_bEnabled && Vars::Aimbot.m_nMethod == Vars::METHOD_PERFECT && !CanFire(pLocal, pWeapon, pCmd));
}

bool CFeatures_Aimbot::ShouldRun(C_TerrorPlayer* pLocal, C_TerrorWeapon* pWeapon, CUserCmd* pCmd) const
{
	if (!Vars::Aimbot.m_bEnabled || (pCmd->buttons & IN_USE))
		return false;

	//Without a key it's always on
	if (Vars::Aimbot.m_nKey && !F::Menu.IsKeyDown(Vars::Aimbot.m_nKey))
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
			return true;
		default:
			return false;
	}
}

bool CFeatures_Aimbot::CanFire(C_TerrorPlayer* pLocal, C_TerrorWeapon* pWeapon, CUserCmd* pCmd)
{
	//Commands made in the same frame are predicted after it, so the tick base doesn't know about them yet
	if (m_nFrame != I::GlobalVars->framecount)
	{
		m_nFrame = I::GlobalVars->framecount;
		m_nFirstCommand = pCmd->command_number;
	}

	//The time the game will run this command at
	const int nTick = pLocal->m_nTickBase() + (pCmd->command_number - m_nFirstCommand);

	return (TICKS_TO_TIME(static_cast<float>(nTick)) >= pWeapon->m_flNextPrimaryAttack());
}

Vector CFeatures_Aimbot::GetEyePosition(C_TerrorPlayer* pLocal) const
{
	const Vector vEye = pLocal->m_isIncapacitated() ? (pLocal->GetAbsOrigin() + pLocal->m_vecViewOffset()) : pLocal->Weapon_ShootPosition();

	//The game moves us before it fires
	return (vEye + (pLocal->m_vecVelocity() * I::GlobalVars->interval_per_tick));
}

#pragma region Target

bool CFeatures_Aimbot::FindTarget(const View_t& View, Target_t& Target)
{
	FindPipebombs();

	const int nLocalIndex = I::EngineClient->GetLocalPlayer();

	for (int n = 1; n < (I::EntityList->GetMaxEntities() + 1); n++)
	{
		if (n == nLocalIndex)
			continue;

		IClientEntity* pEntity = I::EntityList->GetClientEntity(n);

		if (pEntity && !pEntity->IsDormant() && IsValidTarget(View.m_pLocal, pEntity))
			CheckHitboxes(View, pEntity->As<C_BaseAnimating*>(), Target);
	}

	return (Target.m_flScore < FLT_MAX);
}

void CFeatures_Aimbot::FindPipebombs()
{
	constexpr float flMaxSpeed = 80.0f; //Faster ones are still flying

	m_vecPipebombs.clear();

	if (!Vars::Aimbot.m_bCommons || !Vars::Aimbot.m_bIgnorePipebomb)
		return;

	for (int n = (I::EngineClient->GetMaxClients() + 1); n < (I::EntityList->GetMaxEntities() + 1); n++)
	{
		IClientEntity* pEntity = I::EntityList->GetClientEntity(n);

		if (!pEntity || pEntity->IsDormant())
			continue;

		ClientClass* pCC = pEntity->GetClientClass();

		if (!pCC || pCC->m_ClassID != CPipeBombProjectile)
			continue;

		C_PipeBombProjectile* pBomb = pEntity->As<C_PipeBombProjectile*>();

		if (pBomb->m_vecVelocity().Lenght() <= flMaxSpeed)
			m_vecPipebombs.push_back(pBomb);
	}
}

bool CFeatures_Aimbot::IsValidTarget(C_TerrorPlayer* pLocal, IClientEntity* pEntity) const
{
	ClientClass* pCC = pEntity->GetClientClass();

	if (!pCC)
		return false;

	switch (pCC->m_ClassID)
	{
		case CTerrorPlayer:
		case SurvivorBot:
			return (Vars::Aimbot.m_bPlayers && IsValidPlayer(pLocal, pEntity->As<C_TerrorPlayer*>()));
		case Infected:
			return (Vars::Aimbot.m_bCommons && IsValidCommon(pEntity->As<C_Infected*>()));
		case Boomer:
		case Hunter:
		case Smoker:
		case Tank:
		{
			C_TerrorPlayer* pSpecial = pEntity->As<C_TerrorPlayer*>();

			return (Vars::Aimbot.m_bSpecials && pSpecial->IsAlive() && pSpecial->GetHealth() <= pSpecial->GetMaxHealth());
		}
		case Witch:
			return (Vars::Aimbot.m_bWitches && IsValidWitch(pEntity->As<C_Witch*>()));
		default:
			return false;
	}
}

bool CFeatures_Aimbot::IsValidPlayer(C_TerrorPlayer* pLocal, C_TerrorPlayer* pPlayer) const
{
	const int nTeam = pPlayer->GetTeamNumber();

	if (!pPlayer->IsAlive() || !G::Util.IsValidTeam(nTeam))
		return false;

	if (Vars::Aimbot.m_bIgnoreTeam && nTeam == pLocal->GetTeamNumber())
		return false;

	if (nTeam == TEAM_INFECTED)
		return (pPlayer->GetHealth() <= pPlayer->GetMaxHealth() && !pPlayer->IsGhost());

	return true;
}

bool CFeatures_Aimbot::IsValidCommon(C_Infected* pInfected) const
{
	//Running around while burning
	constexpr int nFirstBurning = 74;
	constexpr int nLastBurning = 75;

	const int nSequence = pInfected->m_nSequence();

	if (!G::Util.IsInfectedAlive(pInfected->GetSolidFlags(), nSequence))
		return false;

	if (Vars::Aimbot.m_bIgnoreBurning && nSequence >= nFirstBurning && nSequence <= nLastBurning)
		return false;

	return !IsNearPipebomb(pInfected);
}

bool CFeatures_Aimbot::IsValidWitch(C_Witch* pWitch) const
{
	if (!G::Util.IsWitchAlive(pWitch->GetSolidFlags(), pWitch->m_nSequence()))
		return false;

	return !(Vars::Aimbot.m_bIgnoreCalm && pWitch->m_rage() < 1.0f);
}

bool CFeatures_Aimbot::IsNearPipebomb(C_Infected* pInfected) const
{
	constexpr float flRadiusMargin = 15.0f;

	for (C_PipeBombProjectile* const pBomb : m_vecPipebombs)
	{
		const Vector vInfected = pInfected->WorldSpaceCenter();
		const Vector vBomb = pBomb->WorldSpaceCenter();

		if ((vBomb - vInfected).Lenght() >= (pBomb->GetDamageRadius() - flRadiusMargin))
			continue;

		//Walls protect from the explosion
		CTraceFilterWorldAndPropsOnly Filter;
		trace_t Trace = { };
		G::Util.Trace(vInfected, vBomb, MASK_SHOT, &Filter, &Trace);

		if (!Trace.DidHit())
			return true;
	}

	return false;
}

void CFeatures_Aimbot::CheckHitboxes(const View_t& View, C_BaseAnimating* pEntity, Target_t& Target) const
{
	static const int aGroups[] = {
		HITGROUP_HEAD, HITGROUP_CHEST, HITGROUP_STOMACH,
		HITGROUP_LEFTARM, HITGROUP_RIGHTARM, HITGROUP_LEFTLEG, HITGROUP_RIGHTLEG
	};

	const int nWanted = (Vars::Aimbot.m_nHitbox == Vars::HITBOX_CHEST) ? HITGROUP_CHEST : HITGROUP_HEAD;

	//The wanted one goes first, the rest is only looked at if it can't be hit
	const int nOthers = Vars::Aimbot.m_bScanHitboxes ? static_cast<int>(ARRAYSIZE(aGroups)) : 0;

	for (int n = -1; n < nOthers; n++)
	{
		const int nGroup = (n < 0) ? nWanted : aGroups[n];

		if (n >= 0 && nGroup == nWanted)
			continue;

		Vector vPos = { };

		if (!pEntity->GetHitboxPositionByGroup(nGroup, vPos))
			continue;

		const Vector vDelta = (vPos - View.m_vEye);
		Vector vAngles = { };
		U::Math.VectorAngles(vDelta, vAngles);

		float flScore = vDelta.Lenght();

		if (Vars::Aimbot.m_nSort == Vars::SORT_CROSSHAIR)
		{
			flScore = U::Math.GetFovBetween(View.m_vAngles, vAngles);

			if (flScore > static_cast<float>(Vars::Aimbot.m_nFOV))
				continue;
		}

		//Tracing is the expensive part, so only do it for something better than what we have
		if (flScore >= Target.m_flScore || !IsVisible(View, pEntity, vPos))
			continue;

		Target.m_vPos = vPos;
		Target.m_vAngles = vAngles;
		Target.m_flScore = flScore;
		return;
	}
}

bool CFeatures_Aimbot::IsVisible(const View_t& View, C_BaseEntity* pEntity, const Vector& vPos) const
{
	constexpr unsigned int nMask = (MASK_SHOT | CONTENTS_GRATE);
	constexpr float flMaxThickness = 15.0f;

	CTraceFilterHitAll FilterLocal(View.m_pLocal);
	trace_t Trace = { };
	G::Util.Trace(View.m_vEye, vPos, nMask, &FilterLocal, &Trace);

	if (!Trace.DidHit() || Trace.m_pEnt == pEntity)
		return true;

	if (!Vars::Aimbot.m_bAutoWall)
		return false;

	//Somebody is standing in the way
	if (Trace.m_pEnt && Trace.m_pEnt->IsPlayer())
		return false;

	//Coming from the other side shows where the wall ends
	CTraceFilterHitAll FilterTarget(pEntity);
	trace_t TraceBack = { };
	G::Util.Trace(vPos, View.m_vEye, nMask, &FilterTarget, &TraceBack);

	if (TraceBack.startsolid || (TraceBack.m_pEnt && TraceBack.m_pEnt != View.m_pLocal && TraceBack.m_pEnt->IsPlayer()))
		return false;

	return ((TraceBack.endpos - Trace.endpos).Lenght() < flMaxThickness);
}

#pragma endregion

#pragma region Aim

//Returns false if the command doesn't point at the target
bool CFeatures_Aimbot::Aim(const View_t& View, const Target_t& Target, CUserCmd* pCmd, const bool bCanFire) const
{
	switch (Vars::Aimbot.m_nMethod)
	{
		case Vars::METHOD_PLAIN:
		{
			SetAngles(Target.m_vAngles, pCmd, true);
			return true;
		}
		case Vars::METHOD_SMOOTH:
		{
			//About half a head
			constexpr float flMaxMiss = 4.0f;

			const float flSteps = static_cast<float>(U::Math.Max(Vars::Aimbot.m_nSmoothing, 1));

			Vector vAngles = View.m_vAngles;
			vAngles.x += (U::Math.NormalizeAngle(Target.m_vAngles.x - vAngles.x) / flSteps);
			vAngles.y += (U::Math.NormalizeAngle(Target.m_vAngles.y - vAngles.y) / flSteps);

			SetAngles(vAngles, pCmd, true);

			const float flFov = U::Math.GetFovBetween(vAngles, Target.m_vAngles);

			return (flFov < 45.0f && (::tanf(DEG2RAD(flFov)) * (Target.m_vPos - View.m_vEye).Lenght()) < flMaxMiss);
		}
		case Vars::METHOD_PERFECT:
		{
			//Nothing to hide if nothing gets fired
			if (!bCanFire || !(pCmd->buttons & IN_ATTACK))
				return false;

			SetAngles(Target.m_vAngles, pCmd, false);
			return true;
		}
		default:
		{
			SetAngles(Target.m_vAngles, pCmd, false);
			return true;
		}
	}
}

void CFeatures_Aimbot::SetAngles(Vector vAngles, CUserCmd* pCmd, const bool bMoveView) const
{
	U::Math.ClampAngles(vAngles);

	//Keep walking where the keys point to
	G::Util.FixMovement(vAngles, pCmd);
	pCmd->viewangles = vAngles;

	if (bMoveView)
		I::EngineClient->SetViewAngles(vAngles);
}

#pragma endregion
