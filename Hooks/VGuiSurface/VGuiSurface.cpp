#include "VGuiSurface.h"

#include "../../Features/Vars.h"
#include "../../Features/Menu/Menu.h"

using namespace Hooks;

void __fastcall VGuiSurface::LockCursor::Detour(void* ecx, void* edx)
{
	//The game locks the cursor every frame, keep it free while the menu needs it.
	//A visible cursor is also what stops the game from turning mouse movement into looking around.
	if (F::Menu.IsOpen())
	{
		constexpr HCursor dc_arrow = 2;

		I::MatSystemSurface->UnlockCursor();
		I::MatSystemSurface->SetCursor(dc_arrow);
		return;
	}

	Table.Original<FN>(Index)(ecx, edx);
}

void VGuiSurface::Init()
{
	//The surface the game draws with and asks about the cursor. vgui2.dll has one of its own the game never uses.
	XASSERT(Table.Init(I::MatSystemSurface) == false);
	XASSERT(Table.Hook(&LockCursor::Detour, LockCursor::Index) == false);
}