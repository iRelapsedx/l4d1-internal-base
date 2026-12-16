#pragma once

#include "../../SDK/SDK.h"

//What the designs' keybind and spectator windows list
class CFeatures_Indicators
{
public:
	struct Keybind_t {
		const char* m_szName;
		int m_nKey;
		bool m_bActive; //Held down, or toggled on
	};

	//Every enabled feature that has a key
	std::vector<Keybind_t> GetKeybinds() const;

	//The players watching the local player, first or third person
	std::vector<std::string> GetSpectators() const;
};

namespace F { inline CFeatures_Indicators Indicators; }