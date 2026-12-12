#include "VGuiSurface.h"

#include "../../Features/Vars.h"
#include "../../Features/Menu/Menu.h"

using namespace Hooks;

void __fastcall VGuiSurface::LockCursor::Detour(void* ecx, void* edx)
{
	//The game locks the cursor every frame, keep it free while the menu needs it
	if (F::Menu.IsOpen())
	{
		constexpr HCursor dc_arrow = 2;

		I::VGuiSurface->UnlockCursor();
		I::VGuiSurface->SetCursor(dc_arrow);
		return;
	}

	Table.Original<FN>(Index)(ecx, edx);
}

void VGuiSurface::Init()
{
	XASSERT(Table.Init(I::VGuiSurface) == false);
	XASSERT(Table.Hook(&LockCursor::Detour, LockCursor::Index) == false);
}