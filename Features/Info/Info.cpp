#include "Info.h"

#include "../Vars.h"

static const char* GetBool(const bool bValue)
{
	return bValue ? "true" : "false";
}

static bool IsGun(C_BaseCombatWeapon* pWeapon)
{
	ClientClass* pCC = pWeapon->GetClientClass();

	if (!pCC)
		return false;

	switch (pCC->m_ClassID)
	{
		case CAssaultRifle:
		case CAutoShotgun:
		case CPistol:
		case CPumpShotgun:
		case CSniperRifle:
		case CSubMachinegun:
			return true;
		default:
			return false;
	}
}

void CFeatures_Info::Render()
{
	if (!Vars::Menu.m_bDisplayInfo || !I::EngineClient->IsInGame())
		return;

	//Right below the watermark
	m_nY = (5 + G::Draw.GetFontHeight(EFonts::DEBUG));

	Line("I::GlobalVars->curtime: %f", I::GlobalVars->curtime);
	Line("I::GlobalVars->realtime: %f", I::GlobalVars->realtime);
	Line("I::GlobalVars->interval_per_tick: %f", I::GlobalVars->interval_per_tick);
	Line("I::GlobalVars->maxClients: %i", I::GlobalVars->maxClients);

	IClientEntity* pEntity = I::EntityList->GetClientEntity(I::EngineClient->GetLocalPlayer());

	if (!pEntity)
		return;

	C_TerrorPlayer* pLocal = pEntity->As<C_TerrorPlayer*>();

	const Vector vOrigin = pLocal->GetAbsOrigin();
	const Vector vOldOrigin = pLocal->GetOldOrigin();
	const Vector vShoot = pLocal->Weapon_ShootPosition();

	Line("GetRagdollType: %i", pLocal->GetRagdollType());
	Line("GetAbsOrigin: %f, %f, %f", vOrigin.x, vOrigin.y, vOrigin.z);
	Line("GetOldOrigin: %f, %f, %f", vOldOrigin.x, vOldOrigin.y, vOldOrigin.z);
	Line("BloodColor: %i", pLocal->BloodColor());
	Line("GetTeamNumber: %i", pLocal->GetTeamNumber());
	Line("GetHealth: %i", pLocal->GetHealth());
	Line("GetMaxHealth: %i", pLocal->GetMaxHealth());
	Line("GetActualHealth: %i", pLocal->GetActualHealth());
	Line("GetClass: %i", pLocal->GetClass());
	Line("Weapon_ShootPosition: %f, %f, %f", vShoot.x, vShoot.y, vShoot.z);
	Line("GetMinFOV: %f", pLocal->GetMinFOV());
	Line("IsDucked: %s", GetBool(pLocal->IsDucked()));
	Line("IsDucking: %s", GetBool(pLocal->IsDucking()));
	Line("GetFallVelocity: %f", pLocal->GetFallVelocity());
	Line("GetRunTopSpeed: %f", pLocal->GetRunTopSpeed());
	Line("GetWalkTopSpeed: %f", pLocal->GetWalkTopSpeed());
	Line("GetCrouchTopSpeed: %f", pLocal->GetCrouchTopSpeed());
	Line("CanAttack: %s", GetBool(pLocal->CanAttack()));
	Line("IsReadyToShove: %s", GetBool(pLocal->IsReadyToShove()));
	Line("GetCrawlTopSpeed: %f", pLocal->GetCrawlTopSpeed());
	Line("CanAttackFull: %s", GetBool(pLocal->CanAttackFull()));
	Line("m_survivorCharacter: %i", pLocal->m_survivorCharacter());
	Line("m_zombieClass: %i", pLocal->m_zombieClass());

	C_BaseCombatWeapon* pWeapon = pLocal->GetActiveWeapon();

	//Only guns have a spread
	if (pWeapon && IsGun(pWeapon))
		Line("GetCurrentSpread: %f", pWeapon->As<C_TerrorWeapon*>()->GetCurrentSpread());
}

void CFeatures_Info::Line(const char* const szFormat, ...)
{
	char szLine[256] = { '\0' };

	va_list vaList;
	va_start(vaList, szFormat);
	vsprintf_s(szLine, szFormat, vaList);
	va_end(vaList);

	G::Draw.String(EFonts::DEBUG, 5, m_nY, { 240, 240, 240, 255 }, TXT_DEFAULT, "%s", szLine);
	m_nY += G::Draw.GetFontHeight(EFonts::DEBUG);
}
