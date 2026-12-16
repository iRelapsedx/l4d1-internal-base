#include "EngineVGui.h"

#include "../../Features/ESP/ESP.h"
#include "../../Features/Info/Info.h"
#include "../../Features/Radar/Radar.h"
#include "../../Features/Menu/Menu.h"

using namespace Hooks;

void __fastcall EngineVGui::Paint::Detour(void* ecx, void* edx, int mode)
{
	Table.Original<FN>(Index)(ecx, edx, mode);

	if (mode & PaintMode_t::PAINT_UIPANELS)
	{
		if (!G::Draw.m_nScreenW)
			G::Draw.m_nScreenW = I::BaseClient->GetScreenWidth();

		if (!G::Draw.m_nScreenH)
			G::Draw.m_nScreenH = I::BaseClient->GetScreenHeight();

		I::MatSystemSurface->StartDrawing();
		{
			F::Menu.RenderDim();
			F::ESP.Render();
			F::Radar.Render();
			F::Menu.RenderWindows();

			G::Draw.String(EFonts::DEBUG, 5, 5, { 204, 204, 204, 255 }, TXT_DEFAULT, L"[Nitrogen] - iRelapsedx (github.com)");
			F::Info.Render();

			F::Menu.Render();
		}
		I::MatSystemSurface->FinishDrawing();
	}
}

void EngineVGui::Init()
{
	XASSERT(Table.Init(I::EngineVGui) == false);
	XASSERT(Table.Hook(&Paint::Detour, Paint::Index) == false);
}