#include "ModelRender.h"

#include "../../Features/Chams/Chams.h"
#include "../../Features/Glow/Glow.h"

using namespace Hooks;

void __fastcall ModelRender::ForcedMaterialOverride::Detour(void* ecx, void* edx, IMaterial* newMaterial, OverrideType_t nOverrideType)
{
	if (F::Chams.IsBlocked(newMaterial) || F::Glow.IsBlocked(newMaterial))
		return;

	Table.Original<FN>(Index)(ecx, edx, newMaterial, nOverrideType);
}

void __fastcall ModelRender::DrawModelExecute::Detour(void* ecx, void* edx, const DrawModelState_t& state, const ModelRenderInfo_t& pInfo, matrix3x4_t* pCustomBoneToWorld)
{
	if (!F::Glow.IsDrawing() && pInfo.entity_index > 0 && F::Chams.IsHidden(I::EntityList->GetClientEntity(pInfo.entity_index)))
		return;

	Table.Original<FN>(Index)(ecx, edx, state, pInfo, pCustomBoneToWorld);
}

void ModelRender::Init()
{
	XASSERT(Table.Init(I::ModelRender) == false);
	XASSERT(Table.Hook(&ForcedMaterialOverride::Detour, ForcedMaterialOverride::Index) == false);
	XASSERT(Table.Hook(&DrawModelExecute::Detour, DrawModelExecute::Index) == false);
}