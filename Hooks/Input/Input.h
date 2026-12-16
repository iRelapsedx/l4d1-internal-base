#pragma once

#include "../../SDK/SDK.h"

namespace Hooks
{
	namespace Input
	{
		namespace CAM_Think
		{
			inline Hook::CFunction Func;
			using FN = void(__fastcall*)(IInput*, void*);

			void __fastcall Detour(IInput* pThis, void* edx);
		}

		void Init();
	}
}