#pragma once

#include "../../SDK/SDK.h"
#include "../../SDK/L4D/Entities/C_Infected.h"

class CFeatures_ESP
{
public:
	void Render();

private:
	void RenderPlayer(C_TerrorPlayer* pLocal, C_TerrorPlayer* pPlayer, const int nIndex);
	void RenderCommon(C_TerrorPlayer* pLocal, C_Infected* pInfected, const char* const szName);
	void RenderSpecial(C_TerrorPlayer* pLocal, C_TerrorPlayer* pSpecial, const char* const szName);
	void RenderWitch(C_TerrorPlayer* pLocal, C_Witch* pWitch, const char* const szName);
	void RenderItem(C_BaseEntity* pItem, const int nMode, const wchar_t* const szName, const Color& clr);

	bool ShouldDrawItem(const int nID);

	void DrawLinesAndBox(C_BaseEntity* pBaseEntity, const int x, const int y, const int w, const int h, const int nLines, const int nBox, const Color& clr);
	void DrawHealth(const int x, const int y, const int w, const int h, const int nMode, const int nHealth, const int nMaxHealth, int& nTextY);
	void DrawName(const int x, const int y, const int w, const Color& clr, const char* const szName);
	void DrawCondition(const int x, int& y, const wchar_t* const szName);
	void DrawArrow(const Vector& vFrom, const Vector& vTo, const Color& clr);
	void DrawBox2D(const int x, const int y, const int w, const int h, const Color& clr);
	void DrawBox3D(C_BaseEntity* pBaseEntity, const Color& clr);
	void DrawEdges(const Vector* vCorners, const Color& clr);
	void DrawHealthBar(const int x, const int y, const int h, const int nHealth, const int nMaxHealth);
	void DrawLineTo(const Vector& vOrigin, const int nFrom, const Color& clr);
	bool GetBounds(C_BaseEntity* pBaseEntity, int& x, int& y, int& w, int& h);
};

namespace F { inline CFeatures_ESP ESP; }