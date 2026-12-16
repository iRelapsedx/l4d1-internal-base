#include "Input.h"

#include "../../Features/Thirdperson/Thirdperson.h"

using namespace Hooks;

void __fastcall Input::CAM_Think::Detour(IInput* pThis, void* edx)
{
	Func.Original<FN>()(pThis, edx);

	F::Thirdperson.Run(pThis);
}

void Input::Init()
{
	//Only thirdperson needs this, so if the game changed it just stays off instead of stopping the game with a message box
	if (!I::Input)
		return;

	//CAM_Think
	{
		using namespace CAM_Think;

		Func.Init(reinterpret_cast<void*>(U::VFunc.Get<FN>(I::Input, 26u)), &Detour);
	}
}