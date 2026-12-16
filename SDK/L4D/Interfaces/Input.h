#pragma once

#include "EngineClient.h"

//CInput from client.dll, only the camera parts thirdperson needs. The slots and offsets were checked against the game's client.dll.
class IInput
{
public:
	//Slot 26, runs every frame and puts the camera back in first person when thirdperson isn't allowed
	inline void CAM_Think() {
		U::VFunc.Get<void(__thiscall*)(IInput*)>(this, 26u)(this);
	}

	//Slot 30
	inline void CAM_ToFirstPerson() {
		U::VFunc.Get<void(__thiscall*)(IInput*)>(this, 30u)(this);
	}

	//Every split screen player has their own camera
	inline bool& CameraInThirdPerson(const int nSlot) {
		return *reinterpret_cast<bool*>(GetPerUser(nSlot) + 0x6D);
	}

	//Pitch, yaw and distance
	inline Vector& CameraOffset(const int nSlot) {
		return *reinterpret_cast<Vector*>(GetPerUser(nSlot) + 0x70);
	}

private:
	inline uintptr_t GetPerUser(const int nSlot) {
		return (reinterpret_cast<uintptr_t>(this) + 0x2C + (nSlot * 0xB8));
	}
};

namespace I { inline IInput* Input = nullptr; }