#pragma once

#include "../../SDK/SDK.h"
#include "../../SDK/L4D/Entities/C_Infected.h"
#include "../../SDK/L4D/Entities/C_PipeBomb.h"

class CFeatures_Aimbot
{
public:
	//Called from CreateMove, before the no-spread
	void Run(C_TerrorPlayer* pLocal, C_TerrorWeapon* pWeapon, CUserCmd* pCmd);

	//True if this command can't fire anyway and perfect silent wants its angles left alone
	bool ShouldLeaveAngles(C_TerrorPlayer* pLocal, C_TerrorWeapon* pWeapon, CUserCmd* pCmd);

	//If the weapon is ready by the time the game runs this command
	bool CanFire(C_TerrorPlayer* pLocal, C_TerrorWeapon* pWeapon, CUserCmd* pCmd);

private:
	struct Target_t {
		Vector m_vPos = { };
		Vector m_vAngles = { };
		float m_flScore = FLT_MAX; //Lower is better
	};

	//What every target is compared against
	struct View_t {
		C_TerrorPlayer* m_pLocal = nullptr;
		Vector m_vEye = { };
		Vector m_vAngles = { };
	};

	bool ShouldRun(C_TerrorPlayer* pLocal, C_TerrorWeapon* pWeapon, CUserCmd* pCmd) const;
	Vector GetEyePosition(C_TerrorPlayer* pLocal) const;

	//Finding a target
	bool FindTarget(const View_t& View, Target_t& Target);
	void FindPipebombs();
	bool IsValidTarget(C_TerrorPlayer* pLocal, IClientEntity* pEntity) const;
	bool IsValidPlayer(C_TerrorPlayer* pLocal, C_TerrorPlayer* pPlayer) const;
	bool IsValidCommon(C_Infected* pInfected) const;
	bool IsValidWitch(C_Witch* pWitch) const;
	bool IsNearPipebomb(C_Infected* pInfected) const;
	void CheckHitboxes(const View_t& View, C_BaseAnimating* pEntity, Target_t& Target) const;
	bool IsVisible(const View_t& View, C_BaseEntity* pEntity, const Vector& vPos) const;

	//Aiming at it
	bool Aim(const View_t& View, const Target_t& Target, CUserCmd* pCmd, const bool bCanFire) const;
	void SetAngles(Vector vAngles, CUserCmd* pCmd, const bool bMoveView) const;

private:
	std::vector<C_PipeBombProjectile*> m_vecPipebombs = { }; //Only valid while looking for a target
	bool m_bRelease = false; //Auto pistol lets go of the trigger every other command

	//The first command that was made this frame
	int m_nFrame = -1;
	int m_nFirstCommand = 0;
};

namespace F { inline CFeatures_Aimbot Aimbot; }
