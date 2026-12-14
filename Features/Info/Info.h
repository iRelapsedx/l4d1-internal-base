#pragma once

#include "../../SDK/SDK.h"

class CFeatures_Info
{
public:
	//Called every frame from EngineVGui::Paint
	void Render();

private:
	//Each one goes below the last one
	void Line(const char* const szFormat, ...);

private:
	int m_nY = 0;
};

namespace F { inline CFeatures_Info Info; }
