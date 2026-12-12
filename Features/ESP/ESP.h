#pragma once

#include "../../SDK/SDK.h"

class CFeatures_ESP
{
public:
	void Render();

private:
	bool ShouldDrawItem(const int nID);
	bool GetBounds(C_BaseEntity* pBaseEntity, int& x, int& y, int& w, int& h);
};

namespace F { inline CFeatures_ESP ESP; }