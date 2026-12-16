#include "Thirdperson.h"

#include "../Vars.h"
#include "../Menu/Menu.h"

//Engine slot 126 (+0x1F8), whose camera it is. client.dll makes the same call before it touches one.
static int GetSplitScreenSlot()
{
	return U::VFunc.Get<int(__thiscall*)(const void*)>(I::EngineClient, 126u)(I::EngineClient);
}

void CFeatures_Thirdperson::Run(IInput* pInput)
{
	//The key flips it on and off, and like every other hotkey it does nothing while the menu is open
	const bool bKeyDown = F::Menu.IsKeyDown(Vars::Thirdperson.m_nKey);

	if (bKeyDown && !m_bKeyDown)
		m_bToggled = !m_bToggled;

	m_bKeyDown = bKeyDown;

	C_TerrorPlayer* pLocal = nullptr;

	if (I::EngineClient->IsInGame())
	{
		if (IClientEntity* pEntity = I::EntityList->GetClientEntity(I::EngineClient->GetLocalPlayer()))
			pLocal = pEntity->As<C_TerrorPlayer*>();
	}

	if (!pLocal || !ShouldRun(pLocal))
	{
		if (m_bForced)
		{
			pInput->CAM_ToFirstPerson();
			m_bForced = false;
		}

		return;
	}

	Vector vAngles = { };
	I::EngineClient->GetViewAngles(vAngles);

	//The game's own view code (ClientModeShared::OverrideView) moves the camera back by this, and draws our player
	const int nSlot = GetSplitScreenSlot();
	pInput->CameraInThirdPerson(nSlot) = true;
	pInput->CameraOffset(nSlot) = { vAngles.x, vAngles.y, GetDistance(pLocal, vAngles) };

	m_bForced = true;
}

bool CFeatures_Thirdperson::ShouldRun(C_TerrorPlayer* pLocal) const
{
	if (!Vars::Thirdperson.m_bEnabled)
		return false;

	//Without a key it's always on
	if (Vars::Thirdperson.m_nKey && !m_bToggled)
		return false;

	//Spectating has cameras of its own
	return (pLocal->IsAlive() && pLocal->m_iObserverMode() == 0);
}

float CFeatures_Thirdperson::GetDistance(C_TerrorPlayer* pLocal, const Vector& vAngles) const
{
	//Big enough that the edge of the view doesn't poke into the wall either
	static const Vector vHull = { 14.0f, 14.0f, 14.0f };

	const float flDistance = static_cast<float>(Vars::Thirdperson.m_nDistance);
	const Vector vEye = pLocal->GetAbsOrigin() + pLocal->m_vecViewOffset();

	Vector vForward = { };
	U::Math.AngleVectors(vAngles, &vForward);

	//The camera stops in front of walls instead of going through them. Players and infected don't push it.
	Ray_t Ray;
	Ray.Init(vEye, vEye - (vForward * flDistance), vHull * -1.0f, vHull);

	CTraceFilterWorldAndPropsOnly Filter;
	trace_t Trace = { };
	I::EngineTrace->TraceRay(Ray, MASK_SOLID_BRUSHONLY, &Filter, &Trace);

	return (flDistance * Trace.fraction);
}