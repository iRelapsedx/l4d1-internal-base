#include "ModelRenderSystem.h"

#include "../../Features/Chams/Chams.h"

using namespace Hooks;

void __fastcall ModelRenderSystem::DrawModels::Detour(void* ecx, void* edx, ModelRenderSystemData_t* pEntities, int nCount, int renderMode)
{
	/*
		Here you can build your own renderlist of the pEntities argument and filter out entities you dont want to render,
		or ones that you have already rendered yourself and want to prevent the game from rendering them a second time.
	*/

	std::vector<ModelRenderSystemData_t> vecEntities;
	vecEntities.reserve(nCount);

	for (int n = 0; n < nCount; n++)
	{
		IClientRenderable* pRenderable = pEntities[n].m_pRenderable;
		IClientUnknown* pUnknown = pRenderable ? pRenderable->GetIClientUnknown() : nullptr;

		if (!pUnknown || !F::Chams.IsHidden(pUnknown->GetIClientEntity()))
			vecEntities.push_back(pEntities[n]);
	}

	const int nVisible = static_cast<int>(vecEntities.size());

	if (nVisible == nCount)
		Func.Original<FN>()(ecx, edx, pEntities, nCount, renderMode);
	else if (nVisible > 0)
		Func.Original<FN>()(ecx, edx, vecEntities.data(), nVisible, renderMode);
}

void ModelRenderSystem::Init()
{
	//DrawModels
	{
		using namespace DrawModels;

		const FN pfDrawModels = reinterpret_cast<FN>(U::Offsets.m_dwDrawModels);
		XASSERT(pfDrawModels == nullptr);

		if (pfDrawModels)
			XASSERT(Func.Init(pfDrawModels, &Detour) == false);
	}
}