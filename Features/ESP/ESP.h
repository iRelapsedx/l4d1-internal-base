#pragma once

#include "../../SDK/SDK.h"

class CFeatures_ESP
{
public:
	void Render();

private:
	bool ShouldDrawItem(const int nID);

	void DrawBox2D(const int x, const int y, const int w, const int h, const Color& clr);
	void DrawBox3D(C_BaseEntity* pBaseEntity, const Color& clr);
	void DrawEdges(const Vector* vCorners, const Color& clr);
	void DrawHealthBar(const int x, const int y, const int h, const int nHealth, const int nMaxHealth);
	void DrawLineTo(const Vector& vOrigin, const int nFrom, const Color& clr);
	bool GetBounds(C_BaseEntity* pBaseEntity, int& x, int& y, int& w, int& h);
};

namespace F { inline CFeatures_ESP ESP; }