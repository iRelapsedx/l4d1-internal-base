#include "Menu.h"

#include "MenuIcons.h"
#include "../Config/Config.h"
#include "../Glow/Glow.h"
#include "../Indicators/Indicators.h"
#include "../Radar/Radar.h"
#include "../Vars.h"
#include "../../SDK/Avatars/Avatars.h"

#include <algorithm>

namespace Layout
{
	constexpr int SidebarW = 176;
	constexpr int ContentW = 485;
	constexpr int Gap = 9;
	constexpr int TotalW = SidebarW + Gap + ContentW;
	constexpr int TotalH = 582; //Fits the sidebar with Visuals, the biggest dropdown, open
	constexpr int HeaderH = 42;

	constexpr int NavRowH = 39;
	constexpr int NavPageH = 24;

	constexpr int GroupW = 222;
	constexpr int GroupHeaderH = 33;
	constexpr int GroupPad = 13;
	constexpr int GroupMargin = 15;

	constexpr int RowH = 32;    //Checkbox, colorpicker and binder
	constexpr int ComboH = 69;
	constexpr int SliderH = 50;
	constexpr int ButtonH = 42;
	constexpr int LabelH = 24;

	constexpr int ComboItemH = 26;

	constexpr int PickerCell = 4;
	constexpr int PickerW = 160;
	constexpr int PickerH = 100;
	constexpr int PickerHueH = 12;
	constexpr int PickerPad = 8;
}

//Worked out from the theme settings at the start of every frame (UpdateTheme). These are the defaults.
namespace Theme
{
	static Color Accent      = { 220, 104, 48, 255 };
	static Color Panel       = { 20, 20, 20, 250 };
	static Color Background  = { 16, 16, 16, 250 };
	static Color Group       = { 20, 20, 20, 255 };
	static Color GroupHeader = { 26, 26, 26, 255 };
	static Color Line        = { 43, 43, 43, 255 };
	static Color Separator   = { 28, 28, 28, 255 };
	static Color Control     = { 26, 26, 26, 255 };
	static Color ControlHot  = { 34, 34, 34, 255 };
	static Color Input       = { 14, 14, 14, 255 };
	static Color InputBorder = { 32, 32, 32, 255 };
	static Color Text        = { 240, 240, 240, 255 };
	static Color TextHot     = { 170, 170, 170, 255 };
	static Color TextMuted   = { 106, 106, 106, 255 };
	static int Rounding      = 2;

	static const Color Error = { 230, 80, 80, 255 };
}

struct Preset_t {
	Color m_clrAccent, m_clrBackground, m_clrText;
};

//The tinted backgrounds tint every panel, since those are worked out from it
static const Preset_t g_Presets[] = {
	{ { 220, 104, 48, 255 }, { 16, 16, 16, 255 }, { 240, 240, 240, 255 } }, //Nitrogen orange
	{ { 64, 140, 232, 255 }, { 13, 16, 22, 255 }, { 234, 239, 248, 255 } }, //Blue
	{ { 152, 104, 232, 255 }, { 17, 14, 23, 255 }, { 241, 237, 249, 255 } }, //Purple
	{ { 222, 62, 62, 255 }, { 22, 14, 14, 255 }, { 248, 237, 237, 255 } }    //Red
};

//The other designs keep their own colors. The Nitrogen settings only change the Nitrogen design.
struct Palette_t {
	Color m_clrAccent, m_clrPanel, m_clrBackground, m_clrGroup, m_clrGroupHeader, m_clrLine, m_clrSeparator;
	Color m_clrControl, m_clrControlHot, m_clrInput, m_clrInputBorder, m_clrText, m_clrTextHot, m_clrTextMuted;
	int m_nRounding;
};

//Flat greys, thin slate blue lines, square corners
static const Palette_t g_Monolith = {
	{ 89, 113, 162, 255 }, { 33, 33, 33, 255 }, { 25, 25, 25, 255 }, { 29, 29, 29, 255 }, { 33, 33, 33, 255 }, { 52, 52, 52, 255 }, { 38, 38, 38, 255 },
	{ 37, 37, 37, 255 }, { 45, 45, 45, 255 }, { 21, 21, 21, 255 }, { 46, 46, 46, 255 }, { 215, 215, 215, 255 }, { 165, 165, 165, 255 }, { 112, 112, 112, 255 },
	0
};

//Near black with a bright blue
static const Palette_t g_Ev0m = {
	{ 24, 141, 252, 255 }, { 34, 36, 35, 255 }, { 16, 16, 16, 255 }, { 18, 18, 18, 255 }, { 27, 28, 30, 255 }, { 44, 44, 46, 255 }, { 30, 30, 30, 255 },
	{ 24, 24, 26, 255 }, { 32, 32, 34, 255 }, { 22, 22, 22, 255 }, { 36, 36, 38, 255 }, { 228, 228, 228, 255 }, { 145, 145, 145, 255 }, { 96, 96, 96, 255 },
	3
};

//Dark greys with dusty pink lines
static const Palette_t g_Primordial = {
	{ 193, 154, 164, 255 }, { 41, 41, 41, 255 }, { 29, 29, 29, 255 }, { 34, 34, 34, 255 }, { 41, 41, 41, 255 }, { 56, 56, 56, 255 }, { 23, 23, 23, 255 },
	{ 41, 41, 41, 255 }, { 48, 48, 48, 255 }, { 29, 29, 29, 255 }, { 41, 41, 41, 255 }, { 202, 202, 202, 255 }, { 165, 165, 165, 255 }, { 127, 127, 127, 255 },
	4
};

//Blue-black with a soft purple
static const Palette_t g_Pandora = {
	{ 140, 131, 214, 255 }, { 28, 30, 36, 255 }, { 21, 20, 27, 255 }, { 28, 30, 36, 255 }, { 28, 30, 36, 255 }, { 38, 37, 43, 255 }, { 33, 32, 39, 255 },
	{ 21, 20, 27, 255 }, { 33, 32, 39, 255 }, { 21, 20, 27, 255 }, { 38, 37, 43, 255 }, { 255, 255, 255, 255 }, { 170, 170, 175, 255 }, { 92, 91, 96, 255 },
	3
};

//Green-black greys with a muted purple
static const Palette_t g_Gila = {
	{ 108, 109, 163, 255 }, { 12, 15, 14, 255 }, { 15, 15, 15, 255 }, { 18, 21, 20, 255 }, { 18, 21, 20, 255 }, { 26, 29, 28, 255 }, { 26, 29, 28, 255 },
	{ 15, 17, 16, 255 }, { 22, 25, 24, 255 }, { 15, 16, 15, 255 }, { 26, 29, 28, 255 }, { 255, 255, 255, 255 }, { 196, 199, 201, 255 }, { 132, 136, 139, 255 },
	3
};

//Gila's group titles and slider numbers
static const Color g_clrGilaDim = { 78, 78, 78, 255 };

//Nearly black with a bright blue
static const Palette_t g_Neverlose = {
	{ 77, 125, 255, 255 }, { 6, 8, 9, 255 }, { 2, 2, 2, 255 }, { 5, 9, 16, 255 }, { 5, 9, 16, 255 }, { 13, 17, 23, 255 }, { 15, 19, 25, 255 },
	{ 8, 9, 15, 255 }, { 12, 14, 22, 255 }, { 6, 10, 18, 255 }, { 14, 18, 25, 255 }, { 255, 255, 255, 255 }, { 205, 208, 216, 255 }, { 130, 133, 143, 255 },
	4
};

//Soft greys with a dusty mauve
static const Palette_t g_Holia = {
	{ 174, 139, 148, 255 }, { 32, 32, 32, 255 }, { 26, 26, 26, 255 }, { 32, 32, 32, 255 }, { 32, 32, 32, 255 }, { 50, 50, 50, 255 }, { 41, 41, 41, 255 },
	{ 41, 41, 41, 255 }, { 50, 50, 50, 255 }, { 32, 32, 32, 255 }, { 50, 50, 50, 255 }, { 255, 255, 255, 255 }, { 200, 200, 200, 255 }, { 105, 105, 105, 255 },
	6
};

//Blue-greys with a bright blue
static const Palette_t g_Cobalt = {
	{ 71, 139, 255, 255 }, { 20, 20, 25, 255 }, { 20, 20, 22, 255 }, { 26, 27, 29, 255 }, { 26, 27, 29, 255 }, { 45, 45, 51, 255 }, { 43, 46, 50, 255 },
	{ 38, 69, 116, 255 }, { 46, 82, 138, 255 }, { 33, 34, 35, 255 }, { 40, 41, 45, 255 }, { 255, 255, 255, 255 }, { 175, 175, 180, 255 }, { 113, 113, 117, 255 },
	4
};

//Cobalt's headings and group titles
static const Color g_clrCobaltHeading = { 125, 125, 126, 255 };

//Blue-black with a lilac
static const Palette_t g_Synthetic = {
	{ 142, 132, 255, 255 }, { 16, 15, 21, 255 }, { 14, 13, 19, 255 }, { 16, 16, 22, 255 }, { 16, 16, 22, 255 }, { 19, 18, 26, 255 }, { 25, 25, 31, 255 },
	{ 23, 23, 31, 255 }, { 31, 31, 41, 255 }, { 23, 23, 31, 255 }, { 41, 41, 53, 255 }, { 255, 255, 255, 255 }, { 170, 170, 186, 255 }, { 60, 60, 75, 255 },
	6
};

//Synthetic's sections sit in hexagons beside its window, the menu is only those two
namespace SyntheticLayout
{
	constexpr int HexR = 34; //From the middle to a point
	constexpr int HexW = 59; //From side to side
	constexpr int HexStepX = 66;
	constexpr int HexStepY = 57;
	constexpr int HexPerRow = 3; //Every other row has one less, set in between
	constexpr int ClusterW = (HexStepX * (HexPerRow - 1)) + HexW;
	constexpr int WindowX = ClusterW + 16;
	constexpr int WindowW = 680;

	inline int ClusterH(const int nSections)
	{
		int nRows = 0;

		for (int nLeft = nSections; nLeft > 0; nRows++)
			nLeft -= (nRows % 2) ? (HexPerRow - 1) : HexPerRow;

		return (nRows > 0) ? (((nRows - 1) * HexStepY) + (HexR * 2)) : 0;
	}
}

//Black with a hot pink
static const Palette_t g_Sakura = {
	{ 210, 100, 185, 255 }, { 8, 8, 8, 255 }, { 8, 8, 8, 255 }, { 8, 8, 8, 255 }, { 11, 11, 11, 255 }, { 27, 27, 27, 255 }, { 19, 19, 19, 255 },
	{ 21, 21, 21, 255 }, { 28, 28, 28, 255 }, { 30, 30, 30, 255 }, { 6, 6, 6, 255 }, { 120, 120, 120, 255 }, { 165, 165, 165, 255 }, { 100, 100, 100, 255 },
	2
};

//Null for the Nitrogen design, whose colors come from its settings
static const Palette_t* GetPalette(const int nDesign)
{
	switch (nDesign)
	{
		case Vars::DESIGN_MONOLITH: return &g_Monolith;
		case Vars::DESIGN_EV0M: return &g_Ev0m;
		case Vars::DESIGN_PRIMORDIAL: return &g_Primordial;
		case Vars::DESIGN_PANDORA: return &g_Pandora;
		case Vars::DESIGN_GILA: return &g_Gila;
		case Vars::DESIGN_NEVERLOSE: return &g_Neverlose;
		case Vars::DESIGN_HOLIA: return &g_Holia;
		case Vars::DESIGN_COBALT: return &g_Cobalt;
		case Vars::DESIGN_SYNTHETIC: return &g_Synthetic;
		case Vars::DESIGN_SAKURA: return &g_Sakura;
		default: return nullptr;
	}
}

//Points up and down, the corners rounded off, x and y its middle
static void Hexagon(const int x, const int y, const int nRadius, const Color& clr)
{
	constexpr int nSteps = 3; //Points on each corner
	constexpr float flRound = 4.0f;
	constexpr float flPi = 3.14159265f;

	//Each corner's curve is drawn around a point this far from the middle
	const float flInset = static_cast<float>(nRadius) - (flRound / 0.8660254f);
	Vector2D vecPoints[6 * nSteps];

	for (int nCorner = 0; nCorner < 6; nCorner++)
	{
		const float flAngle = ((flPi / 3.0f) * static_cast<float>(nCorner)) - (flPi / 2.0f);
		const float flMidX = static_cast<float>(x) + (flInset * ::cosf(flAngle));
		const float flMidY = static_cast<float>(y) + (flInset * ::sinf(flAngle));

		for (int nStep = 0; nStep < nSteps; nStep++)
		{
			const float flArc = flAngle - (flPi / 6.0f) + (((flPi / 3.0f) * static_cast<float>(nStep)) / static_cast<float>(nSteps - 1));

			vecPoints[(nCorner * nSteps) + nStep] = Vector2D(flMidX + (flRound * ::cosf(flArc)), flMidY + (flRound * ::sinf(flArc)));
		}
	}

	G::Draw.Polygon(vecPoints, 6 * nSteps, clr);
}

//hue, saturation and value are all 0 - 1
static Color HSVToColor(const float h, const float s, const float v)
{
	const float flSector = (h - ::floorf(h)) * 6.0f;
	const int nSector = static_cast<int>(flSector);
	const float f = flSector - static_cast<float>(nSector);

	const int nV = static_cast<int>(v * 255.0f + 0.5f);
	const int nP = static_cast<int>(v * (1.0f - s) * 255.0f + 0.5f);
	const int nQ = static_cast<int>(v * (1.0f - s * f) * 255.0f + 0.5f);
	const int nT = static_cast<int>(v * (1.0f - s * (1.0f - f)) * 255.0f + 0.5f);

	switch (nSector)
	{
		case 0:  return { nV, nT, nP, 255 };
		case 1:  return { nQ, nV, nP, 255 };
		case 2:  return { nP, nV, nT, 255 };
		case 3:  return { nP, nQ, nV, 255 };
		case 4:  return { nT, nP, nV, 255 };
		default: return { nV, nP, nQ, 255 };
	}
}

//Lighter for dark backgrounds, darker for light ones
static Color Shade(const Color& clrBase, const int nAmount, const int nAlpha)
{
	const bool bLight = (((clrBase.r() * 299) + (clrBase.g() * 587) + (clrBase.b() * 114)) / 1000) > 140;
	const int n = bLight ? -nAmount : nAmount;

	return { U::Math.Clamp(clrBase.r() + n, 0, 255), U::Math.Clamp(clrBase.g() + n, 0, 255), U::Math.Clamp(clrBase.b() + n, 0, 255), nAlpha };
}

//nNum / nDen of the way from a to b
static Color Mix(const Color& a, const Color& b, const int nNum, const int nDen)
{
	return { a.r() + (((b.r() - a.r()) * nNum) / nDen), a.g() + (((b.g() - a.g()) * nNum) / nDen), a.b() + (((b.b() - a.b()) * nNum) / nDen), a.a() };
}

//Where each item of a row starts: even gaps between nMinGap and nMaxGap, the row left aligned at x or centered in w
static std::vector<int> SpreadRow(const std::vector<int>& vecWidths, const int x, const int w, const int nMinGap, const int nMaxGap, const bool bCenter)
{
	const int nCount = static_cast<int>(vecWidths.size());
	int nTotal = 0;

	for (const int nWidth : vecWidths)
		nTotal += nWidth;

	const int nGap = (nCount > 1) ? U::Math.Clamp((w - nTotal) / (nCount - 1), nMinGap, nMaxGap) : 0;
	int nX = bCenter ? (x + ((w - (nTotal + (nGap * (nCount - 1)))) / 2)) : x;

	std::vector<int> vecX;

	for (const int nWidth : vecWidths)
	{
		vecX.push_back(nX);
		nX += nWidth + nGap;
	}

	return vecX;
}

static std::string ToUpper(std::string str)
{
	for (char& c : str)
		c = static_cast<char>(::toupper(static_cast<unsigned char>(c)));

	return str;
}

static int TextWidth(const EFonts& font, const char* szText)
{
	int w = 0, h = 0;
	G::Draw.GetTextSize(font, szText, w, h);
	return w;
}

//Cut short with dots when it's wider than nMaxW
static std::wstring FitText(const EFonts& font, const std::wstring& str, const int nMaxW)
{
	auto Width = [&font](const std::wstring& strText)
	{
		int w = 0, h = 0;
		G::Draw.GetTextSize(font, strText.c_str(), w, h);
		return w;
	};

	if (Width(str) <= nMaxW)
		return str;

	std::wstring strCut = str;

	while (!strCut.empty() && Width(strCut + L"...") > nMaxW)
	{
		strCut.pop_back();

		//Never half of a character that takes two
		if (!strCut.empty() && strCut.back() >= 0xD800 && strCut.back() <= 0xDBFF)
			strCut.pop_back();
	}

	return strCut + L"...";
}

static void ColorToHSV(const Color& clr, float& h, float& s, float& v)
{
	const float r = (clr.r() / 255.0f), g = (clr.g() / 255.0f), b = (clr.b() / 255.0f);
	const float flMax = U::Math.Max(r, U::Math.Max(g, b));
	const float flDelta = flMax - U::Math.Min(r, U::Math.Min(g, b));

	h = 0.0f;
	s = (flMax > 0.0f) ? (flDelta / flMax) : 0.0f;
	v = flMax;

	if (flDelta <= 0.0f)
		return;

	if (flMax == r)
		h = (g - b) / flDelta;
	else if (flMax == g)
		h = 2.0f + (b - r) / flDelta;
	else
		h = 4.0f + (r - g) / flDelta;

	h /= 6.0f;

	if (h < 0.0f)
		h += 1.0f;
}

const std::vector<CFeatures_Menu::Section_t>& CFeatures_Menu::GetSections() const
{
	static const std::vector<Section_t> vecSections = {
		{ "Combat", MenuIcons::Skull, "Aimbot", {
			{ "Aimbot", &CFeatures_Menu::PageAimbot },
			{ "Targets", &CFeatures_Menu::PageTargets },
			{ "Accuracy", &CFeatures_Menu::PageAccuracy },
			{ "Triggerbot", &CFeatures_Menu::PageTriggerbot },
			{ "Auto shove", &CFeatures_Menu::PageAutoShove }
		} },
		{ "Visuals", MenuIcons::Eye, "Visuals", {
			{ "Players", &CFeatures_Menu::PagePlayers },
			{ "Infected", &CFeatures_Menu::PageInfected },
			{ "Witches", &CFeatures_Menu::PageWitches },
			{ "Items", &CFeatures_Menu::PageItems },
			{ "General", &CFeatures_Menu::PageESP },
			{ "View", &CFeatures_Menu::PageView }
		} },
		{ "Chams", MenuIcons::Figure, "Visuals", {
			{ "General", &CFeatures_Menu::PageChams },
			{ "Infected", &CFeatures_Menu::PageChamsInfected },
			{ "Witches", &CFeatures_Menu::PageChamsWitches }
		} },
		{ "Glow", MenuIcons::Sun, "Visuals", {
			{ "General", &CFeatures_Menu::PageGlow },
			{ "Infected", &CFeatures_Menu::PageGlowInfected },
			{ "Items", &CFeatures_Menu::PageGlowItems }
		} },
		{ "Radar", MenuIcons::Radar, "Visuals", {
			{ "General", &CFeatures_Menu::PageRadar },
			{ "Infected", &CFeatures_Menu::PageRadarInfected }
		} },
		{ "Movement", MenuIcons::Bolt, "Misc", {
			{ "Movement", &CFeatures_Menu::PageMovement }
		} },
		{ "Settings", MenuIcons::Gear, "Misc", {
			{ "General", &CFeatures_Menu::PageSettings },
			{ "Configs", &CFeatures_Menu::PageConfigs }
		} },
		{ "Themes", MenuIcons::Palette, "Misc", {
			{ "Themes", &CFeatures_Menu::PageThemes }
		} },
		{ "Credits", MenuIcons::Heart, "Misc", {
			{ "Credits", &CFeatures_Menu::PageCredits }
		} }
	};

	//The Credits section is the Nitrogen design's own
	static const std::vector<Section_t> vecWithoutCredits = []()
	{
		std::vector<Section_t> vecResult;

		for (const Section_t& Section : vecSections)
		{
			if (Section.m_vecPages.front().m_pfDraw != &CFeatures_Menu::PageCredits)
				vecResult.push_back(Section);
		}

		return vecResult;
	}();

	return (GetDesign() == Vars::DESIGN_NITROGEN) ? vecSections : vecWithoutCredits;
}

#pragma region Pages

static const char* const szHealth[] = { "Off", "Text", "Bar", "Text & bar" };
static const char* const szBox[] = { "Off", "2D", "3D" };
static const char* const szLines[] = { "Off", "Bottom", "Top", "Center" };
static const char* const szRadar[] = { "Square", "Circle" };
static const char* const szItems[] = { "Off", "Name", "Name + 2D box", "Name + 3D box" };

void CFeatures_Menu::PageAimbot()
{
	static const char* const szMethods[] = { "Plain", "Smooth", "Silent", "Perfect silent" };
	static const char* const szSorts[] = { "Closest to crosshair", "Smallest distance" };
	static const char* const szHitboxes[] = { "Head", "Chest" };

	BeginGroup("General", 0);
	Checkbox("Enabled", Vars::Aimbot.m_bEnabled);
	Binder("Hold key", Vars::Aimbot.m_nKey);
	Combobox("Method", Vars::Aimbot.m_nMethod, szMethods, 4);

	if (Vars::Aimbot.m_nMethod == Vars::METHOD_SMOOTH)
		Slider("Smoothing", Vars::Aimbot.m_nSmoothing, 1, 30);

	Combobox("Sort", Vars::Aimbot.m_nSort, szSorts, 2);

	//Distance doesn't care about the crosshair
	if (Vars::Aimbot.m_nSort == Vars::SORT_CROSSHAIR)
		Slider("FOV", Vars::Aimbot.m_nFOV, 1, 180);

	BeginGroup("Shooting", 1, Layout::RowH * 3);
	Checkbox("Auto shoot", Vars::Aimbot.m_bAutoShoot);
	Checkbox("Auto pistol", Vars::Aimbot.m_bAutoPistol);
	Checkbox("Auto wall", Vars::Aimbot.m_bAutoWall);

	BeginGroup("Hitbox", 1);
	Combobox("Aim at", Vars::Aimbot.m_nHitbox, szHitboxes, 2);
	Checkbox("Scan hitboxes", Vars::Aimbot.m_bScanHitboxes);
}

void CFeatures_Menu::PageTargets()
{
	BeginGroup("Players", 0, Layout::RowH * 2);
	Checkbox("Target", Vars::Aimbot.m_bPlayers);
	Checkbox("Ignore team", Vars::Aimbot.m_bIgnoreTeam);

	BeginGroup("Common infected", 0);
	Checkbox("Target", Vars::Aimbot.m_bCommons);
	Checkbox("Ignore near pipebomb", Vars::Aimbot.m_bIgnorePipebomb);
	Checkbox("Ignore on fire", Vars::Aimbot.m_bIgnoreBurning);

	BeginGroup("Special infected", 1, Layout::RowH * 2);
	Checkbox("Target", Vars::Aimbot.m_bSpecials);

	BeginGroup("Witches", 1);
	Checkbox("Target", Vars::Aimbot.m_bWitches);
	Checkbox("Ignore calm", Vars::Aimbot.m_bIgnoreCalm);
}

void CFeatures_Menu::PageAccuracy()
{
	BeginGroup("No-spread", 0);
	Checkbox("Enabled", Vars::NoSpread.m_bEnabled);
	Checkbox("Remove spread", Vars::NoSpread.m_bSpread);
	Checkbox("Remove recoil", Vars::NoSpread.m_bPunch);

	BeginGroup("Animations", 1);
	Checkbox("Disable interpolation", Vars::NoSpread.m_bNoInterp);
}

void CFeatures_Menu::PageTriggerbot()
{
	BeginGroup("General", 0);
	Checkbox("Enabled", Vars::Triggerbot.m_bEnabled);
	Binder("Hold key", Vars::Triggerbot.m_nKey);
	Slider("Delay in ms", Vars::Triggerbot.m_nDelay, 0, 500);
	Checkbox("Head only", Vars::Triggerbot.m_bHeadOnly);

	BeginGroup("Targets", 1);
	Checkbox("Common infected", Vars::Triggerbot.m_bCommons);
	Checkbox("Special infected", Vars::Triggerbot.m_bSpecials);
	Checkbox("Witches", Vars::Triggerbot.m_bWitches);
	Checkbox("Ignore calm witches", Vars::Triggerbot.m_bIgnoreCalm);
}

void CFeatures_Menu::PageAutoShove()
{
	BeginGroup("General", 0);
	Checkbox("Enabled", Vars::AutoShove.m_bEnabled);
	Slider("Range", Vars::AutoShove.m_nRange, 30, 100);

	BeginGroup("Targets", 1);
	Checkbox("Common infected", Vars::AutoShove.m_bCommons);
	Checkbox("Special infected", Vars::AutoShove.m_bSpecials);
}

void CFeatures_Menu::PageMovement()
{
	BeginGroup("In the air", 0);
	Checkbox("Bunnyhop", Vars::Movement.m_bBunnyhop);
	Checkbox("Auto strafe", Vars::Movement.m_bAutoStrafe);
	Checkbox("Anti fall damage", Vars::Movement.m_bAntiFallDamage);

	BeginGroup("Speed", 1);
	Checkbox("Enabled", Vars::Speed.m_bEnabled);
	Binder("Hold key", Vars::Speed.m_nKey);
	Slider("Extra moves", Vars::Speed.m_nExtraMoves, 0, 13);
}

void CFeatures_Menu::PagePlayers()
{
	static const char* const szTeams[] = { "Everyone", "Survivors", "Infected" };

	BeginGroup("General", 0, (Layout::RowH * 2) + Layout::ComboH);
	Checkbox("Enabled", Vars::Players.m_bEnabled);
	Checkbox("Ignore team", Vars::Players.m_bIgnoreTeam);
	Combobox("Teams", Vars::Players.m_nTeams, szTeams, 3);

	BeginGroup("Colors", 0);
	Colorpicker("Name", Vars::Players.m_clrName);
	Colorpicker("Weapon", Vars::Players.m_clrWeapon);

	BeginGroup("Details", 1);
	Checkbox("Name", Vars::Players.m_bName);
	Checkbox("Weapon", Vars::Players.m_bWeapon);
	Checkbox("Conditions", Vars::Players.m_bConditions);
	Checkbox("Offscreen arrows", Vars::Players.m_bArrows);
	Combobox("Health", Vars::Players.m_nHealth, szHealth, 4);
	Combobox("Box", Vars::Players.m_nBox, szBox, 3);
	Combobox("Lines", Vars::Players.m_nLines, szLines, 4);
}

void CFeatures_Menu::PageInfected()
{
	BeginGroup("Common infected", 0);
	Checkbox("Enabled", Vars::Commons.m_bEnabled);
	Checkbox("Name", Vars::Commons.m_bName);
	Checkbox("Conditions", Vars::Commons.m_bConditions);
	Checkbox("Offscreen arrows", Vars::Commons.m_bArrows);
	Combobox("Box", Vars::Commons.m_nBox, szBox, 3);
	Combobox("Lines", Vars::Commons.m_nLines, szLines, 4);

	BeginGroup("Special infected", 1);
	Checkbox("Enabled", Vars::Specials.m_bEnabled);
	Checkbox("Name", Vars::Specials.m_bName);
	Checkbox("Offscreen arrows", Vars::Specials.m_bArrows);
	Combobox("Health", Vars::Specials.m_nHealth, szHealth, 4);
	Combobox("Box", Vars::Specials.m_nBox, szBox, 3);
	Combobox("Lines", Vars::Specials.m_nLines, szLines, 4);
}

void CFeatures_Menu::PageWitches()
{
	BeginGroup("General", 0);
	Checkbox("Enabled", Vars::Witches.m_bEnabled);
	Checkbox("Name", Vars::Witches.m_bName);
	Checkbox("Conditions", Vars::Witches.m_bConditions);

	BeginGroup("Details", 1);
	Checkbox("Offscreen arrows", Vars::Witches.m_bArrows);
	Combobox("Box", Vars::Witches.m_nBox, szBox, 3);
	Combobox("Lines", Vars::Witches.m_nLines, szLines, 4);
}

void CFeatures_Menu::PageChams()
{
	BeginGroup("Chams", 0);
	Checkbox("Enabled", Vars::Chams.m_bEnabled);
	Checkbox("Suppress lighting", Vars::Chams.m_bSuppressLighting);

	BeginGroup("Players", 1);
	ChamsGroup(Vars::Chams.m_Players);
	Checkbox("Active weapon", Vars::Chams.m_bActiveWeapon);
	Checkbox("Ignore team", Vars::Chams.m_bIgnoreTeam);
}

void CFeatures_Menu::PageChamsInfected()
{
	BeginGroup("Common infected", 0);
	ChamsGroup(Vars::Chams.m_Commons);

	BeginGroup("Special infected", 1);
	ChamsGroup(Vars::Chams.m_Specials);
}

void CFeatures_Menu::PageChamsWitches()
{
	BeginGroup("Witches", 0);
	ChamsGroup(Vars::Chams.m_Witches);
}

void CFeatures_Menu::PageGlow()
{
	static const char* const szStyles[] = { "Blur", "Outline", "Team Fortress 2" };
	static const char* const szColors[] = { "Team", "Health" };

	BeginGroup(F::Glow.IsReady() ? "Glow" : "Glow (unavailable)", 0);
	Checkbox("Enabled", Vars::Glow.m_bEnabled);
	Checkbox("Suppress lighting", Vars::Glow.m_bSuppressLighting);
	Combobox("Style", Vars::Glow.m_nStyle, szStyles, 3);
	Slider("Blur scale", Vars::Glow.m_nScale, 1, 50, true);

	BeginGroup("Players", 1);
	Checkbox("Enabled", Vars::Glow.m_Players.m_bEnabled);
	Checkbox("Active weapon", Vars::Glow.m_bActiveWeapon);
	Checkbox("Ignore team", Vars::Glow.m_bIgnoreTeam);
	Combobox("Color", Vars::Glow.m_nColor, szColors, 2);
	Slider("Alpha", Vars::Glow.m_Players.m_nAlpha, 10, 100);
}

void CFeatures_Menu::PageGlowInfected()
{
	BeginGroup("Common infected", 0, Layout::RowH + Layout::SliderH);
	Checkbox("Enabled", Vars::Glow.m_Commons.m_bEnabled);
	Slider("Alpha", Vars::Glow.m_Commons.m_nAlpha, 10, 100);

	BeginGroup("Witches", 0);
	Checkbox("Enabled", Vars::Glow.m_Witches.m_bEnabled);
	Slider("Alpha", Vars::Glow.m_Witches.m_nAlpha, 10, 100);

	BeginGroup("Special infected", 1);
	Checkbox("Enabled", Vars::Glow.m_Specials.m_bEnabled);
	Slider("Alpha", Vars::Glow.m_Specials.m_nAlpha, 10, 100);
}

void CFeatures_Menu::PageGlowItems()
{
	BeginGroup("Items", 0);
	Checkbox("Weapon spawns", Vars::Glow.m_bWeaponSpawns);
	Checkbox("Ammo piles", Vars::Glow.m_bAmmoSpawns);
	Slider("Alpha", Vars::Glow.m_nItemAlpha, 10, 100);
}

void CFeatures_Menu::PageRadar()
{
	static const char* const szIcons[] = { "Default", "Steam avatar" };

	BeginGroup("Radar", 0);
	Checkbox("Enabled", Vars::Radar.m_bEnabled);
	Checkbox("Center lines", Vars::Radar.m_bCenterLines);
	Combobox("Style", Vars::Radar.m_nStyle, szRadar, 2);
	Slider("Range", Vars::Radar.m_nRange, 200, 3500);
	Slider("Size", Vars::Radar.m_nSize, 30, 200);

	BeginGroup("Players", 1);
	Checkbox("Enabled", Vars::Radar.m_Players.m_bEnabled);
	Checkbox("Ignore team", Vars::Radar.m_bIgnoreTeam);
	Checkbox("Icon outlines", Vars::Radar.m_Players.m_bOutlines);
	Combobox("Icon type", Vars::Radar.m_nIconType, szIcons, 2);
	Slider("Icon size", Vars::Radar.m_Players.m_nSize, 18, 34);
}

void CFeatures_Menu::PageRadarInfected()
{
	constexpr int nContentH = (Layout::RowH * 2) + Layout::SliderH;

	BeginGroup("Common infected", 0, nContentH);
	Checkbox("Enabled", Vars::Radar.m_Commons.m_bEnabled);
	Checkbox("Icon outlines", Vars::Radar.m_Commons.m_bOutlines);
	Slider("Icon size", Vars::Radar.m_Commons.m_nSize, 4, 8);

	BeginGroup("Witches", 0);
	Checkbox("Enabled", Vars::Radar.m_Witches.m_bEnabled);
	Checkbox("Icon outlines", Vars::Radar.m_Witches.m_bOutlines);
	Slider("Icon size", Vars::Radar.m_Witches.m_nSize, 18, 34);

	BeginGroup("Special infected", 1);
	Checkbox("Enabled", Vars::Radar.m_Specials.m_bEnabled);
	Checkbox("Icon outlines", Vars::Radar.m_Specials.m_bOutlines);
	Slider("Icon size", Vars::Radar.m_Specials.m_nSize, 18, 34);
}

void CFeatures_Menu::PageESP()
{
	BeginGroup("ESP", 0);
	Checkbox("Enabled", Vars::ESP.m_bEnabled);

	BeginGroup("Offscreen arrows", 1);
	Slider("Radius", Vars::ESP.m_nArrowRadius, 30, 350);
	Slider("Max. distance", Vars::ESP.m_nArrowDistance, 100, 2500);
}

void CFeatures_Menu::PageItems()
{
	BeginGroup("General", 0);
	Checkbox("Enabled", Vars::Items.m_bEnabled);
	Checkbox("Active throwables", Vars::Items.m_bActiveThrowables);
	Combobox("Weapon spawns", Vars::Items.m_nWeapons, szItems, 4);
	Combobox("Ammo piles", Vars::Items.m_nAmmo, szItems, 4);

	BeginGroup("Weapon types", 1);
	Checkbox("Guns", Vars::Items.m_bGuns);
	Checkbox("Healing", Vars::Items.m_bHealing);
	Checkbox("Throwables", Vars::Items.m_bThrowables);
}

void CFeatures_Menu::PageView()
{
	BeginGroup("General", 0, Layout::RowH);
	Checkbox("Remove visual recoil", Vars::View.m_bNoVisualRecoil);

	BeginGroup("Thirdperson", 0);
	Checkbox("Enabled", Vars::Thirdperson.m_bEnabled);
	Binder("Toggle key", Vars::Thirdperson.m_nKey);
	Slider("Distance", Vars::Thirdperson.m_nDistance, 50, 300);

	BeginGroup("Viewmodel FOV", 1);
	Checkbox("Enabled", Vars::View.m_bViewmodelFOV);
	Slider("Amount", Vars::View.m_nViewmodelFOV, 1, 200);
}

void CFeatures_Menu::PageSettings()
{
	BeginGroup("Menu", 0);
	Binder("Menu key", Vars::Menu.m_nKey);
	Colorpicker("Accent color", Vars::Menu.m_clrAccent);

	BeginGroup("Defaults", 1);

	if (Button("Reset everything"))
		Vars::Reset();
}

void CFeatures_Menu::PageConfigs()
{
	using namespace Layout;

	//Also picks up files that were added or removed outside the game
	const ULONGLONG nNow = GetTickCount64();

	if (nNow >= m_nRefreshTime)
	{
		F::Config.Refresh();
		m_nRefreshTime = nNow + 1000u;
	}

	const std::vector<std::string>& vecConfigs = F::Config.GetConfigs();
	const int nCount = static_cast<int>(vecConfigs.size());

	//Forget the pick once its file is gone
	if (!m_strConfig.empty() && std::find(vecConfigs.begin(), vecConfigs.end(), m_strConfig) == vecConfigs.end())
	{
		m_strConfig.clear();
		m_bConfirmDelete = false;
	}

	BeginGroup("Configs", 0);
	{
		constexpr int nRowH = 26;

		const int nGroupX = m_nCurX - GroupPad;
		const int nTop = m_nCurY;
		const int nRows = U::Math.Max(1, (m_nContentBottom - 9 - nTop) / nRowH);

		if (vecConfigs.empty())
			Label("No configs yet", Theme::TextMuted);

		//The wheel scrolls it when there are more than fit
		if (IsHovered(nGroupX, nTop, m_nGroupW, nRows * nRowH))
			m_nConfigScroll -= m_nWheel;

		m_nConfigScroll = U::Math.Clamp(m_nConfigScroll, 0, U::Math.Max(0, nCount - nRows));

		for (int n = m_nConfigScroll; n < nCount && n < (m_nConfigScroll + nRows); n++)
		{
			const std::string& strName = vecConfigs[n];
			const int x = m_nCurX - 6;
			const int w = m_nCurW + 12;

			if (IsClicked(x, m_nCurY, w, nRowH) && strName != m_strConfig)
			{
				m_strConfig = strName;
				m_bConfirmDelete = false;
			}

			const bool bSelected = (strName == m_strConfig);

			if (bSelected || IsHovered(x, m_nCurY, w, nRowH))
				RoundedRect(x, m_nCurY, w, nRowH, bSelected ? Theme::ControlHot : Theme::Control);

			Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + (nRowH / 2), bSelected ? Theme::Accent : Theme::Text, TXT_CENTERY, strName.c_str());

			m_nCurY += nRowH;
		}

		if (nCount > nRows)
		{
			const int nTrackX = nGroupX + m_nGroupW - 5;
			const int nTrackH = nRows * nRowH;

			G::Draw.Rect(nTrackX, nTop, 2, nTrackH, Theme::Input);
			G::Draw.Rect(nTrackX, nTop + ((nTrackH * m_nConfigScroll) / nCount), 2, (nTrackH * nRows) / nCount, Theme::Accent);
		}
	}

	BeginGroup("New config", 1, ComboH + ButtonH);
	{
		const bool bEnter = TextField("Name", m_strNewConfig, CFeatures_Config::MaxName);
		const bool bCreate = Button("Create");

		if (bEnter || bCreate)
			CreateConfig();
	}

	BeginGroup("Selected config", 1);
	{
		const bool bPicked = !m_strConfig.empty();

		Label(bPicked ? m_strConfig.c_str() : "Pick one from the list", bPicked ? Theme::Accent : Theme::TextMuted);

		if (Button("Load"))
		{
			m_bConfirmDelete = false;

			if (!bPicked)
				SetStatus("Pick a config first", true);
			else if (F::Config.Load(m_strConfig))
				SetStatus("Settings loaded", false);
			else
				SetStatus("Couldn't read the file", true);
		}

		if (Button("Save"))
		{
			m_bConfirmDelete = false;

			if (!bPicked)
				SetStatus("Pick a config first", true);
			else if (F::Config.Save(m_strConfig))
				SetStatus("Settings saved", false);
			else
				SetStatus("Couldn't write the file", true);
		}

		//Asks once more, a deleted config is gone for good
		if (Button(m_bConfirmDelete ? "Click again to delete" : "Delete"))
		{
			if (!bPicked)
			{
				SetStatus("Pick a config first", true);
			}
			else if (!m_bConfirmDelete)
			{
				m_bConfirmDelete = true;
			}
			else
			{
				m_bConfirmDelete = false;

				if (F::Config.Remove(m_strConfig))
				{
					SetStatus("Config deleted", false);
					m_strConfig.clear();
					m_nRefreshTime = 0u;
				}
				else
				{
					SetStatus("Couldn't delete the file", true);
				}
			}
		}

		if (Button("Open folder"))
		{
			m_bConfirmDelete = false;
			F::Config.OpenFolder();
		}

		if (!m_strStatus.empty() && GetTickCount64() < (m_nStatusTime + 4000u))
			Label(m_strStatus.c_str(), m_bStatusError ? Theme::Error : Theme::TextMuted);
	}
}

void CFeatures_Menu::CreateConfig()
{
	m_bConfirmDelete = false;

	//Spaces at the ends would be dropped by Windows anyway
	const size_t nStart = m_strNewConfig.find_first_not_of(' ');
	const std::string strName = (nStart == std::string::npos) ? std::string() : m_strNewConfig.substr(nStart, m_strNewConfig.find_last_not_of(' ') - nStart + 1u);

	if (strName.empty())
		SetStatus("Type a name first", true);
	else if (!CFeatures_Config::IsValidName(strName))
		SetStatus("That name can't be a file", true);
	else if (F::Config.Exists(strName))
		SetStatus("That name is already taken", true);
	else if (!F::Config.Save(strName))
		SetStatus("Couldn't write the file", true);
	else
	{
		SetStatus("Config created", false);
		m_strConfig = strName;
		m_strNewConfig.clear();
		m_nRefreshTime = 0u;
	}
}

void CFeatures_Menu::SetStatus(const char* szStatus, bool bError)
{
	m_strStatus = szStatus;
	m_bStatusError = bError;
	m_nStatusTime = GetTickCount64();
}

void CFeatures_Menu::PageThemes()
{
	using namespace Layout;

	static const char* const szDesigns[] = { "Nitrogen", "Monolith", "ev0m", "Primordial", "Pandora", "Gila Monster", "Neverlose", "Holia", "Cobalt", "Synthetic", "Sakura" };
	static const char* const szPresets[] = { "Nitrogen orange", "Blue", "Purple", "Red", "Custom" };

	BeginGroup("Design", 0, ComboH);
	Combobox("Menu design", Vars::Theme.m_nDesign, szDesigns, 11);

	//Each design's own settings. Everything after them belongs to the Nitrogen design.
	switch (GetDesign())
	{
		case Vars::DESIGN_MONOLITH:
		{
			BeginGroup("Monolith", 0, RowH);
			Checkbox("Keybinds window", Vars::Theme.m_bMonolithKeybinds);
			return;
		}
		case Vars::DESIGN_EV0M:
		{
			BeginGroup("ev0m", 0, RowH * 2);
			Checkbox("Keybindings window", Vars::Theme.m_bEv0mKeybinds);
			Checkbox("Spectating window", Vars::Theme.m_bEv0mSpectators);
			return;
		}
		case Vars::DESIGN_PRIMORDIAL:
		case Vars::DESIGN_PANDORA:
		case Vars::DESIGN_GILA:
		case Vars::DESIGN_NEVERLOSE:
		case Vars::DESIGN_HOLIA:
		case Vars::DESIGN_COBALT:
		case Vars::DESIGN_SYNTHETIC:
		case Vars::DESIGN_SAKURA:
			return; //Nothing of their own
		default:
			break;
	}

	//Changing a color by hand makes it Custom
	BeginGroup("Colors", 0);
	Combobox("Preset", Vars::Theme.m_nPreset, szPresets, 5);
	Colorpicker("Accent", Vars::Menu.m_clrAccent);
	Colorpicker("Background", Vars::Theme.m_clrBackground);
	Colorpicker("Text", Vars::Theme.m_clrText);

	BeginGroup("Window", 1, SliderH * 2);
	Slider("Opacity in %", Vars::Theme.m_nOpacity, 20, 100);
	Slider("Rounding", Vars::Theme.m_nRounding, 0, 8);

	BeginGroup("Rainbow accent", 1, RowH + SliderH);
	Checkbox("Enabled", Vars::Theme.m_bRainbow);
	Slider("Speed", Vars::Theme.m_nRainbowSpeed, 1, 10);

	BeginGroup("Background dim", 1);
	Checkbox("Enabled", Vars::Theme.m_bDim);
	Slider("Amount in %", Vars::Theme.m_nDim, 10, 90);
}

void CFeatures_Menu::PageCredits()
{
	struct Credit_t {
		const char* m_szName;
		const char* m_szLink; //Can be left out
		int m_nColumn;
		std::vector<const char*> m_vecWork;
	};

	static const std::vector<Credit_t> vecCredits = {
		{ "iRelapsedx", "github.com/iRelapsedx", 0, {
			"Menu base",
			"New features",
			"Aimbot and accuracy",
			"ESP and radar",
			"Chams and glow",
			"Movement and view"
		} },
		{ "Lak3", "github.com/Lak3", 1, {
			"Original l4d1-internal-base",
			"SDK and interfaces",
			"Hooks, offsets and netvars",
			"Drawing, math and utilities",
			"First ESP, no-spread and speed"
		} },
		{ "Weave", nullptr, 1, {
			"Menu design and inspiration"
		} },
		{ "OfficialModdz", nullptr, 1, {
			"Testing and finding bugs"
		} }
	};

	for (const Credit_t& Credit : vecCredits)
	{
		const int nLines = static_cast<int>(Credit.m_vecWork.size()) + (Credit.m_szLink ? 1 : 0);

		BeginGroup(Credit.m_szName, Credit.m_nColumn, nLines * Layout::LabelH);

		if (Credit.m_szLink)
			Label(Credit.m_szLink, Theme::Accent);

		for (const char* const szWork : Credit.m_vecWork)
			Label(szWork, Theme::Text);
	}

	BeginGroup("Developer", 0, Layout::RowH);
	Checkbox("Display info", Vars::Menu.m_bDisplayInfo);
}

#pragma endregion

#pragma region Layout

void CFeatures_Menu::Render()
{
	if (!m_bOpen)
		return;

	UpdateTheme();

	const int nDesign = GetDesign();

	//Only the Nitrogen design has the Credits section
	if (m_nSection >= static_cast<int>(GetSections().size()))
		SelectSection(0);

	switch (nDesign)
	{
		case Vars::DESIGN_MONOLITH: m_nW = 670; m_nH = 590; break;
		case Vars::DESIGN_EV0M: m_nW = 860; m_nH = 580; break; //Wide enough for every tab along the bottom
		case Vars::DESIGN_PRIMORDIAL: m_nW = 862; m_nH = 610; break;
		case Vars::DESIGN_PANDORA: m_nW = 660; m_nH = 575; break;
		case Vars::DESIGN_GILA: m_nW = 620; m_nH = 560; break;
		case Vars::DESIGN_NEVERLOSE: m_nW = 690; m_nH = 540; break;
		case Vars::DESIGN_HOLIA: m_nW = 720; m_nH = 560; break;
		case Vars::DESIGN_COBALT: m_nW = 760; m_nH = 560; break;
		case Vars::DESIGN_SYNTHETIC: m_nW = SyntheticLayout::WindowX + SyntheticLayout::WindowW; m_nH = 600; break;
		case Vars::DESIGN_SAKURA: m_nW = 700; m_nH = 540; break;
		default: m_nW = Layout::TotalW; m_nH = Layout::TotalH; break;
	}

	if (!m_bPlaced)
	{
		m_nX = (G::Draw.m_nScreenW - m_nW) / 2;
		m_nY = (G::Draw.m_nScreenH - m_nH) / 2;
		m_bPlaced = true;
	}

	if (m_pActive == this)
	{
		m_nX = m_nMouseX - m_nDragX;
		m_nY = m_nMouseY - m_nDragY;
	}
	else if (m_pActive == &F::Radar)
	{
		F::Radar.MoveTo(m_nMouseX - m_nDragX, m_nMouseY - m_nDragY);
	}
	else
	{
		for (const Window_t& Window : m_vecWindows)
		{
			if (m_pActive != Window.m_pX)
				continue;

			*Window.m_pX = m_nMouseX - m_nDragX;
			*Window.m_pY = m_nMouseY - m_nDragY;
		}
	}

	m_nX = U::Math.Max(0, U::Math.Min(m_nX, G::Draw.m_nScreenW - m_nW));
	m_nY = U::Math.Max(0, U::Math.Min(m_nY, G::Draw.m_nScreenH - m_nH));

	m_vecTabs.clear();

	switch (nDesign)
	{
		case Vars::DESIGN_MONOLITH: DesignMonolith(); break;
		case Vars::DESIGN_EV0M: DesignEv0m(); break;
		case Vars::DESIGN_PRIMORDIAL: DesignPrimordial(); break;
		case Vars::DESIGN_PANDORA: DesignPandora(); break;
		case Vars::DESIGN_GILA: DesignGila(); break;
		case Vars::DESIGN_NEVERLOSE: DesignNeverlose(); break;
		case Vars::DESIGN_HOLIA: DesignHolia(); break;
		case Vars::DESIGN_COBALT: DesignCobalt(); break;
		case Vars::DESIGN_SYNTHETIC: DesignSynthetic(); break;
		case Vars::DESIGN_SAKURA: DesignSakura(); break;
		default: DesignNitrogen(); break;
	}

	//The radar and the extra windows can be grabbed anywhere the menu doesn't cover them.
	//Under Synthetic's hexagons, beside its window, is still free.
	const bool bOverMenu = (nDesign == Vars::DESIGN_SYNTHETIC)
		? (IsInside(m_nX, m_nY, SyntheticLayout::ClusterW, SyntheticLayout::ClusterH(static_cast<int>(GetSections().size()))) || IsInside(m_nX + SyntheticLayout::WindowX, m_nY, m_nW - SyntheticLayout::WindowX, m_nH))
		: IsInside(m_nX, m_nY, m_nW, m_nH);
	const bool bOnRadar = F::Radar.IsInside(m_nMouseX, m_nMouseY) && !bOverMenu;

	if (bOnRadar && IsClicked(m_nMouseX, m_nMouseY, 1, 1))
	{
		m_pActive = &F::Radar;
		m_nDragX = m_nMouseX - Vars::Radar.m_nX;
		m_nDragY = m_nMouseY - Vars::Radar.m_nY;
	}

	for (const Window_t& Window : m_vecWindows)
	{
		if (bOverMenu || !IsClicked(Window.x, Window.y, Window.w, Window.h))
			continue;

		m_pActive = Window.m_pX;
		m_nDragX = m_nMouseX - *Window.m_pX;
		m_nDragY = m_nMouseY - *Window.m_pY;
	}

	F::Radar.SetHighlighted(m_pActive == &F::Radar || (bOnRadar && IsHovered(m_nMouseX, m_nMouseY, 1, 1)));

	Popup();

	m_bMousePressed = false;
	m_nWheel = 0;

	if (!m_bMouseDown)
		m_pActive = nullptr;
}

int CFeatures_Menu::GetDesign() const
{
	return U::Math.Clamp(Vars::Theme.m_nDesign, static_cast<int>(Vars::DESIGN_NITROGEN), static_cast<int>(Vars::DESIGN_SAKURA));
}

void CFeatures_Menu::DesignNitrogen()
{
	Sidebar();
	Content();

	//Both headers act as a title bar
	DragArea(m_nX, m_nY, Layout::TotalW, Layout::HeaderH);
}

//A plain row of text tabs on top, the pages in a second row under it, flat grey groups
void CFeatures_Menu::DesignMonolith()
{
	constexpr int TabRowH = 30;
	constexpr int PageRowH = 28;
	constexpr int FooterH = 24;
	constexpr int Margin = 8;

	const int x = m_nX, y = m_nY, w = m_nW, h = m_nH;
	const std::vector<Section_t>& vecSections = GetSections();

	G::Draw.Rect(x, y, w, h, Theme::Background);
	G::Draw.Rect(x, y, w, TabRowH, Theme::Panel);
	G::Draw.Rect(x, y + TabRowH, w, 1, Theme::Accent);

	//Sections. Measured in bold so nothing moves when another one is picked.
	{
		std::vector<int> vecWidths;

		for (const Section_t& Section : vecSections)
			vecWidths.push_back(TextWidth(EFonts::MENU_BOLD, Section.m_szName));

		const std::vector<int> vecX = SpreadRow(vecWidths, x + 12, w - 24, 10, 20, false);

		for (int n = 0; n < static_cast<int>(vecSections.size()); n++)
			m_vecTabs.push_back({ vecX[n] - 5, y, vecWidths[n] + 10, TabRowH, n, -1 });
	}

	//Pages of the picked section
	const auto AddPages = [&]()
	{
		const Section_t& Section = vecSections[m_nSection];
		std::vector<int> vecWidths;

		for (const Page_t& Page : Section.m_vecPages)
			vecWidths.push_back(TextWidth(EFonts::MENU_ITEM, Page.m_szName));

		const std::vector<int> vecX = SpreadRow(vecWidths, x + 12, w - 24, 18, 18, false);

		for (int n = 0; n < static_cast<int>(Section.m_vecPages.size()); n++)
			m_vecTabs.push_back({ vecX[n] - 6, y + TabRowH + 1, vecWidths[n] + 12, PageRowH, m_nSection, n });
	};

	const size_t nSectionTabs = m_vecTabs.size();
	AddPages();

	for (size_t n = 0; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];

		if (!IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			continue;

		if (Tab.m_nPage < 0)
		{
			SelectSection(Tab.m_nSection);

			//The page row belongs to the new section now
			m_vecTabs.resize(nSectionTabs);
			AddPages();
		}
		else
		{
			m_nPage = Tab.m_nPage;
		}

		break;
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		const bool bSelected = (Tab.m_nPage < 0) ? (Tab.m_nSection == m_nSection) : (Tab.m_nPage == m_nPage);
		const Color clr = bSelected ? Theme::Text : (IsHovered(Tab.x, Tab.y, Tab.w, Tab.h) ? Theme::TextHot : Theme::TextMuted);

		if (Tab.m_nPage < 0)
		{
			Text(bSelected ? EFonts::MENU_BOLD : EFonts::MENU_ITEM, Tab.x + 5, Tab.y + (TabRowH / 2), clr, TXT_CENTERY, vecSections[Tab.m_nSection].m_szName);
		}
		else
		{
			Text(EFonts::MENU_ITEM, Tab.x + 6, Tab.y + (PageRowH / 2), clr, TXT_CENTERY, vecSections[Tab.m_nSection].m_vecPages[Tab.m_nPage].m_szName);

			if (bSelected)
				G::Draw.Rect(Tab.x + 6, Tab.y + PageRowH - 4, Tab.w - 12, 1, Theme::Accent);
		}
	}

	const int nRowBottom = y + TabRowH + 1 + PageRowH;
	G::Draw.Rect(x + Margin, nRowBottom, w - (Margin * 2), 1, Theme::Separator);

	//Footer with the title
	const int nFooterY = y + h - FooterH;
	const std::string strKey = GetKeyName(Vars::Menu.m_nKey);

	G::Draw.Rect(x, nFooterY - 1, w, 1, Theme::Accent);
	G::Draw.Rect(x, nFooterY, w, FooterH, Theme::Panel);
	Text(EFonts::MENU_BOLD, x + 12, nFooterY + (FooterH / 2), Theme::Accent, TXT_CENTERY, "NITROGEN");
	Text(EFonts::MENU_ITEM, x + w - 12, nFooterY + (FooterH / 2), Theme::TextMuted, TXT_LEFT | TXT_CENTERY, strKey.c_str());
	Text(EFonts::MENU_ITEM, x + w - 22 - TextWidth(EFonts::MENU_ITEM, strKey.c_str()), nFooterY + (FooterH / 2), Theme::TextHot, TXT_LEFT | TXT_CENTERY, "Show / hide");

	BeginPage(x + Margin, nRowBottom + 1 + Margin, w - (Margin * 2), nFooterY - 1 - Margin, 24, Margin, 6);

	//The tab row and the footer act as a title bar, past the tabs
	DragArea(x, y, w, TabRowH);
	DragArea(x, nFooterY, w, FooterH);
}

//A header band, the pages listed on the left, the sections as icon tabs along the bottom
void CFeatures_Menu::DesignEv0m()
{
	constexpr int HeaderH = 40;
	constexpr int ListW = 130;
	constexpr int BarH = 40;
	constexpr int PageH = 40;
	constexpr int Margin = 12;
	static const Color clrList = { 18, 18, 18, 255 };
	static const Color clrBar = { 21, 21, 23, 255 };

	const int x = m_nX, y = m_nY, w = m_nW, h = m_nH;
	const int nBarY = y + h - BarH;
	const std::vector<Section_t>& vecSections = GetSections();

	RoundedRect(x, y, w, h, Theme::Background);
	RoundedRect(x, y, w, HeaderH - 2, Theme::Panel, true, false);
	G::Draw.Rect(x, y + HeaderH - 2, w, 2, Theme::Accent);
	Text(EFonts::MENU_LOGO, x + 18, y + ((HeaderH - 2) / 2), Theme::Accent, TXT_CENTERY, "NITROGEN");

	G::Draw.Rect(x, y + HeaderH, ListW, nBarY - (y + HeaderH), clrList);
	G::Draw.Rect(x + ListW, y + HeaderH, 1, nBarY - (y + HeaderH), Theme::Separator);

	G::Draw.Rect(x, nBarY, w, 2, Theme::Accent);
	RoundedRect(x, nBarY + 2, w, BarH - 2, clrBar, false, true);

	//Sections along the bottom: icon and capitals
	std::vector<std::string> vecLabels;
	{
		std::vector<int> vecWidths;

		for (const Section_t& Section : vecSections)
		{
			vecLabels.push_back(ToUpper(Section.m_szName));
			vecWidths.push_back(16 + 7 + TextWidth(EFonts::MENU_SMALL, vecLabels.back().c_str()));
		}

		const std::vector<int> vecX = SpreadRow(vecWidths, x + 20, w - 40, 14, 44, true);

		for (int n = 0; n < static_cast<int>(vecSections.size()); n++)
			m_vecTabs.push_back({ vecX[n] - 6, nBarY + 2, vecWidths[n] + 12, BarH - 2, n, -1 });
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			SelectSection(Tab.m_nSection);
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		const bool bSelected = (Tab.m_nSection == m_nSection);
		const Color clr = bSelected ? Theme::Accent : (IsHovered(Tab.x, Tab.y, Tab.w, Tab.h) ? Theme::TextHot : Theme::TextMuted);
		const int nMidY = Tab.y + (Tab.h / 2);

		Icon(vecSections[Tab.m_nSection].m_pIcon, Tab.x + 6, nMidY - 8, clr);
		Text(EFonts::MENU_SMALL, Tab.x + 6 + 23, nMidY, clr, TXT_CENTERY, vecLabels[Tab.m_nSection].c_str());
	}

	//Pages of the picked section down the left
	const Section_t& Section = vecSections[m_nSection];
	const int nPages = static_cast<int>(Section.m_vecPages.size());

	for (int n = 0; n < nPages; n++)
	{
		const int nPageY = y + HeaderH + 6 + (n * PageH);

		m_vecTabs.push_back({ x, nPageY, ListW, PageH, m_nSection, n });

		if (IsClicked(x, nPageY, ListW, PageH))
			m_nPage = n;
	}

	for (int n = 0; n < nPages; n++)
	{
		const int nPageY = y + HeaderH + 6 + (n * PageH);
		const bool bSelected = (n == m_nPage);
		const Color clr = bSelected ? Theme::Accent : (IsHovered(x, nPageY, ListW, PageH) ? Theme::TextHot : Theme::TextMuted);

		Icon(Section.m_pIcon, x + 14, nPageY + (PageH / 2) - 8, clr);
		Text(EFonts::MENU_BOLD, x + 40, nPageY + (PageH / 2), clr, TXT_CENTERY, Section.m_vecPages[n].m_szName);

		if (bSelected)
			G::Draw.Rect(x + ListW - 2, nPageY + 8, 2, PageH - 16, Theme::Accent);

		if (n + 1 < nPages)
			G::Draw.Rect(x + 40, nPageY + PageH, ListW - 48, 1, Theme::Separator);
	}

	BeginPage(x + ListW + 1 + Margin, y + HeaderH + Margin, w - ListW - 1 - (Margin * 2), nBarY - Margin, 32, Margin, 10);

	DragArea(x, y, w, HeaderH - 2);
}

//A title bar with a pink line under it, the pages listed on the left, the sections as icon tabs along the bottom
void CFeatures_Menu::DesignPrimordial()
{
	constexpr int HeaderH = 55;
	constexpr int ListW = 143;
	constexpr int BarH = 70;
	constexpr int TabH = 51;
	constexpr int PageH = 32;
	constexpr int PageStep = 37;
	constexpr int Margin = 14;
	static const Color clrList = { 34, 34, 34, 255 };
	static const Color clrPicked = { 46, 46, 46, 255 };
	static const Color clrTab = { 48, 48, 48, 255 };
	static const Color clrBright = { 230, 230, 230, 255 };

	const int x = m_nX, y = m_nY, w = m_nW, h = m_nH;
	const int nTop = y + HeaderH + 1;
	const int nBarY = y + h - BarH;
	const int nMiddleH = nBarY - 1 - nTop;
	const std::vector<Section_t>& vecSections = GetSections();

	//A frame in the header color holds the page list, its edge and the content, with a line above and below them
	RoundedRect(x, y, w, h, Theme::Panel);
	G::Draw.Rect(x, y + HeaderH, w, 1, Theme::Accent);
	G::Draw.Rect(x + 1, nTop, ListW, nMiddleH, clrList);
	G::Draw.Rect(x + 1 + ListW, nTop, 1, nMiddleH, Theme::Panel);
	G::Draw.Rect(x + 2 + ListW, nTop, 1, nMiddleH, Theme::Separator);
	G::Draw.Rect(x + 3 + ListW, nTop, w - 4 - ListW, nMiddleH, Theme::Background);
	G::Draw.Rect(x, nBarY - 1, w, 1, Theme::Accent);

	Text(EFonts::MENU_TITLE, x + 16, y + (HeaderH / 2), Theme::Accent, TXT_CENTERY, "NITROGEN");

	//Sections along the bottom: icon over the name, the picked one on a lighter tile
	{
		std::vector<int> vecWidths;

		for (const Section_t& Section : vecSections)
			vecWidths.push_back(U::Math.Max(TextWidth(EFonts::MENU_SMALL, Section.m_szName) + 22, 56));

		const std::vector<int> vecX = SpreadRow(vecWidths, x + 12, w - 24, 4, 6, true);

		for (int n = 0; n < static_cast<int>(vecSections.size()); n++)
			m_vecTabs.push_back({ vecX[n], nBarY + 9, vecWidths[n], TabH, n, -1 });
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			SelectSection(Tab.m_nSection);
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		const bool bSelected = (Tab.m_nSection == m_nSection);
		const Color clr = bSelected ? clrBright : (IsHovered(Tab.x, Tab.y, Tab.w, Tab.h) ? Theme::TextHot : Theme::TextMuted);

		if (bSelected)
			RoundedRect(Tab.x, Tab.y, Tab.w, Tab.h, clrTab);

		Icon(vecSections[Tab.m_nSection].m_pIcon, Tab.x + (Tab.w / 2) - 8, Tab.y + 8, clr);
		Text(EFonts::MENU_SMALL, Tab.x + (Tab.w / 2), Tab.y + 38, clr, TXT_CENTERXY, vecSections[Tab.m_nSection].m_szName);
	}

	//Pages of the picked section down the left, the picked one lighter with a pink edge
	const Section_t& Section = vecSections[m_nSection];
	const int nPages = static_cast<int>(Section.m_vecPages.size());

	for (int n = 0; n < nPages; n++)
	{
		const int nPageY = nTop + 12 + (n * PageStep);

		m_vecTabs.push_back({ x + 1, nPageY, ListW, PageH, m_nSection, n });

		if (IsClicked(x + 1, nPageY, ListW, PageH))
			m_nPage = n;
	}

	for (int n = 0; n < nPages; n++)
	{
		const int nPageY = nTop + 12 + (n * PageStep);
		const bool bSelected = (n == m_nPage);
		const Color clr = bSelected ? clrBright : (IsHovered(x + 1, nPageY, ListW, PageH) ? Theme::TextHot : Theme::TextMuted);

		if (bSelected)
		{
			G::Draw.Rect(x + 1, nPageY, ListW, PageH, clrPicked);
			G::Draw.Rect(x + 1, nPageY, 2, PageH, Theme::Accent);
		}

		Text(EFonts::MENU_ITEM, x + 13, nPageY + (PageH / 2), clr, TXT_CENTERY, Section.m_vecPages[n].m_szName);
	}

	BeginPage(x + 3 + ListW + Margin, nTop + 20, w - 4 - ListW - (Margin * 2), nBarY - 1 - Margin, 31, Margin, 10);

	DragArea(x, y, w, HeaderH);
}

//A thin rail of section icons that slides open to show their names, the pages as tabs on top, a status line at the bottom
void CFeatures_Menu::DesignPandora()
{
	constexpr int RailW = 50; //Closed, with just the icons
	constexpr int TabRowH = 40;
	constexpr int IconH = 40;
	constexpr int StatusH = 20;
	constexpr int NameX = 44;           //Where the names start, past the icons
	constexpr int NameFade = 12;        //How much room a name fades in over
	constexpr float SlideMs = 250.0f;   //How long opening or closing takes
	static const Color clrStatus = { 15, 14, 21, 255 };

	const int x = m_nX, y = m_nY, w = m_nW, h = m_nH;
	const int nStatusY = y + h - StatusH;
	const std::vector<Section_t>& vecSections = GetSections();

	//The arrows at the top open and close the rail
	const bool bArrowsHot = IsHovered(x, y + 4, RailW, 36);

	if (IsClicked(x, y + 4, RailW, 36))
		m_bRailOpen = !m_bRailOpen;

	//It slides between its two widths, easing in and out, and turns around from where it is when clicked midway
	const unsigned long long nNow = GetTickCount64();
	const float flStep = static_cast<float>(U::Math.Min(nNow - m_nRailTick, 100ull)) / SlideMs;

	m_nRailTick = nNow;
	m_flRail = U::Math.Clamp(m_flRail + (m_bRailOpen ? flStep : -flStep), 0.0f, 1.0f);

	int nNamesW = 0;

	for (const Section_t& Section : vecSections)
		nNamesW = U::Math.Max(nNamesW, TextWidth(EFonts::MENU_ITEM, Section.m_szName));

	const int nOpenW = NameX + nNamesW + 8 + NameFade;
	const float flEased = m_flRail * m_flRail * (3.0f - (2.0f * m_flRail));
	const int nRailW = RailW + static_cast<int>((static_cast<float>(nOpenW - RailW) * flEased) + 0.5f);

	//Only the window's own corners are round
	RoundedRect(x, y, w, h, Theme::Background);
	RoundedRect(x, y, nRailW + RailW, h - StatusH, Theme::Panel, true, false);
	G::Draw.Rect(x + nRailW, y, RailW, h - StatusH, Theme::Background);
	RoundedRect(x, nStatusY, w, StatusH, clrStatus, false, true);

	Icon(m_bRailOpen ? MenuIcons::ChevronsLeft : MenuIcons::ChevronsRight, x + (RailW / 2) - 8, y + 14, bArrowsHot ? Theme::TextHot : Theme::TextMuted);

	//Sections down the rail, the names next to the icons while it's open
	for (int n = 0; n < static_cast<int>(vecSections.size()); n++)
		m_vecTabs.push_back({ x, y + 46 + (n * IconH), nRailW, IconH, n, -1 });

	for (const Tab_t& Tab : m_vecTabs)
	{
		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			SelectSection(Tab.m_nSection);
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		const bool bSelected = (Tab.m_nSection == m_nSection);
		const Color clr = bSelected ? Theme::Text : (IsHovered(Tab.x, Tab.y, Tab.w, Tab.h) ? Theme::TextHot : Theme::TextMuted);

		Icon(vecSections[Tab.m_nSection].m_pIcon, Tab.x + (RailW / 2) - 8, Tab.y + (IconH / 2) - 8, clr);

		//A name fades in once the rail has room for all of it, so none ever runs past its edge
		const char* const szName = vecSections[Tab.m_nSection].m_szName;
		const int nRoom = nRailW - (NameX + TextWidth(EFonts::MENU_ITEM, szName) + 8);

		if (nRoom > 0)
			Text(EFonts::MENU_ITEM, Tab.x + NameX, Tab.y + (IconH / 2), { clr.r(), clr.g(), clr.b(), (clr.a() * U::Math.Min(nRoom, NameFade)) / NameFade }, TXT_CENTERY, szName);
	}

	//Pages of the picked section along the top, a dot under the picked one
	const Section_t& Section = vecSections[m_nSection];
	const int nPages = static_cast<int>(Section.m_vecPages.size());
	const size_t nFirstPage = m_vecTabs.size();
	{
		std::vector<int> vecWidths;

		for (const Page_t& Page : Section.m_vecPages)
			vecWidths.push_back(TextWidth(EFonts::MENU_ITEM, Page.m_szName));

		const std::vector<int> vecX = SpreadRow(vecWidths, x + nRailW + 20, w - nRailW - 40, 22, 22, false);

		for (int n = 0; n < nPages; n++)
			m_vecTabs.push_back({ vecX[n] - 6, y, vecWidths[n] + 12, TabRowH, m_nSection, n });
	}

	for (size_t n = nFirstPage; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];

		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			m_nPage = Tab.m_nPage;
	}

	for (size_t n = nFirstPage; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];
		const bool bSelected = (Tab.m_nPage == m_nPage);
		const Color clr = bSelected ? Theme::Text : (IsHovered(Tab.x, Tab.y, Tab.w, Tab.h) ? Theme::TextHot : Theme::TextMuted);

		Text(EFonts::MENU_ITEM, Tab.x + 6, y + 21, clr, TXT_CENTERY, Section.m_vecPages[Tab.m_nPage].m_szName);

		if (bSelected)
			RoundedRectR(Tab.x + (Tab.w / 2) - 3, y + 32, 6, 6, Theme::Accent, 3);
	}

	G::Draw.Rect(x + nRailW + 15, y + TabRowH, w - nRailW - 30, 1, Theme::Separator);

	//The title and the menu key in the status line
	const std::string strKey = GetKeyName(Vars::Menu.m_nKey);

	Text(EFonts::MENU_SMALL, x + 5, nStatusY + (StatusH / 2), Theme::Text, TXT_CENTERY, "NITROGEN for Left 4 Dead");
	Text(EFonts::MENU_SMALL, x + w - 5, nStatusY + (StatusH / 2), Theme::Text, TXT_LEFT | TXT_CENTERY, strKey.c_str());
	Text(EFonts::MENU_SMALL, x + w - 13 - TextWidth(EFonts::MENU_SMALL, strKey.c_str()), nStatusY + (StatusH / 2), Theme::TextMuted, TXT_LEFT | TXT_CENTERY, "Show / hide");

	BeginPage(x + nRailW + 15, y + TabRowH + 10, w - nRailW - 30, nStatusY - 10, 26, 8, 8);

	//The tab row past the tabs and the status line act as a title bar
	DragArea(x + nRailW, y, w - nRailW, TabRowH);
	DragArea(x, nStatusY, w, StatusH);
}

//Sections under small headings down a dark sidebar, the title and the pages in a header over two plain columns
void CFeatures_Menu::DesignGila()
{
	constexpr int SidebarW = 139;
	constexpr int HeaderH = 37; //Three soft lines under it
	constexpr int ItemH = 28;
	constexpr int Margin = 7;
	static const Color clrEdge = { 16, 19, 18, 255 };
	static const Color clrSoft = { 18, 19, 18, 255 };
	static const Color clrPicked = { 17, 20, 19, 255 };
	static const Color clrBar = { 139, 130, 159, 255 };
	static const Color clrTitle = { 102, 101, 134, 255 };
	static const Color clrHeading = { 133, 133, 133, 255 };

	const int x = m_nX, y = m_nY, w = m_nW, h = m_nH;
	const int nMainX = x + SidebarW + 3;
	const int nMainW = x + w - nMainX;
	const std::vector<Section_t>& vecSections = GetSections();

	//The sidebar is only round at the window's corners, with a soft line between it and the rest
	RoundedRect(x, y, w, h, Theme::Background);
	RoundedRect(x, y, SidebarW, h, Theme::Panel);
	G::Draw.Rect(x + Theme::Rounding, y, SidebarW - Theme::Rounding, h, Theme::Panel);
	G::Draw.Rect(x + SidebarW, y, 1, h, clrEdge);
	G::Draw.Rect(x + SidebarW + 1, y, 1, h, Theme::Line);
	G::Draw.Rect(x + SidebarW + 2, y, 1, h, clrSoft);
	G::Draw.Rect(nMainX, y + HeaderH, nMainW, 1, clrSoft);
	G::Draw.Rect(nMainX, y + HeaderH + 1, nMainW, 1, Theme::Line);
	G::Draw.Rect(nMainX, y + HeaderH + 2, nMainW, 1, clrSoft);

	//The title in two colors
	const int nTitleX = nMainX + 14;
	const int nNitroW = TextWidth(EFonts::MENU_BOLD, "NITRO");

	Text(EFonts::MENU_BOLD, nTitleX, y + (HeaderH / 2) + 1, Theme::Text, TXT_CENTERY, "NITRO");
	Text(EFonts::MENU_BOLD, nTitleX + nNitroW, y + (HeaderH / 2) + 1, clrTitle, TXT_CENTERY, "GEN");

	//Sections down the sidebar under their headings, the picked one lighter with a purple edge
	const std::vector<NavRow_t> vecRows = CategoryRows(y + 15, 28, 33, 28);

	for (const NavRow_t& Row : vecRows)
	{
		if (Row.m_nSection != -1)
			m_vecTabs.push_back({ x, Row.y - (ItemH / 2), SidebarW, ItemH, Row.m_nSection, -1 });
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			SelectSection(Tab.m_nSection);
	}

	for (const NavRow_t& Row : vecRows)
	{
		if (Row.m_nSection == -1)
		{
			const std::string strHeading = ToUpper(Row.m_szHeading);
			const int nLineX = x + 13 + TextWidth(EFonts::MENU_SMALL, strHeading.c_str()) + 6;

			Text(EFonts::MENU_SMALL, x + 13, Row.y, clrHeading, TXT_CENTERY, strHeading.c_str());
			G::Draw.Rect(nLineX, Row.y, (x + SidebarW - 4) - nLineX, 1, Theme::Line);
			continue;
		}

		const int nItemY = Row.y - (ItemH / 2);
		const bool bSelected = (Row.m_nSection == m_nSection);
		const Color clr = bSelected ? Theme::Text : (IsHovered(x, nItemY, SidebarW, ItemH) ? Theme::TextHot : Theme::TextMuted);

		if (bSelected)
		{
			RoundedRect(x + 7, nItemY, SidebarW - 11, ItemH, clrPicked);
			G::Draw.Rect(x, nItemY, 3, ItemH, clrBar);
		}

		Icon(vecSections[Row.m_nSection].m_pIcon, x + 11, Row.y - 8, clr);
		Text(EFonts::MENU_BOLD, x + 35, Row.y, clr, TXT_CENTERY, vecSections[Row.m_nSection].m_szName);
	}

	//Pages of the picked section in the header after the title, a purple line under the picked one
	const Section_t& Section = vecSections[m_nSection];
	const int nPages = static_cast<int>(Section.m_vecPages.size());
	const size_t nFirstPage = m_vecTabs.size();
	{
		std::vector<int> vecWidths;

		for (const Page_t& Page : Section.m_vecPages)
			vecWidths.push_back(TextWidth(EFonts::MENU_ITEM, Page.m_szName));

		const int nTabsX = nTitleX + nNitroW + TextWidth(EFonts::MENU_BOLD, "GEN") + 26;
		const std::vector<int> vecX = SpreadRow(vecWidths, nTabsX, (x + w - 14) - nTabsX, 12, 20, false);

		for (int n = 0; n < nPages; n++)
			m_vecTabs.push_back({ vecX[n] - 5, y, vecWidths[n] + 10, HeaderH, m_nSection, n });
	}

	for (size_t n = nFirstPage; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];

		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			m_nPage = Tab.m_nPage;
	}

	for (size_t n = nFirstPage; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];
		const bool bSelected = (Tab.m_nPage == m_nPage);
		const Color clr = bSelected ? Theme::Text : (IsHovered(Tab.x, Tab.y, Tab.w, Tab.h) ? Theme::TextHot : Theme::TextMuted);

		Text(EFonts::MENU_ITEM, Tab.x + 5, y + (HeaderH / 2) + 1, clr, TXT_CENTERY, Section.m_vecPages[Tab.m_nPage].m_szName);

		if (bSelected)
			G::Draw.Rect(Tab.x + 5, y + HeaderH - 2, Tab.w - 10, 2, Theme::Accent);
	}

	BeginPage(nMainX + 6, y + HeaderH + 13, nMainW - 6 - Margin, y + h - 19, 36, Margin, Margin);

	//The header past the tabs acts as a title bar
	DragArea(nMainX, y, nMainW, HeaderH);
}

//Sections under their headings down a sidebar that fades darker, your Steam avatar and name under them, the pages as one segmented bar on top
void CFeatures_Menu::DesignNeverlose()
{
	constexpr int SidebarW = 170;
	constexpr int TopH = 60; //A line under it
	constexpr int ItemH = 30;
	constexpr int ProfileH = 50;
	constexpr int FadeH = 21;     //How far the sidebar fades into the lighter part your name is in
	constexpr int SegmentH = 24;
	constexpr int Margin = 15;
	constexpr int AvatarR = 15;
	static const Color clrSideTop = { 11, 14, 17, 255 };
	static const Color clrSideBottom = { 5, 7, 11, 255 };
	static const Color clrProfile = { 17, 18, 20, 255 };
	static const Color clrProfileLine = { 9, 10, 11, 255 };
	static const Color clrTopLine = { 10, 13, 15, 255 };
	static const Color clrPicked = { 10, 15, 25, 255 };
	static const Color clrHot = { 8, 11, 18, 255 };
	static const Color clrSegments = { 8, 9, 15, 255 };
	static const Color clrSegmentsEdge = { 16, 17, 23, 255 };
	static const Color clrSegment = { 10, 16, 31, 255 };
	static const Color clrHeading = { 133, 134, 136, 255 };
	static const Color clrGlow = { 91, 135, 255, 255 };

	const int x = m_nX, y = m_nY, w = m_nW, h = m_nH;
	const int r = Theme::Rounding;
	const int nMainX = x + SidebarW;
	const int nMainW = x + w - nMainX;
	const int nProfileY = y + h - ProfileH;
	const int nLightY = nProfileY - 11;
	const std::vector<Section_t>& vecSections = GetSections();

	//The top bar over the main part
	RoundedRect(x, y, w, h, Theme::Background);
	RoundedRect(x, y, w, TopH, Theme::Panel, true, false);
	G::Draw.Rect(nMainX, y + TopH, nMainW, 1, clrTopLine);

	//The sidebar is only round at the window's corners, and fades into the lighter part at the bottom
	RoundedRect(x, y, SidebarW, r * 2, clrSideTop, true, false);
	G::Draw.Rect(x + r, y, SidebarW - r, r * 2, clrSideTop);
	G::Draw.GradientRect(x, y + (r * 2), nMainX, nLightY - FadeH, clrSideTop, clrSideBottom, false);
	G::Draw.GradientRect(x, nLightY - FadeH, nMainX, nLightY, clrSideBottom, clrProfile, false);
	RoundedRect(x, nLightY, SidebarW, (y + h) - nLightY, clrProfile, false, true);
	G::Draw.Rect(x + r, nLightY, SidebarW - r, (y + h) - nLightY, clrProfile);
	G::Draw.Rect(x, nProfileY, SidebarW, 1, clrProfileLine);

	//The title with a blue edge
	Text(EFonts::MENU_LOGO, x + 16, y + 33, clrGlow, TXT_CENTERY, "NITROGEN");
	Text(EFonts::MENU_LOGO, x + 17, y + 32, Theme::Text, TXT_CENTERY, "NITROGEN");

	//Sections down the sidebar under their headings, blue icons, the picked one on a dark blue patch
	const std::vector<NavRow_t> vecRows = CategoryRows(y + 77, 25, 34, 38);

	for (const NavRow_t& Row : vecRows)
	{
		if (Row.m_nSection != -1)
			m_vecTabs.push_back({ x + 10, Row.y - (ItemH / 2), SidebarW - 20, ItemH, Row.m_nSection, -1 });
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			SelectSection(Tab.m_nSection);
	}

	for (const NavRow_t& Row : vecRows)
	{
		if (Row.m_nSection == -1)
		{
			Text(EFonts::MENU_ITEM, x + 20, Row.y, clrHeading, TXT_CENTERY, Row.m_szHeading);
			continue;
		}

		const int nItemY = Row.y - (ItemH / 2);

		if (Row.m_nSection == m_nSection)
			RoundedRect(x + 10, nItemY, SidebarW - 20, ItemH, clrPicked);
		else if (IsHovered(x + 10, nItemY, SidebarW - 20, ItemH))
			RoundedRect(x + 10, nItemY, SidebarW - 20, ItemH, clrHot);

		Icon(vecSections[Row.m_nSection].m_pIcon, x + 22, Row.y - 8, Theme::Accent);
		Text(EFonts::MENU_ITEM, x + 45, Row.y, Theme::Text, TXT_CENTERY, vecSections[Row.m_nSection].m_szName);
	}

	//Your Steam avatar and name
	const int nAvatarX = x + 15 + AvatarR;
	const int nAvatarY = nProfileY + (ProfileH / 2);
	const int nAvatar = G::Avatars.GetLocal();

	if (nAvatar != -1)
		G::Draw.TextureCircle(nAvatarX, nAvatarY, AvatarR, 32, nAvatar);
	else
		RoundedRectR(nAvatarX - AvatarR, nAvatarY - AvatarR, AvatarR * 2, AvatarR * 2, Theme::ControlHot, AvatarR);

	const int nNameX = nAvatarX + AvatarR + 5;
	const std::wstring strName = FitText(EFonts::MENU_ITEM, G::Avatars.GetLocalName(), (x + SidebarW - 10) - nNameX);

	G::Draw.String(EFonts::MENU_ITEM, nNameX, nAvatarY, Theme::Text, TXT_CENTERY, L"%ls", strName.c_str());

	//Pages of the picked section as one segmented bar, roomy like the picture unless a section has a lot of them
	const Section_t& Section = vecSections[m_nSection];
	const int nPages = static_cast<int>(Section.m_vecPages.size());
	const int nBarX = nMainX + 20;
	const int nBarY = y + 20;
	const size_t nFirstPage = m_vecTabs.size();
	{
		std::vector<int> vecWidths;
		int nTextW = 0;

		for (const Page_t& Page : Section.m_vecPages)
		{
			vecWidths.push_back(TextWidth(EFonts::MENU_ITEM, Page.m_szName));
			nTextW += vecWidths.back();
		}

		const int nPad = U::Math.Clamp(((x + w - 20 - nBarX) - nTextW) / nPages, 16, 30);
		int nX = nBarX;

		for (int n = 0; n < nPages; n++)
		{
			m_vecTabs.push_back({ nX, nBarY, vecWidths[n] + nPad, SegmentH, m_nSection, n });
			nX += vecWidths[n] + nPad;
		}

		RoundedRect(nBarX, nBarY, nX - nBarX, SegmentH, clrSegmentsEdge);
		RoundedRect(nBarX + 1, nBarY + 1, nX - nBarX - 2, SegmentH - 2, clrSegments);
	}

	for (size_t n = nFirstPage; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];

		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			m_nPage = Tab.m_nPage;
	}

	for (size_t n = nFirstPage; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];
		const bool bSelected = (Tab.m_nPage == m_nPage);
		const Color clr = bSelected ? Theme::Text : (IsHovered(Tab.x, Tab.y, Tab.w, Tab.h) ? Theme::TextHot : Theme::TextMuted);

		if (bSelected)
			RoundedRect(Tab.x + 1, Tab.y + 1, Tab.w - 2, Tab.h - 2, clrSegment);

		Text(EFonts::MENU_ITEM, Tab.x + (Tab.w / 2), Tab.y + (Tab.h / 2), clr, TXT_CENTERXY, Section.m_vecPages[Tab.m_nPage].m_szName);
	}

	BeginPage(nMainX + Margin, y + TopH + 14, nMainW - (Margin * 2), y + h - Margin, 22, 9, 10);

	//The top bar past the pages and the title act as a title bar
	DragArea(nMainX, y, nMainW, TopH);
	DragArea(x, y, SidebarW, 55);
}

//Sections under their headings down a lighter sidebar, your Steam avatar and name on a card under them, the pages in a bar over two columns
void CFeatures_Menu::DesignHolia()
{
	constexpr int SidebarW = 160;
	constexpr int ItemH = 28;
	constexpr int BarH = 36;  //The pages
	constexpr int CardH = 37; //Your avatar and name
	constexpr int AvatarR = 13;
	constexpr int Margin = 10;
	constexpr int WindowR = 8;
	constexpr int TitleSpacing = 3;
	static const Color clrDim = { 65, 65, 65, 255 }; //Sections that aren't picked

	const int x = m_nX, y = m_nY, w = m_nW, h = m_nH;
	const int nMainX = x + SidebarW + 1;
	const int nMainW = x + w - nMainX;
	const std::vector<Section_t>& vecSections = GetSections();

	//A thin edge around it all, the sidebar lighter than the rest
	RoundedRectR(x, y, w, h, Theme::Line, WindowR);
	RoundedRectR(x + 1, y + 1, w - 2, h - 2, Theme::Background, WindowR - 1);
	RoundedRectR(x + 1, y + 1, SidebarW - 1, h - 2, Theme::Panel, WindowR - 1);
	G::Draw.Rect(x + WindowR, y + 1, SidebarW - WindowR, h - 2, Theme::Panel);
	G::Draw.Rect(x + SidebarW, y + 1, 1, h - 2, Theme::Line);

	//The title, its letters spaced out
	{
		const char* const szTitle = "NITROGEN";
		int nTitleW = -TitleSpacing;

		for (const char* p = szTitle; *p; p++)
		{
			const char szLetter[2] = { *p, '\0' };
			nTitleW += TextWidth(EFonts::MENU_TITLE, szLetter) + TitleSpacing;
		}

		int nLetterX = x + ((SidebarW - nTitleW) / 2);

		for (const char* p = szTitle; *p; p++)
		{
			const char szLetter[2] = { *p, '\0' };

			Text(EFonts::MENU_TITLE, nLetterX, y + 44, Theme::Accent, TXT_CENTERY, szLetter);
			nLetterX += TextWidth(EFonts::MENU_TITLE, szLetter) + TitleSpacing;
		}
	}

	//Sections down the sidebar under their headings, the picked one on a soft patch with a mauve edge
	const std::vector<NavRow_t> vecRows = CategoryRows(y + 88, 24, 38, 30);

	for (const NavRow_t& Row : vecRows)
	{
		if (Row.m_nSection != -1)
			m_vecTabs.push_back({ x + 12, Row.y - (ItemH / 2), SidebarW - 24, ItemH, Row.m_nSection, -1 });
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			SelectSection(Tab.m_nSection);
	}

	for (const NavRow_t& Row : vecRows)
	{
		if (Row.m_nSection == -1)
		{
			Text(EFonts::MENU_ITEM, x + 12, Row.y, Theme::TextMuted, TXT_CENTERY, Row.m_szHeading);
			continue;
		}

		const int nItemY = Row.y - (ItemH / 2);
		const bool bSelected = (Row.m_nSection == m_nSection);
		const Color clr = bSelected ? Theme::Text : (IsHovered(x + 12, nItemY, SidebarW - 24, ItemH) ? Theme::TextMuted : clrDim);

		if (bSelected)
		{
			RoundedRect(x + 14, nItemY, SidebarW - 26, ItemH, Theme::Separator);
			RoundedRectR(x + 12, nItemY + 4, 2, ItemH - 8, Theme::Accent, 1);
		}

		Icon(vecSections[Row.m_nSection].m_pIcon, x + 25, Row.y - 8, clr);
		Text(EFonts::MENU_BOLD, x + 52, Row.y, clr, TXT_CENTERY, vecSections[Row.m_nSection].m_szName);
	}

	//Your Steam avatar and name on a card at the bottom
	{
		const int nCardX = x + 8;
		const int nCardY = y + h - 10 - CardH;
		const int nCardW = SidebarW - 18;
		const int nAvatarX = nCardX + 7 + AvatarR;
		const int nAvatarY = nCardY + (CardH / 2);
		const int nAvatar = G::Avatars.GetLocal();

		RoundedRectR(nCardX, nCardY, nCardW, CardH, Theme::Line, Theme::Rounding);
		RoundedRectR(nCardX + 1, nCardY + 1, nCardW - 2, CardH - 2, Theme::Separator, Theme::Rounding - 1);

		if (nAvatar != -1)
			G::Draw.TextureCircle(nAvatarX, nAvatarY, AvatarR, 32, nAvatar);
		else
			RoundedRectR(nAvatarX - AvatarR, nAvatarY - AvatarR, AvatarR * 2, AvatarR * 2, Theme::ControlHot, AvatarR);

		const int nNameX = nAvatarX + AvatarR + 7;
		const std::wstring strName = FitText(EFonts::MENU_BOLD, G::Avatars.GetLocalName(), (nCardX + nCardW - 8) - nNameX);

		G::Draw.String(EFonts::MENU_BOLD, nNameX, nAvatarY, Theme::Text, TXT_CENTERY, L"%ls", strName.c_str());
	}

	//Pages of the picked section in a bar over the columns, the picked one marked like the picked section
	const Section_t& Section = vecSections[m_nSection];
	const int nPages = static_cast<int>(Section.m_vecPages.size());
	const int nBarX = nMainX + Margin;
	const int nBarY = y + 14;
	const int nBarW = nMainW - (Margin * 2);
	const size_t nFirstPage = m_vecTabs.size();
	{
		std::vector<int> vecWidths;
		int nTextW = 0;

		for (const Page_t& Page : Section.m_vecPages)
		{
			vecWidths.push_back(TextWidth(EFonts::MENU_ITEM, Page.m_szName));
			nTextW += vecWidths.back();
		}

		const int nPad = U::Math.Clamp(((nBarW - 12) - nTextW - (4 * (nPages - 1))) / nPages, 16, 30);
		int nX = nBarX + 6;

		for (int n = 0; n < nPages; n++)
		{
			m_vecTabs.push_back({ nX, nBarY + 4, vecWidths[n] + nPad, BarH - 8, m_nSection, n });
			nX += vecWidths[n] + nPad + 4;
		}

		RoundedRectR(nBarX, nBarY, nBarW, BarH, Theme::Line, Theme::Rounding);
		RoundedRectR(nBarX + 1, nBarY + 1, nBarW - 2, BarH - 2, Theme::Group, Theme::Rounding - 1);
	}

	for (size_t n = nFirstPage; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];

		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			m_nPage = Tab.m_nPage;
	}

	for (size_t n = nFirstPage; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];
		const bool bSelected = (Tab.m_nPage == m_nPage);
		const Color clr = bSelected ? Theme::Text : (IsHovered(Tab.x, Tab.y, Tab.w, Tab.h) ? Theme::TextHot : Theme::TextMuted);

		if (bSelected)
		{
			RoundedRect(Tab.x, Tab.y, Tab.w, Tab.h, Theme::Separator);
			RoundedRectR(Tab.x - 2, Tab.y + 4, 2, Tab.h - 8, Theme::Accent, 1);
		}

		Text(EFonts::MENU_ITEM, Tab.x + (Tab.w / 2), Tab.y + (Tab.h / 2), clr, TXT_CENTERXY, Section.m_vecPages[Tab.m_nPage].m_szName);
	}

	BeginPage(nBarX, nBarY + BarH + 10, nBarW, y + h - 14, 28, 14, 10);

	//The title and the bar past the pages act as a title bar
	DragArea(x, y, SidebarW, 70);
	DragArea(nBarX, nBarY, nBarW, BarH);
}

//Sections under one heading down a dark sidebar, the picked one filled blue, your Steam avatar and name at the bottom, the pages along a top bar over rounded panels
void CFeatures_Menu::DesignCobalt()
{
	constexpr int SidebarW = 180;
	constexpr int TopH = 60;  //A line under it, then a soft fade
	constexpr int FadeH = 40;
	constexpr int ItemH = 30;
	constexpr int ItemStep = 40;
	constexpr int TabH = 30;
	constexpr int AvatarS = 30;
	constexpr int Margin = 20;
	static const Color clrAvatar = { 51, 53, 57, 255 }; //Until Steam has your avatar

	const int x = m_nX, y = m_nY, w = m_nW, h = m_nH;
	const int r = Theme::Rounding;
	const int nMainX = x + SidebarW + 1;
	const int nMainW = x + w - nMainX;
	const std::vector<Section_t>& vecSections = GetSections();

	//The sidebar is only round at the window's corners, the top bar over the rest fades into it
	RoundedRect(x, y, w, h, Theme::Background);
	RoundedRect(x, y, SidebarW, h, Theme::Panel);
	G::Draw.Rect(x + r, y, SidebarW - r, h, Theme::Panel);
	G::Draw.Rect(x + SidebarW, y, 1, h, Theme::Separator);
	RoundedRect(nMainX, y, nMainW, TopH, Theme::Group, true, false);
	G::Draw.Rect(nMainX, y, r, TopH, Theme::Group);
	G::Draw.Rect(nMainX, y + TopH, nMainW, 1, Theme::Separator);
	G::Draw.GradientRect(nMainX, y + TopH + 1, x + w, y + TopH + 1 + FadeH, Theme::Group, Theme::Background, false);

	//The title where the logo was
	Text(EFonts::MENU_LOGO, x + (SidebarW / 2), y + 28, Theme::Accent, TXT_CENTERXY, "NITROGEN");
	Text(EFonts::MENU_SMALL, x + 15, y + 56, g_clrCobaltHeading, TXT_CENTERY, "NAVIGATION");

	//Sections down the sidebar, the picked one filled blue
	for (int n = 0; n < static_cast<int>(vecSections.size()); n++)
		m_vecTabs.push_back({ x + 15, y + 85 + (n * ItemStep) - (ItemH / 2), SidebarW - 30, ItemH, n, -1 });

	for (const Tab_t& Tab : m_vecTabs)
	{
		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			SelectSection(Tab.m_nSection);
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		const bool bSelected = (Tab.m_nSection == m_nSection);
		const Color clr = bSelected ? Theme::Text : (IsHovered(Tab.x, Tab.y, Tab.w, Tab.h) ? Theme::TextHot : Theme::TextMuted);
		const int nMidY = Tab.y + (Tab.h / 2);

		if (bSelected)
			RoundedRect(Tab.x, Tab.y, Tab.w, Tab.h, Theme::Accent);

		Icon(vecSections[Tab.m_nSection].m_pIcon, x + 26, nMidY - 8, clr);
		Text(EFonts::MENU_ITEM, x + 48, nMidY, clr, TXT_CENTERY, vecSections[Tab.m_nSection].m_szName);
	}

	//Your Steam avatar, a little rounded off, and name at the bottom
	{
		const int nAvatarX = x + 20;
		const int nAvatarY = y + h - 50;
		const int nAvatar = G::Avatars.GetLocal();

		if (nAvatar != -1)
		{
			G::Draw.TextureID(nAvatarX, nAvatarY, AvatarS, nAvatar);

			//Corners in the sidebar color
			for (int nCorner = 0; nCorner < 4; nCorner++)
			{
				const int nCornerX = (nCorner & 1) ? (nAvatarX + AvatarS - 1) : nAvatarX;
				const int nCornerY = (nCorner & 2) ? (nAvatarY + AvatarS - 1) : nAvatarY;
				const int nStepX = (nCorner & 1) ? -1 : 1;
				const int nStepY = (nCorner & 2) ? -1 : 1;

				G::Draw.Rect((nStepX > 0) ? nCornerX : (nCornerX - 1), nCornerY, 2, 1, Theme::Panel);
				G::Draw.Rect(nCornerX, nCornerY + nStepY, 1, 1, Theme::Panel);
			}
		}
		else
		{
			RoundedRectR(nAvatarX, nAvatarY, AvatarS, AvatarS, clrAvatar, 3);
		}

		const int nNameX = nAvatarX + AvatarS + 10;
		const std::wstring strName = FitText(EFonts::MENU_ITEM, G::Avatars.GetLocalName(), (x + SidebarW - 12) - nNameX);

		G::Draw.String(EFonts::MENU_ITEM, nNameX, nAvatarY + (AvatarS / 2), Theme::Text, TXT_CENTERY, L"%ls", strName.c_str());
	}

	//Pages of the picked section along the top bar, filled blue like the picked section
	const Section_t& Section = vecSections[m_nSection];
	const int nPages = static_cast<int>(Section.m_vecPages.size());
	const int nTabsX = nMainX + Margin;
	const size_t nFirstPage = m_vecTabs.size();
	{
		std::vector<int> vecWidths;
		int nTextW = 0;

		for (const Page_t& Page : Section.m_vecPages)
		{
			vecWidths.push_back(TextWidth(EFonts::MENU_ITEM, Page.m_szName));
			nTextW += vecWidths.back();
		}

		const int nPad = U::Math.Clamp(((nMainW - (Margin * 2)) - nTextW - (6 * (nPages - 1))) / nPages, 20, 28);
		int nX = nTabsX;

		for (int n = 0; n < nPages; n++)
		{
			m_vecTabs.push_back({ nX, y + ((TopH - TabH) / 2), vecWidths[n] + nPad, TabH, m_nSection, n });
			nX += vecWidths[n] + nPad + 6;
		}
	}

	for (size_t n = nFirstPage; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];

		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			m_nPage = Tab.m_nPage;
	}

	for (size_t n = nFirstPage; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];
		const bool bSelected = (Tab.m_nPage == m_nPage);
		const Color clr = bSelected ? Theme::Text : (IsHovered(Tab.x, Tab.y, Tab.w, Tab.h) ? Theme::TextHot : Theme::TextMuted);

		if (bSelected)
			RoundedRect(Tab.x, Tab.y, Tab.w, Tab.h, Theme::Accent);

		Text(EFonts::MENU_ITEM, Tab.x + (Tab.w / 2), Tab.y + (Tab.h / 2), clr, TXT_CENTERXY, Section.m_vecPages[Tab.m_nPage].m_szName);
	}

	BeginPage(nMainX + Margin, y + TopH + Margin, nMainW - (Margin * 2), y + h - Margin, 30, 16, 12);

	//The top bar past the pages and the title act as a title bar
	DragArea(nMainX, y, nMainW, TopH);
	DragArea(x, y, SidebarW, 45);
}

//The sections in hexagons beside the window, the title written down the window's left side around a logo, the pages along the top
void CFeatures_Menu::DesignSynthetic()
{
	using namespace SyntheticLayout;

	constexpr int StripW = 100;
	constexpr int Margin = 14;
	constexpr int PageRowH = 34;
	static const Color clrHex = { 24, 23, 31, 255 };
	static const Color clrHexHot = { 28, 27, 37, 255 };
	static const Color clrHexPicked = { 32, 32, 44, 255 };
	static const Color clrHexIcon = { 61, 61, 85, 255 };
	static const char* const szLetters[] = { "N", "I", "T", "R", "O", "G", "E", "N" };
	static const int nFade[] = { 100, 80, 62, 40, 34, 25, 16, 10 }; //In %, going away from the logo

	const int x = m_nX, y = m_nY, h = m_nH;
	const int nWinX = x + WindowX;
	const int nWinW = m_nW - WindowX;
	const int nPanelX = nWinX + StripW;
	const int nPanelY = y + Margin;
	const int nPanelW = nWinW - StripW - Margin;
	const int nPanelH = h - (Margin * 2);
	const std::vector<Section_t>& vecSections = GetSections();

	//The window with a faint edge, the page on a darker panel right of the strip
	RoundedRectR(nWinX, y, nWinW, h, Theme::Separator, Theme::Rounding + 2);
	RoundedRectR(nWinX + 1, y + 1, nWinW - 2, h - 2, Theme::Panel, Theme::Rounding + 1);
	RoundedRectR(nPanelX, nPanelY, nPanelW, nPanelH, Theme::Line, Theme::Rounding);
	RoundedRectR(nPanelX + 1, nPanelY + 1, nPanelW - 2, nPanelH - 2, Theme::Background, Theme::Rounding - 1);

	//A lilac hexagon in the middle of the strip, the title reading away from it both ways and fading out
	{
		const int nLogoX = nWinX + (StripW / 2);
		const int nLogoY = y + (h / 2);

		Hexagon(nLogoX, nLogoY, 22, Theme::Accent);
		Hexagon(nLogoX, nLogoY, 19, Theme::Panel);
		Text(EFonts::MENU_BOLD, nLogoX, nLogoY, Theme::Accent, TXT_CENTERXY, "N");

		for (int n = 0; n < 8; n++)
		{
			const Color clr = Mix(Theme::Panel, Theme::Accent, nFade[n], 100);

			Text(EFonts::MENU_ITEM, nLogoX, nLogoY - 46 - (n * 17), clr, TXT_CENTERXY, szLetters[n]);
			Text(EFonts::MENU_ITEM, nLogoX, nLogoY + 46 + (n * 17), clr, TXT_CENTERXY, szLetters[n]);
		}
	}

	//The sections in rows of three and two set in between, the picked one lighter with a lilac icon
	{
		int nRow = 0, nInRow = 0;

		for (int n = 0; n < static_cast<int>(vecSections.size()); n++)
		{
			const int nMidX = x + (HexW / 2) + ((nRow % 2) ? (HexStepX / 2) : 0) + (nInRow * HexStepX);
			const int nMidY = y + HexR + (nRow * HexStepY);

			m_vecTabs.push_back({ nMidX - (HexW / 2), nMidY - (HexR - 6), HexW, (HexR - 6) * 2, n, -1 });

			if (++nInRow == ((nRow % 2) ? (HexPerRow - 1) : HexPerRow))
			{
				nRow++;
				nInRow = 0;
			}
		}
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			SelectSection(Tab.m_nSection);
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		const bool bSelected = (Tab.m_nSection == m_nSection);
		const bool bHovered = IsHovered(Tab.x, Tab.y, Tab.w, Tab.h);
		const int nMidX = Tab.x + (Tab.w / 2);
		const int nMidY = Tab.y + (Tab.h / 2);

		Hexagon(nMidX, nMidY, HexR, bSelected ? clrHexPicked : (bHovered ? clrHexHot : clrHex));
		Icon(vecSections[Tab.m_nSection].m_pIcon, nMidX - 8, nMidY - 8, bSelected ? Theme::Accent : (bHovered ? Theme::TextHot : clrHexIcon));
	}

	//The section's name, then its pages, the picked one white over a lilac line
	const Section_t& Section = vecSections[m_nSection];
	const int nRowY = nPanelY + 1;
	const int nRowMid = nRowY + (PageRowH / 2);
	const int nNameW = TextWidth(EFonts::MENU_BOLD, Section.m_szName);
	const size_t nFirstPage = m_vecTabs.size();

	Text(EFonts::MENU_BOLD, nPanelX + Margin, nRowMid, Theme::Text, TXT_CENTERY, Section.m_szName);
	RoundedRectR(nPanelX + Margin + nNameW + 10, nRowMid - 2, 4, 4, Theme::TextMuted, 2);

	{
		int nTabX = nPanelX + Margin + nNameW + 22;

		for (int n = 0; n < static_cast<int>(Section.m_vecPages.size()); n++)
		{
			const int nTabW = TextWidth(EFonts::MENU_ITEM, Section.m_vecPages[n].m_szName) + 16;

			m_vecTabs.push_back({ nTabX, nRowY, nTabW, PageRowH, m_nSection, n });
			nTabX += nTabW + 4;
		}
	}

	for (size_t n = nFirstPage; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];

		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			m_nPage = Tab.m_nPage;
	}

	for (size_t n = nFirstPage; n < m_vecTabs.size(); n++)
	{
		const Tab_t& Tab = m_vecTabs[n];
		const bool bSelected = (Tab.m_nPage == m_nPage);
		const Color clr = bSelected ? Theme::Text : (IsHovered(Tab.x, Tab.y, Tab.w, Tab.h) ? Theme::TextHot : Theme::TextMuted);

		Text(EFonts::MENU_ITEM, Tab.x + (Tab.w / 2), nRowMid, clr, TXT_CENTERXY, Section.m_vecPages[Tab.m_nPage].m_szName);

		if (bSelected)
			RoundedRectR(Tab.x + 8, nRowY + PageRowH - 6, Tab.w - 16, 2, Theme::Accent, 1);
	}

	BeginPage(nPanelX + Margin, nRowY + PageRowH + 6, nPanelW - (Margin * 2), nPanelY + nPanelH - Margin, 28, 12, 10);

	//The strip and the space over the panel act as a title bar
	DragArea(nWinX, y, StripW, h);
	DragArea(nPanelX, y, nPanelW, Margin);
}

//Small tabs along the top, the pages in a box down the left, a footer line
void CFeatures_Menu::DesignSakura()
{
	constexpr int HeaderH = 24; //Under the frame's edge
	constexpr int FooterH = 25;
	constexpr int ListW = 110;
	constexpr int Margin = 9;
	constexpr int Gap = 10;
	constexpr int PageH = 22;
	constexpr int PageStep = 25;
	static const Color clrPageFade = { 19, 19, 19, 255 };

	const int x = m_nX, y = m_nY, w = m_nW, h = m_nH;
	const int nLineY = y + 1 + HeaderH;
	const int nFooterY = y + h - 2 - FooterH;
	const int nBoxX = x + Margin;
	const int nBoxY = nLineY + Gap;
	const int nBoxH = (nFooterY - Gap - 1) - nBoxY;
	const std::vector<Section_t>& vecSections = GetSections();

	//A black frame with a thin edge
	RoundedRect(x, y, w, h, Theme::Panel);
	G::Draw.OutlinedRect(x + 1, y + 1, w - 2, h - 2, Theme::Line);

	Text(EFonts::MENU_ITEM, x + Margin, y + 1 + (HeaderH / 2), Theme::Accent, TXT_CENTERY, "NITROGEN");

	//The sections as small tabs, the picked one boxed in under a pink line and open to the page
	const int nTabsX = x + Margin + TextWidth(EFonts::MENU_ITEM, "NITROGEN") + 24;
	int nTabsEnd = nTabsX;

	for (int n = 0; n < static_cast<int>(vecSections.size()); n++)
	{
		const int nTabW = TextWidth(EFonts::MENU_ITEM, vecSections[n].m_szName) + 14;

		m_vecTabs.push_back({ nTabsEnd, y + 1, nTabW, HeaderH, n, -1 });
		nTabsEnd += nTabW + 6;
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		if (IsClicked(Tab.x, Tab.y, Tab.w, Tab.h))
			SelectSection(Tab.m_nSection);
	}

	//The line under the tabs stops at the picked one and turns pink towards the right
	{
		const Tab_t& Picked = m_vecTabs[m_nSection];
		const int nPickedEnd = Picked.x + Picked.w;
		const int nFadeX = U::Math.Max(nPickedEnd, x + (w / 2));

		G::Draw.Rect(x + 1, nLineY, Picked.x - (x + 1), 1, Theme::Line);
		G::Draw.Rect(nPickedEnd, nLineY, nFadeX - nPickedEnd, 1, Theme::Line);
		G::Draw.GradientRect(nFadeX, nLineY, x + w - 1, nLineY + 1, Theme::Line, Theme::Accent, true);
	}

	for (const Tab_t& Tab : m_vecTabs)
	{
		const bool bSelected = (Tab.m_nSection == m_nSection);
		const Color clr = bSelected ? Theme::Accent : (IsHovered(Tab.x, Tab.y, Tab.w, Tab.h) ? Theme::TextHot : Theme::TextMuted);

		if (bSelected)
		{
			G::Draw.Rect(Tab.x, Tab.y, 1, Tab.h + 1, Theme::Line);
			G::Draw.Rect(Tab.x + Tab.w - 1, Tab.y, 1, Tab.h + 1, Theme::Line);
			G::Draw.Rect(Tab.x + 2, Tab.y + 1, Tab.w - 4, 1, Theme::Accent);
			G::Draw.Rect(Tab.x + 1, Tab.y + 1, 1, 1, Mix(Theme::Line, Theme::Accent, 1, 2));
			G::Draw.Rect(Tab.x + Tab.w - 2, Tab.y + 1, 1, 1, Mix(Theme::Line, Theme::Accent, 1, 2));
		}

		Text(EFonts::MENU_ITEM, Tab.x + (Tab.w / 2), Tab.y + (Tab.h / 2) + 1, clr, TXT_CENTERXY, vecSections[Tab.m_nSection].m_szName);
	}

	//The pages in a box down the left, each on a soft fade with a mark in front, the picked one pink
	const Section_t& Section = vecSections[m_nSection];
	const int nPages = static_cast<int>(Section.m_vecPages.size());

	G::Draw.OutlinedRect(nBoxX, nBoxY, ListW, nBoxH, Theme::Line);

	for (int n = 0; n < nPages; n++)
	{
		const int nPageY = nBoxY + 11 + (n * PageStep);

		m_vecTabs.push_back({ nBoxX + 12, nPageY, ListW - 16, PageH, m_nSection, n });

		if (IsClicked(nBoxX + 12, nPageY, ListW - 16, PageH))
			m_nPage = n;
	}

	for (int n = 0; n < nPages; n++)
	{
		const int nPageX = nBoxX + 12;
		const int nPageY = nBoxY + 11 + (n * PageStep);
		const bool bSelected = (n == m_nPage);
		const Color clr = bSelected ? Theme::Accent : (IsHovered(nPageX, nPageY, ListW - 16, PageH) ? Theme::TextHot : Theme::TextMuted);

		G::Draw.GradientRect(nPageX, nPageY, nPageX + ListW - 16, nPageY + PageH, clrPageFade, Theme::Panel, true);
		G::Draw.Rect(nPageX, nPageY, 2, PageH, bSelected ? Theme::Accent : Mix(Theme::Panel, Theme::Accent, 2, 5));
		Text(EFonts::MENU_ITEM, nPageX + 10, nPageY + (PageH / 2), clr, TXT_CENTERY, Section.m_vecPages[n].m_szName);
	}

	//The footer: the menu key on the left, the game on the right
	{
		const int nMidY = nFooterY + 13;
		const std::string strKey = GetKeyName(Vars::Menu.m_nKey);

		G::Draw.Rect(x + 1, nFooterY, w - 2, 1, Theme::Line);
		Text(EFonts::MENU_ITEM, x + Margin, nMidY, Theme::TextMuted, TXT_CENTERY, "Show / hide:");
		Text(EFonts::MENU_ITEM, x + Margin + TextWidth(EFonts::MENU_ITEM, "Show / hide:") + 4, nMidY, Theme::Accent, TXT_CENTERY, strKey.c_str());
		Text(EFonts::MENU_ITEM, x + w - Margin, nMidY, Theme::Accent, TXT_LEFT | TXT_CENTERY, "Left 4 Dead");
	}

	const int nGroupsX = nBoxX + ListW + Gap;

	BeginPage(nGroupsX, nBoxY, (x + w - 10) - nGroupsX, nBoxY + nBoxH, 20, 11, 10);

	//The title, the header past the tabs and the footer act as a title bar
	DragArea(x, y, nTabsX - x, HeaderH + 1);
	DragArea(nTabsEnd, y, (x + w) - nTabsEnd, HeaderH + 1);
	DragArea(x, nFooterY, w, h - (nFooterY - y));
}

std::vector<CFeatures_Menu::NavRow_t> CFeatures_Menu::CategoryRows(int y, int nToItem, int nItemStep, int nToHeading) const
{
	const std::vector<Section_t>& vecSections = GetSections();
	std::vector<NavRow_t> vecRows;

	for (int n = 0; n < static_cast<int>(vecSections.size()); n++)
	{
		const char* const szCategory = vecSections[n].m_szCategory;

		//A heading wherever the category changes
		if (n == 0 || ::strcmp(szCategory, vecSections[n - 1].m_szCategory) != 0)
		{
			if (n > 0)
				y += nToHeading;

			vecRows.push_back({ y, -1, szCategory });
			y += nToItem;
		}
		else
		{
			y += nItemStep;
		}

		vecRows.push_back({ y, n, nullptr });
	}

	return vecRows;
}

void CFeatures_Menu::SelectSection(int nSection)
{
	if (nSection != m_nSection)
	{
		m_nSection = nSection;
		m_nPage = 0;
	}

	//So the Nitrogen sidebar has it open after a design change
	m_nExpanded = nSection;
}

void CFeatures_Menu::DragArea(int x, int y, int w, int h)
{
	if (!IsClicked(x, y, w, h))
		return;

	m_pActive = this;
	m_nDragX = m_nMouseX - m_nX;
	m_nDragY = m_nMouseY - m_nY;
}

void CFeatures_Menu::Sidebar()
{
	using namespace Layout;

	const Color clrAccent = Theme::Accent;

	RoundedRect(m_nX, m_nY, SidebarW, TotalH, Theme::Panel);
	Text(EFonts::MENU_LOGO, m_nX + (SidebarW / 2), m_nY + 20, clrAccent, TXT_CENTERXY, "NITROGEN");
	G::Draw.Rect(m_nX, m_nY + HeaderH - 2, SidebarW, 2, clrAccent);

	const std::vector<Section_t>& vecSections = GetSections();
	int y = m_nY + HeaderH;

	for (int n = 0; n < static_cast<int>(vecSections.size()); n++)
	{
		const Section_t& Section = vecSections[n];
		const bool bDropdown = (Section.m_vecPages.size() > 1u);

		if (IsClicked(m_nX, y, SidebarW, NavRowH))
		{
			if (bDropdown && n == m_nExpanded)
			{
				m_nExpanded = -1;
			}
			else
			{
				m_nExpanded = n;

				if (n != m_nSection)
				{
					m_nSection = n;
					m_nPage = 0;
				}
			}
		}

		const bool bExpanded = (bDropdown && n == m_nExpanded);
		const Color clrSection = (n == m_nSection) ? Theme::Text : (IsHovered(m_nX, y, SidebarW, NavRowH) ? Theme::TextHot : Theme::TextMuted);

		Icon(Section.m_pIcon, m_nX + 13, y + 12, clrSection);
		Text(EFonts::MENU_NAV, m_nX + 40, y + (NavRowH / 2), clrSection, TXT_CENTERY, Section.m_szName);

		if (bDropdown)
			Icon(bExpanded ? MenuIcons::ChevronUp : MenuIcons::ChevronDown, m_nX + SidebarW - 29, y + 12, Theme::Text);

		y += NavRowH;

		if (bExpanded)
		{
			y -= 4;

			for (int nPage = 0; nPage < static_cast<int>(Section.m_vecPages.size()); nPage++)
			{
				if (IsClicked(m_nX, y, SidebarW, NavPageH))
				{
					m_nSection = n;
					m_nPage = nPage;
				}

				const bool bSelected = (n == m_nSection && nPage == m_nPage);
				const Color clrPage = bSelected ? clrAccent : (IsHovered(m_nX, y, SidebarW, NavPageH) ? Theme::TextHot : Theme::TextMuted);

				Text(EFonts::MENU_ITEM, m_nX + 40, y + (NavPageH / 2), clrPage, TXT_CENTERY, Section.m_vecPages[nPage].m_szName);
				y += NavPageH;
			}

			y += 6;
		}

		G::Draw.Rect(m_nX + 14, y, SidebarW - 28, 1, Theme::Separator);
	}

	const int nFooterY = m_nY + TotalH - HeaderH;

	G::Draw.Rect(m_nX, nFooterY, SidebarW, 1, Theme::Line);
	Text(EFonts::MENU_ITEM, m_nX + 14, nFooterY + (HeaderH / 2), Theme::Text, TXT_CENTERY, "Show / hide");
	Text(EFonts::MENU_ITEM, m_nX + SidebarW - 14, nFooterY + (HeaderH / 2), Theme::TextMuted, TXT_LEFT | TXT_CENTERY, GetKeyName(Vars::Menu.m_nKey).c_str());
}

void CFeatures_Menu::Content()
{
	using namespace Layout;

	const Color clrAccent = Theme::Accent;
	const Section_t& Section = GetSections()[m_nSection];
	const Page_t& Page = Section.m_vecPages[m_nPage];
	const int x = m_nX + SidebarW + Gap;

	RoundedRect(x, m_nY, ContentW, TotalH, Theme::Background);
	RoundedRect(x, m_nY, ContentW, HeaderH - 2, Theme::Panel, true, false); //Square where it meets the accent line
	G::Draw.Rect(x, m_nY + HeaderH - 2, ContentW, 2, clrAccent);

	Icon(Section.m_pIcon, x + 13, m_nY + 12, Theme::Text);

	if (Section.m_vecPages.size() > 1u)
	{
		int w = 0, h = 0;
		G::Draw.GetTextSize(EFonts::MENU_NAV, Section.m_szName, w, h);

		Text(EFonts::MENU_NAV, x + 40, m_nY + 20, Theme::TextMuted, TXT_CENTERY, Section.m_szName);
		Icon(MenuIcons::ChevronRight, x + 40 + w + 2, m_nY + 12, Theme::Text);
		Text(EFonts::MENU_NAV, x + 40 + w + 21, m_nY + 20, clrAccent, TXT_CENTERY, Page.m_szName);
	}
	else
	{
		Text(EFonts::MENU_NAV, x + 40, m_nY + 20, clrAccent, TXT_CENTERY, Page.m_szName);
	}

	BeginPage(x + GroupMargin, m_nY + HeaderH + GroupMargin, ContentW - (GroupMargin * 2), m_nY + TotalH - GroupMargin, GroupHeaderH, 11, 10);
}

void CFeatures_Menu::BeginPage(int x, int y, int w, int nBottom, int nHeaderH, int nColumnGap, int nRowGap)
{
	m_nGroupW = (w - nColumnGap) / 2;
	m_nColumnX[0] = x;
	m_nColumnX[1] = x + w - m_nGroupW;
	m_nColumnY[0] = m_nColumnY[1] = y;
	m_nContentBottom = nBottom;
	m_nGroupHeaderH = nHeaderH;
	m_nGroupGap = nRowGap;

	const Page_t& Page = GetSections()[m_nSection].m_vecPages[m_nPage];
	(this->*Page.m_pfDraw)();
}

void CFeatures_Menu::BeginGroup(const char* szTitle, int nColumn, int nContentH)
{
	using namespace Layout;

	const int x = m_nColumnX[nColumn];
	const int y = m_nColumnY[nColumn];
	const int w = m_nGroupW;
	const int nHeaderH = m_nGroupHeaderH;

	//One that fills the rest never gets squashed to nothing, so a page that doesn't fit shows up in the tests
	const int h = nContentH ? (nHeaderH + nContentH + 18) : U::Math.Max(m_nContentBottom - y, nHeaderH + 40);

	switch (GetDesign())
	{
		case Vars::DESIGN_MONOLITH:
		{
			G::Draw.Rect(x, y, w, h, Theme::Group);
			G::Draw.Rect(x, y, w, nHeaderH - 1, Theme::GroupHeader);
			G::Draw.Rect(x, y + nHeaderH - 1, w, 1, Theme::Accent);
			Text(EFonts::MENU_BOLD, x + 8, y + ((nHeaderH - 1) / 2), Theme::Text, TXT_CENTERY, szTitle);
			break;
		}
		case Vars::DESIGN_EV0M:
		{
			RoundedRect(x, y, w, h, Theme::Separator);
			RoundedRect(x + 1, y + 1, w - 2, h - 2, Theme::Group);
			RoundedRect(x + 1, y + 1, w - 2, nHeaderH - 2, Theme::GroupHeader, true, false);
			G::Draw.Rect(x + 1, y + nHeaderH - 1, w - 2, 1, Theme::Separator);
			Text(EFonts::MENU_ITEM, x + 12, y + (nHeaderH / 2), Theme::TextHot, TXT_CENTERY, ToUpper(szTitle).c_str());
			break;
		}
		case Vars::DESIGN_PRIMORDIAL:
		{
			//A dark edge around a frame in the header color, a pink line under the title
			RoundedRect(x - 1, y - 1, w + 2, h + 2, Theme::Separator);
			RoundedRect(x, y, w, h, Theme::GroupHeader);
			RoundedRect(x + 1, y + nHeaderH, w - 2, h - nHeaderH - 1, Theme::Group, false, true);
			G::Draw.Rect(x, y + nHeaderH - 1, w, 1, Theme::Accent);
			Text(EFonts::MENU_ITEM, x + 8, y + ((nHeaderH - 1) / 2), Theme::Text, TXT_CENTERY, szTitle);
			break;
		}
		case Vars::DESIGN_PANDORA:
		{
			//No header band, just the title in the accent color
			RoundedRect(x, y, w, h, Theme::Group);
			Text(EFonts::MENU_ITEM, x + 10, y + 15, Theme::Accent, TXT_CENTERY, szTitle);
			break;
		}
		case Vars::DESIGN_GILA:
		{
			//A flat box, its title in small grey capitals over a line
			RoundedRect(x, y, w, h, Theme::Group);
			Text(EFonts::MENU_SMALL, x + 10, y + 17, g_clrGilaDim, TXT_CENTERY, ToUpper(szTitle).c_str());
			G::Draw.Rect(x, y + nHeaderH - 1, w, 1, Theme::Line);
			break;
		}
		case Vars::DESIGN_NEVERLOSE:
		{
			//The title sits over a bordered box
			Text(EFonts::MENU_ITEM, x + 12, y + nHeaderH - 14, Theme::TextMuted, TXT_CENTERY, szTitle);
			RoundedRect(x, y + nHeaderH, w, h - nHeaderH, Theme::Line);
			RoundedRect(x + 1, y + nHeaderH + 1, w - 2, h - nHeaderH - 2, Theme::Group);
			break;
		}
		case Vars::DESIGN_HOLIA:
		{
			//A bordered box, its title in grey
			RoundedRectR(x, y, w, h, Theme::Line, Theme::Rounding);
			RoundedRectR(x + 1, y + 1, w - 2, h - 2, Theme::Group, Theme::Rounding - 1);
			Text(EFonts::MENU_ITEM, x + 10, y + 16, Theme::TextMuted, TXT_CENTERY, szTitle);
			break;
		}
		case Vars::DESIGN_COBALT:
		{
			//A rounder panel than the controls, with a thin edge, its title in small grey capitals
			RoundedRectR(x, y, w, h, Theme::Line, Theme::Rounding + 2);
			RoundedRectR(x + 1, y + 1, w - 2, h - 2, Theme::Group, Theme::Rounding + 1);
			Text(EFonts::MENU_SMALL, x + 12, y + 16, g_clrCobaltHeading, TXT_CENTERY, ToUpper(szTitle).c_str());
			break;
		}
		case Vars::DESIGN_SYNTHETIC:
		{
			//A softly rounded box with a faint edge, its title in grey
			RoundedRectR(x, y, w, h, Theme::Line, Theme::Rounding);
			RoundedRectR(x + 1, y + 1, w - 2, h - 2, Theme::Group, Theme::Rounding - 1);
			Text(EFonts::MENU_ITEM, x + 12, y + 15, Theme::TextMuted, TXT_CENTERY, szTitle);
			break;
		}
		case Vars::DESIGN_SAKURA:
		{
			//An outline, the title on a slightly lighter band
			G::Draw.OutlinedRect(x, y, w, h, Theme::Separator);
			G::Draw.Rect(x + 1, y + 1, w - 2, nHeaderH - 1, Theme::GroupHeader);
			G::Draw.Rect(x + 1, y + nHeaderH, w - 2, h - nHeaderH - 1, Theme::Group);
			Text(EFonts::MENU_ITEM, x + 6, y + (nHeaderH / 2), Theme::TextMuted, TXT_CENTERY, szTitle);
			break;
		}
		default:
		{
			RoundedRect(x, y, w, h, Theme::Group);
			RoundedRect(x, y, w, nHeaderH - 1, Theme::GroupHeader, true, false); //Square where it meets the line under it
			G::Draw.Rect(x, y + nHeaderH - 1, w, 1, Theme::Line);
			Text(EFonts::MENU_BOLD, x + GroupPad, y + (nHeaderH / 2), Theme::Text, TXT_CENTERY, szTitle);
			break;
		}
	}

	m_nColumnY[nColumn] += h + m_nGroupGap;

	m_nCurX = x + GroupPad;
	m_nCurY = y + nHeaderH + 9;
	m_nCurW = w - (GroupPad * 2);
}

#pragma endregion

#pragma region Widgets

void CFeatures_Menu::Checkbox(const char* szLabel, bool& bValue)
{
	constexpr int nSize = 18;

	if (IsClicked(m_nCurX, m_nCurY, m_nCurW, Layout::RowH))
		bValue = !bValue;

	const bool bHovered = IsHovered(m_nCurX, m_nCurY, m_nCurW, Layout::RowH);
	const int y = m_nCurY + ((Layout::RowH - nSize) / 2);
	const int nDesign = GetDesign();

	//Neverlose has a switch on the right, the label lighting up while it's on
	if (nDesign == Vars::DESIGN_NEVERLOSE)
	{
		constexpr int nSwitchW = 30;
		constexpr int nSwitchH = 16;
		static const Color clrOnEdge = { 31, 56, 124, 255 };
		static const Color clrOn = { 17, 34, 80, 255 };

		const int x = m_nCurX + m_nCurW - nSwitchW;
		const int nSwitchY = m_nCurY + ((Layout::RowH - nSwitchH) / 2);

		RoundedRectR(x, nSwitchY, nSwitchW, nSwitchH, bValue ? clrOnEdge : (bHovered ? Mix(Theme::InputBorder, Theme::TextMuted, 1, 4) : Theme::InputBorder), nSwitchH / 2);
		RoundedRectR(x + 1, nSwitchY + 1, nSwitchW - 2, nSwitchH - 2, bValue ? clrOn : Theme::Input, (nSwitchH / 2) - 1);
		RoundedRectR(bValue ? (x + nSwitchW - 14) : (x + 2), nSwitchY + 2, 12, 12, bValue ? Theme::Accent : Theme::TextMuted, 6);
		Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + (Layout::RowH / 2), bValue ? Theme::Text : Theme::TextMuted, TXT_CENTERY, szLabel);

		m_nCurY += Layout::RowH;
		return;
	}

	//Synthetic's is a switch on the right too, without an edge
	if (nDesign == Vars::DESIGN_SYNTHETIC)
	{
		constexpr int nSwitchW = 32;
		constexpr int nSwitchH = 18;
		static const Color clrOn = { 37, 36, 53, 255 };

		const int x = m_nCurX + m_nCurW - nSwitchW;
		const int nSwitchY = m_nCurY + ((Layout::RowH - nSwitchH) / 2);

		RoundedRectR(x, nSwitchY, nSwitchW, nSwitchH, bValue ? clrOn : (bHovered ? Theme::ControlHot : Theme::Input), nSwitchH / 2);
		RoundedRectR(bValue ? (x + nSwitchW - 15) : (x + 3), nSwitchY + 3, 12, 12, bValue ? Theme::Accent : Theme::InputBorder, 6);
		Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + (Layout::RowH / 2), bValue ? Theme::Text : Theme::TextMuted, TXT_CENTERY, szLabel);

		m_nCurY += Layout::RowH;
		return;
	}

	//Sakura's is a small square, pink while it's on
	if (nDesign == Vars::DESIGN_SAKURA)
	{
		constexpr int nBox = 8;
		const int nBoxY = m_nCurY + ((Layout::RowH - nBox) / 2);

		G::Draw.Rect(m_nCurX + 2, nBoxY, nBox, nBox, Theme::InputBorder);
		G::Draw.Rect(m_nCurX + 3, nBoxY + 1, nBox - 2, nBox - 2, bValue ? Theme::Accent : (bHovered ? Theme::Line : Theme::Input));
		Text(EFonts::MENU_ITEM, m_nCurX + 18, m_nCurY + (Layout::RowH / 2), bValue ? Theme::Text : Theme::TextMuted, TXT_CENTERY, szLabel);

		m_nCurY += Layout::RowH;
		return;
	}

	//Holia's box is an outline with a mauve tick, the label lighting up while it's on
	if (nDesign == Vars::DESIGN_HOLIA)
	{
		constexpr int nBox = 20;
		const int nBoxY = m_nCurY + ((Layout::RowH - nBox) / 2);

		RoundedRectR(m_nCurX, nBoxY, nBox, nBox, bHovered ? Theme::Line : Theme::Separator, 4);
		RoundedRectR(m_nCurX + 1, nBoxY + 1, nBox - 2, nBox - 2, Theme::Group, 3);

		if (bValue)
			Icon(MenuIcons::Check, m_nCurX + 2, nBoxY + 2, Theme::Accent);

		Text(EFonts::MENU_ITEM, m_nCurX + 26, m_nCurY + (Layout::RowH / 2), bValue ? Theme::Text : Theme::TextMuted, TXT_CENTERY, szLabel);

		m_nCurY += Layout::RowH;
		return;
	}

	//Gila's box is on the right
	const bool bRight = (nDesign == Vars::DESIGN_GILA);
	const int x = bRight ? (m_nCurX + m_nCurW - nSize) : m_nCurX;

	RoundedRect(x, y, nSize, nSize, bValue ? Theme::Accent : (bHovered ? Theme::Line : Theme::InputBorder));

	//Primordial's tick is dark on its light pink
	if (bValue)
		Icon(MenuIcons::Check, x + 1, y + 1, (nDesign == Vars::DESIGN_PRIMORDIAL) ? Theme::Group : Theme::Text);
	else
		RoundedRect(x + 1, y + 1, nSize - 2, nSize - 2, Theme::Input);

	Text(EFonts::MENU_ITEM, bRight ? m_nCurX : (m_nCurX + 24), m_nCurY + (Layout::RowH / 2), Theme::Text, TXT_CENTERY, szLabel);

	m_nCurY += Layout::RowH;
}

void CFeatures_Menu::Slider(const char* szLabel, int& nValue, int nMin, int nMax, bool bTenths)
{
	const int nMidY = m_nCurY + 33;
	const int nTrackX = m_nCurX + 24;
	const int nTrackW = m_nCurW - 48;
	const int nPlusX = m_nCurX + m_nCurW - 16;

	if (IsClicked(m_nCurX, nMidY - 8, 16, 16))
		nValue--;

	if (IsClicked(nPlusX, nMidY - 8, 16, 16))
		nValue++;

	if (IsClicked(nTrackX - 4, nMidY - 8, nTrackW + 8, 16))
		m_pActive = &nValue;

	if (m_pActive == &nValue)
	{
		const float flFraction = static_cast<float>(m_nMouseX - nTrackX) / static_cast<float>(nTrackW);
		nValue = nMin + static_cast<int>(::floorf(flFraction * static_cast<float>(nMax - nMin) + 0.5f));
	}

	nValue = U::Math.Clamp(nValue, nMin, nMax);

	char szValue[32] = { };

	//The other designs show the bare number
	const int nDesign = GetDesign();
	const bool bBrackets = (nDesign == Vars::DESIGN_NITROGEN);

	if (bTenths)
		sprintf_s(szValue, bBrackets ? "(%i.%i)" : "%i.%i", nValue / 10, nValue % 10);
	else
		sprintf_s(szValue, bBrackets ? "(%i)" : "%i", nValue);

	//Gila's label is white and its number grey, Holia's number is grey too, Neverlose puts the number in a box
	Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + 12, (nDesign == Vars::DESIGN_GILA) ? Theme::Text : Theme::TextMuted, TXT_CENTERY, szLabel);

	if (nDesign == Vars::DESIGN_NEVERLOSE)
	{
		const int nBoxW = U::Math.Max(TextWidth(EFonts::MENU_ITEM, szValue) + 12, 32);
		const int nBoxX = m_nCurX + m_nCurW - nBoxW;

		RoundedRect(nBoxX, m_nCurY + 2, nBoxW, 20, Theme::InputBorder);
		RoundedRect(nBoxX + 1, m_nCurY + 3, nBoxW - 2, 18, Theme::Input);
		Text(EFonts::MENU_ITEM, nBoxX + (nBoxW / 2), m_nCurY + 12, Theme::Text, TXT_CENTERXY, szValue);
	}
	else
	{
		Text(EFonts::MENU_ITEM, m_nCurX + m_nCurW, m_nCurY + 12, (nDesign == Vars::DESIGN_GILA) ? g_clrGilaDim : ((nDesign == Vars::DESIGN_HOLIA) ? Theme::TextMuted : Theme::Text), TXT_LEFT | TXT_CENTERY, szValue);
	}

	RoundedRect(m_nCurX, nMidY - 8, 16, 16, IsHovered(m_nCurX, nMidY - 8, 16, 16) ? Theme::ControlHot : Theme::Control);
	G::Draw.Rect(m_nCurX + 5, nMidY - 1, 6, 2, Theme::Text);

	RoundedRect(nPlusX, nMidY - 8, 16, 16, IsHovered(nPlusX, nMidY - 8, 16, 16) ? Theme::ControlHot : Theme::Control);
	G::Draw.Rect(nPlusX + 5, nMidY - 1, 6, 2, Theme::Text);
	G::Draw.Rect(nPlusX + 7, nMidY - 3, 2, 6, Theme::Text);

	const int nFilled = (nTrackW * (nValue - nMin)) / (nMax - nMin);

	switch (nDesign)
	{
		case Vars::DESIGN_PRIMORDIAL:
		{
			//A boxed track with a grey handle
			RoundedRect(nTrackX, nMidY - 5, nTrackW, 10, Theme::InputBorder);
			RoundedRect(nTrackX + 1, nMidY - 4, nTrackW - 2, 8, Theme::Input);
			G::Draw.Rect(nTrackX + 2, nMidY - 3, U::Math.Max(nFilled - 2, 0), 6, Theme::Accent);
			RoundedRectR(U::Math.Clamp(nTrackX + nFilled - 2, nTrackX, nTrackX + nTrackW - 4), nMidY - 5, 4, 10, { 160, 160, 160, 255 }, 1);
			break;
		}
		case Vars::DESIGN_PANDORA:
		{
			//A thin bordered track filled up to the value
			RoundedRect(nTrackX, nMidY - 4, nTrackW, 8, Theme::InputBorder);
			RoundedRect(nTrackX + 1, nMidY - 3, nTrackW - 2, 6, Theme::Input);
			RoundedRect(nTrackX, nMidY - 4, U::Math.Max(nFilled, 5), 8, Theme::Accent);
			break;
		}
		case Vars::DESIGN_GILA:
		{
			//A thick round track and a round handle
			static const Color clrFill = { 78, 79, 133, 255 };
			const int nKnobX = U::Math.Clamp(nTrackX + nFilled, nTrackX + 8, nTrackX + nTrackW - 8);

			RoundedRectR(nTrackX, nMidY - 5, nTrackW, 10, Theme::Input, 5);
			RoundedRectR(nTrackX, nMidY - 5, nKnobX - nTrackX, 10, clrFill, 5);
			RoundedRectR(nKnobX - 8, nMidY - 8, 16, 16, Theme::Accent, 8);
			break;
		}
		case Vars::DESIGN_NEVERLOSE:
		{
			//A thin track and a small round handle
			static const Color clrTrack = { 11, 18, 35, 255 };
			const int nKnobX = U::Math.Clamp(nTrackX + nFilled, nTrackX + 5, nTrackX + nTrackW - 5);

			RoundedRectR(nTrackX, nMidY - 2, nTrackW, 4, clrTrack, 2);
			RoundedRectR(nTrackX, nMidY - 2, nKnobX - nTrackX, 4, Theme::Accent, 2);
			RoundedRectR(nKnobX - 5, nMidY - 5, 10, 10, Theme::Accent, 5);
			break;
		}
		case Vars::DESIGN_HOLIA:
		{
			//A bordered box with a darker track inside, always showing a little of the fill
			const int nInnerW = nTrackW - 10;

			RoundedRectR(nTrackX, nMidY - 11, nTrackW, 22, Theme::Line, 4);
			RoundedRectR(nTrackX + 1, nMidY - 10, nTrackW - 2, 20, Theme::Group, 3);
			RoundedRectR(nTrackX + 5, nMidY - 6, nInnerW, 12, Theme::Background, 3);
			RoundedRectR(nTrackX + 5, nMidY - 6, U::Math.Max((nInnerW * (nValue - nMin)) / (nMax - nMin), 8), 12, Theme::Accent, 3);
			break;
		}
		case Vars::DESIGN_COBALT:
		{
			//A thin track and a small upright handle
			const int nKnobX = U::Math.Clamp(nTrackX + nFilled, nTrackX + 4, nTrackX + nTrackW - 4);

			RoundedRectR(nTrackX, nMidY - 2, nTrackW, 4, Theme::Input, 2);
			RoundedRectR(nTrackX, nMidY - 2, nKnobX - nTrackX, 4, Theme::Control, 2);
			RoundedRectR(nKnobX - 4, nMidY - 7, 8, 14, Theme::Accent, 2);
			break;
		}
		case Vars::DESIGN_SYNTHETIC:
		{
			//Ticks along a dark bar, lilac up to the value, growing brighter and taller around it
			static const Color clrBar = { 21, 21, 29, 255 };
			static const Color clrTickOn = { 45, 43, 74, 255 };
			static const Color clrTickOff = { 33, 33, 44, 255 };
			static const Color clrValue = { 118, 109, 210, 255 };
			const int nValueX = nTrackX + nFilled;

			RoundedRectR(nTrackX - 4, nMidY - 9, nTrackW + 8, 18, clrBar, 4);

			for (int nTickX = nTrackX; nTickX <= nTrackX + nTrackW; nTickX += 6)
			{
				const int nDistance = (nTickX > nValueX) ? (nTickX - nValueX) : (nValueX - nTickX);
				const int nNear = U::Math.Max(0, 30 - nDistance); //30 right at the value

				if (nDistance < 4)
					continue;

				const int nTickH = 6 + (nNear / 6);
				G::Draw.Rect(nTickX - 1, nMidY - (nTickH / 2), 2, nTickH, Mix((nTickX < nValueX) ? clrTickOn : clrTickOff, clrValue, nNear, 45));
			}

			G::Draw.Rect(nValueX - 1, nMidY - 6, 2, 12, clrValue);
			break;
		}
		case Vars::DESIGN_SAKURA:
		{
			//A thin pink bar in a dark outline
			G::Draw.Rect(nTrackX - 1, nMidY - 3, nTrackW + 2, 6, Theme::InputBorder);
			G::Draw.Rect(nTrackX, nMidY - 2, nTrackW, 4, Theme::Input);
			G::Draw.Rect(nTrackX, nMidY - 2, nFilled, 4, Theme::Accent);
			break;
		}
		default:
		{
			G::Draw.Rect(nTrackX, nMidY - 2, nTrackW, 4, Theme::Input);
			G::Draw.Rect(nTrackX, nMidY - 2, nFilled, 4, Theme::Accent);
			Icon(MenuIcons::Dot, nTrackX + nFilled - 8, nMidY - 8, { 255, 255, 255, 255 });
			break;
		}
	}

	m_nCurY += Layout::SliderH;
}

void CFeatures_Menu::Combobox(const char* szLabel, int& nValue, const char* const* pItems, int nItems)
{
	const int y = m_nCurY + 27;

	if (IsClicked(m_nCurX, y, m_nCurW, 32))
	{
		m_Popup = { };
		m_Popup.m_nType = EPopup::COMBO;
		m_Popup.x = m_nCurX;
		m_Popup.y = y + 34;
		m_Popup.w = m_nCurW;
		m_Popup.h = (nItems * Layout::ComboItemH) + 4;
		m_Popup.m_pSelected = &nValue;
		m_Popup.m_pItems = pItems;
		m_Popup.m_nItems = nItems;

		//Open upwards if there's no room below
		if (m_Popup.y + m_Popup.h > G::Draw.m_nScreenH)
			m_Popup.y = y - 2 - m_Popup.h;
	}

	const bool bOpen = (m_Popup.m_nType == EPopup::COMBO && m_Popup.m_pSelected == &nValue);
	const bool bHot = (bOpen || IsHovered(m_nCurX, y, m_nCurW, 32));
	const int nDesign = GetDesign();

	Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + 12, (nDesign == Vars::DESIGN_GILA) ? Theme::Text : Theme::TextMuted, TXT_CENTERY, szLabel);

	//Neverlose's and Holia's are bordered boxes
	if (nDesign == Vars::DESIGN_NEVERLOSE || nDesign == Vars::DESIGN_HOLIA)
	{
		RoundedRect(m_nCurX, y, m_nCurW, 32, bHot ? Mix(Theme::InputBorder, Theme::TextMuted, 1, 4) : Theme::InputBorder);
		RoundedRect(m_nCurX + 1, y + 1, m_nCurW - 2, 30, Theme::Input);
	}
	else
	{
		RoundedRect(m_nCurX, y, m_nCurW, 32, bHot ? Theme::ControlHot : Theme::Control);
	}
	Text(EFonts::MENU_ITEM, m_nCurX + 12, y + 16, Theme::Text, TXT_CENTERY, pItems[U::Math.Clamp(nValue, 0, nItems - 1)]);
	Icon(bOpen ? MenuIcons::ChevronUp : MenuIcons::ChevronDown, m_nCurX + m_nCurW - 24, y + 8, Theme::TextMuted);

	m_nCurY += Layout::ComboH;
}

void CFeatures_Menu::Colorpicker(const char* szLabel, Color& clrValue)
{
	constexpr int nSize = 18;

	const int x = m_nCurX + m_nCurW - nSize;
	const int y = m_nCurY + ((Layout::RowH - nSize) / 2);

	if (IsClicked(m_nCurX, m_nCurY, m_nCurW, Layout::RowH))
	{
		m_Popup = { };
		m_Popup.m_nType = EPopup::COLOR;
		m_Popup.w = Layout::PickerW + (Layout::PickerPad * 2);
		m_Popup.h = Layout::PickerH + Layout::PickerHueH + (Layout::PickerPad * 3);
		m_Popup.x = x + nSize - m_Popup.w;
		m_Popup.y = y + nSize + 6;
		m_Popup.m_pColor = &clrValue;

		ColorToHSV(clrValue, m_Popup.m_flHue, m_Popup.m_flSat, m_Popup.m_flVal);
	}

	const int nDesign = GetDesign();

	Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + (Layout::RowH / 2), (nDesign == Vars::DESIGN_NEVERLOSE) ? Theme::TextMuted : Theme::Text, TXT_CENTERY, szLabel);

	//ev0m and Neverlose show colors as dots
	const int nRadius = (nDesign == Vars::DESIGN_EV0M || nDesign == Vars::DESIGN_NEVERLOSE) ? (nSize / 2) : Theme::Rounding;

	//A color close to the panel's, like the theme's own background, gets an outline so the swatch can still be seen
	if ((abs(clrValue.r() - Theme::Group.r()) + abs(clrValue.g() - Theme::Group.g()) + abs(clrValue.b() - Theme::Group.b())) < 60)
		RoundedRectR(x - 1, y - 1, nSize + 2, nSize + 2, Theme::Line, nRadius + 1);

	RoundedRectR(x, y, nSize, nSize, clrValue, nRadius);

	m_nCurY += Layout::RowH;
}

void CFeatures_Menu::Binder(const char* szLabel, int& nKey)
{
	const bool bBinding = (m_pBinding == &nKey);
	const std::string strKey = bBinding ? "..." : GetKeyName(nKey);

	int w = 0, h = 0;
	G::Draw.GetTextSize(EFonts::MENU_ITEM, strKey.c_str(), w, h);
	w = U::Math.Max(w + 12, 44);

	const int x = m_nCurX + m_nCurW - w;
	const int y = m_nCurY + 3;

	if (IsClicked(x, y, w, 26))
		m_pBinding = &nKey;

	Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + (Layout::RowH / 2), (GetDesign() == Vars::DESIGN_NEVERLOSE) ? Theme::TextMuted : Theme::Text, TXT_CENTERY, szLabel);
	RoundedRect(x, y, w, 26, bBinding ? Theme::Accent : (IsHovered(x, y, w, 26) ? Theme::Line : Theme::InputBorder));
	RoundedRect(x + 1, y + 1, w - 2, 24, Theme::Input);
	Text(EFonts::MENU_ITEM, x + (w / 2), y + 13, Theme::Text, TXT_CENTERXY, strKey.c_str());

	m_nCurY += Layout::RowH;
}

bool CFeatures_Menu::Button(const char* szLabel)
{
	const int y = m_nCurY + 5;
	const bool bClicked = IsClicked(m_nCurX, y, m_nCurW, 32);
	const bool bHovered = IsHovered(m_nCurX, y, m_nCurW, 32);

	//Neverlose's is a bordered box with grey text
	if (GetDesign() == Vars::DESIGN_NEVERLOSE)
	{
		static const Color clrEdge = { 16, 17, 23, 255 };

		RoundedRect(m_nCurX, y, m_nCurW, 32, bHovered ? Mix(clrEdge, Theme::TextMuted, 1, 4) : clrEdge);
		RoundedRect(m_nCurX + 1, y + 1, m_nCurW - 2, 30, Theme::Control);
		Text(EFonts::MENU_ITEM, m_nCurX + (m_nCurW / 2), y + 16, bHovered ? Theme::Text : Theme::TextMuted, TXT_CENTERXY, szLabel);
	}
	else
	{
		//Cobalt's text is grey until the mouse is on it
		RoundedRect(m_nCurX, y, m_nCurW, 32, bHovered ? Theme::ControlHot : Theme::Control);
		Text(EFonts::MENU_ITEM, m_nCurX + (m_nCurW / 2), y + 16, (GetDesign() == Vars::DESIGN_COBALT && !bHovered) ? Theme::TextMuted : Theme::Text, TXT_CENTERXY, szLabel);
	}

	m_nCurY += Layout::ButtonH;

	return bClicked;
}

bool CFeatures_Menu::TextField(const char* szLabel, std::string& strValue, size_t nMax)
{
	const int y = m_nCurY + 27;

	if (IsClicked(m_nCurX, y, m_nCurW, 32))
	{
		m_pTyping = &strValue;
		m_nTypingMax = nMax;
	}

	const bool bTyping = (m_pTyping == &strValue);

	Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + 12, (GetDesign() == Vars::DESIGN_GILA) ? Theme::Text : Theme::TextMuted, TXT_CENTERY, szLabel);
	RoundedRect(m_nCurX, y, m_nCurW, 32, bTyping ? Theme::Accent : (IsHovered(m_nCurX, y, m_nCurW, 32) ? Theme::Line : Theme::InputBorder));
	RoundedRect(m_nCurX + 1, y + 1, m_nCurW - 2, 30, Theme::Input);

	if (bTyping)
	{
		//A blinking bar where the next letter goes
		const std::string strShown = ((GetTickCount64() % 1000u) < 500u) ? (strValue + "|") : strValue;
		Text(EFonts::MENU_ITEM, m_nCurX + 12, y + 16, Theme::Text, TXT_CENTERY, strShown.c_str());
	}
	else
	{
		Text(EFonts::MENU_ITEM, m_nCurX + 12, y + 16, strValue.empty() ? Theme::TextMuted : Theme::Text, TXT_CENTERY, strValue.empty() ? "Click to type" : strValue.c_str());
	}

	m_nCurY += Layout::ComboH;

	if (m_pSubmitted != &strValue)
		return false;

	m_pSubmitted = nullptr;
	return true;
}

void CFeatures_Menu::Label(const char* szText, const Color& clr)
{
	Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + (Layout::LabelH / 2), clr, TXT_CENTERY, szText);

	m_nCurY += Layout::LabelH;
}

void CFeatures_Menu::ChamsGroup(Vars::ChamsGroup_t& Group)
{
	static const char* const szMaterials[] = { "Original", "Debug", "Shaded", "Shiny", "Flat" };

	Checkbox("Enabled", Group.m_bEnabled);
	Checkbox("Through walls", Group.m_bIgnoreZ);
	Combobox("Material", Group.m_nMaterial, szMaterials, 5);
	Slider("Alpha", Group.m_nAlpha, 10, 100);
}

#pragma endregion

#pragma region Popups

void CFeatures_Menu::Popup()
{
	if (m_Popup.m_nType == EPopup::NONE)
		return;

	m_bInPopup = true;

	if (m_bMousePressed && !IsInside(m_Popup.x, m_Popup.y, m_Popup.w, m_Popup.h))
	{
		m_Popup = { };
	}
	else
	{
		//Cobalt's is dark, its controls being blue
		RoundedRect(m_Popup.x - 1, m_Popup.y - 1, m_Popup.w + 2, m_Popup.h + 2, Theme::Line);
		RoundedRect(m_Popup.x, m_Popup.y, m_Popup.w, m_Popup.h, (GetDesign() == Vars::DESIGN_COBALT) ? Theme::Group : Theme::Control);

		if (m_Popup.m_nType == EPopup::COMBO)
			PopupCombo();
		else
			PopupColor();
	}

	m_bInPopup = false;
}

void CFeatures_Menu::PopupCombo()
{
	bool bClose = false;

	for (int n = 0; n < m_Popup.m_nItems; n++)
	{
		const int y = m_Popup.y + 2 + (n * Layout::ComboItemH);

		if (IsClicked(m_Popup.x, y, m_Popup.w, Layout::ComboItemH))
		{
			*m_Popup.m_pSelected = n;
			bClose = true;
		}

		if (IsHovered(m_Popup.x, y, m_Popup.w, Layout::ComboItemH))
			G::Draw.Rect(m_Popup.x, y, m_Popup.w, Layout::ComboItemH, (GetDesign() == Vars::DESIGN_COBALT) ? Theme::Control : Theme::ControlHot);

		Text(EFonts::MENU_ITEM, m_Popup.x + 12, y + (Layout::ComboItemH / 2), (n == *m_Popup.m_pSelected) ? Theme::Accent : Theme::Text, TXT_CENTERY, m_Popup.m_pItems[n]);
	}

	if (bClose)
		m_Popup = { };
}

void CFeatures_Menu::PopupColor()
{
	using namespace Layout;

	const int x = m_Popup.x + PickerPad;
	const int y = m_Popup.y + PickerPad;
	const int nHueY = y + PickerH + PickerPad;

	if (IsClicked(x, y, PickerW, PickerH))
		m_pActive = &m_Popup.m_flSat;

	if (IsClicked(x, nHueY, PickerW, PickerHueH))
		m_pActive = &m_Popup.m_flHue;

	const float flMouseX = U::Math.Clamp(static_cast<float>(m_nMouseX - x) / static_cast<float>(PickerW), 0.0f, 1.0f);
	const float flMouseY = U::Math.Clamp(static_cast<float>(m_nMouseY - y) / static_cast<float>(PickerH), 0.0f, 1.0f);

	if (m_pActive == &m_Popup.m_flSat)
	{
		m_Popup.m_flSat = flMouseX;
		m_Popup.m_flVal = 1.0f - flMouseY;
	}
	else if (m_pActive == &m_Popup.m_flHue)
	{
		m_Popup.m_flHue = flMouseX;
	}

	if (m_pActive == &m_Popup.m_flSat || m_pActive == &m_Popup.m_flHue)
		*m_Popup.m_pColor = HSVToColor(m_Popup.m_flHue, m_Popup.m_flSat, m_Popup.m_flVal);

	//Saturation goes left to right, value bottom to top
	for (int nCellY = 0; nCellY < PickerH; nCellY += PickerCell)
	{
		for (int nCellX = 0; nCellX < PickerW; nCellX += PickerCell)
		{
			const float flSat = static_cast<float>(nCellX) / static_cast<float>(PickerW - PickerCell);
			const float flVal = 1.0f - (static_cast<float>(nCellY) / static_cast<float>(PickerH - PickerCell));

			G::Draw.Rect(x + nCellX, y + nCellY, PickerCell, PickerCell, HSVToColor(m_Popup.m_flHue, flSat, flVal));
		}
	}

	for (int nCellX = 0; nCellX < PickerW; nCellX += 2)
		G::Draw.Rect(x + nCellX, nHueY, 2, PickerHueH, HSVToColor(static_cast<float>(nCellX) / static_cast<float>(PickerW), 1.0f, 1.0f));

	//Markers
	const int nMarkerX = x + static_cast<int>(m_Popup.m_flSat * (PickerW - 1));
	const int nMarkerY = y + static_cast<int>((1.0f - m_Popup.m_flVal) * (PickerH - 1));
	const int nHueX = x + static_cast<int>(m_Popup.m_flHue * (PickerW - 1));

	G::Draw.OutlinedRect(nMarkerX - 3, nMarkerY - 3, 7, 7, { 0, 0, 0, 255 });
	G::Draw.OutlinedRect(nMarkerX - 2, nMarkerY - 2, 5, 5, { 255, 255, 255, 255 });
	G::Draw.OutlinedRect(nHueX - 2, nHueY - 2, 5, PickerHueH + 4, { 0, 0, 0, 255 });
	G::Draw.OutlinedRect(nHueX - 1, nHueY - 1, 3, PickerHueH + 2, { 255, 255, 255, 255 });
}

#pragma endregion

#pragma region Theme

void CFeatures_Menu::RenderDim()
{
	//A Nitrogen design setting
	if (!m_bOpen || !Vars::Theme.m_bDim || GetDesign() != Vars::DESIGN_NITROGEN)
		return;

	G::Draw.Rect(0, 0, G::Draw.m_nScreenW, G::Draw.m_nScreenH, { 0, 0, 0, (255 * U::Math.Clamp(Vars::Theme.m_nDim, 10, 90)) / 100 });
}

Color CFeatures_Menu::GetAccent() const
{
	if (const Palette_t* pPalette = GetPalette(GetDesign()))
		return pPalette->m_clrAccent;

	if (!Vars::Theme.m_bRainbow)
		return Vars::Menu.m_clrAccent;

	return Rainbow(Vars::Menu.m_clrAccent, Vars::Theme.m_nRainbowSpeed, static_cast<double>(GetTickCount64()) / 1000.0);
}

Color CFeatures_Menu::Rainbow(const Color& clrBase, int nSpeed, double flSeconds)
{
	float h = 0.0f, s = 0.0f, v = 0.0f;
	ColorToHSV(clrBase, h, s, v);

	//Grey or dark accents still get a rainbow you can see
	s = U::Math.Max(s, 0.55f);
	v = U::Math.Max(v, 0.7f);

	//Speed 1 goes around once every 20 seconds, 10 once every 2
	const double flTurns = ::fmod(flSeconds * static_cast<double>(U::Math.Clamp(nSpeed, 1, 10)) / 20.0, 1.0);
	const Color clr = HSVToColor(h + static_cast<float>(flTurns), s, v);

	return { clr.r(), clr.g(), clr.b(), clrBase.a() };
}

void CFeatures_Menu::UpdateTheme()
{
	Vars::Theme_t& T = Vars::Theme;

	//A preset was picked: its colors replace the current ones, and Custom brings the last custom ones back
	if (T.m_nPreset != m_nAppliedPreset)
	{
		ApplyPreset(T.m_nPreset);
		m_nAppliedPreset = T.m_nPreset;
	}
	//A color was changed by hand, which makes it a custom theme
	else if (T.m_nPreset != Vars::PRESET_CUSTOM && !MatchesPreset(T.m_nPreset))
	{
		T.m_nPreset = m_nAppliedPreset = Vars::PRESET_CUSTOM;
	}

	if (T.m_nPreset == Vars::PRESET_CUSTOM)
	{
		T.m_clrCustomAccent = Vars::Menu.m_clrAccent;
		T.m_clrCustomBackground = T.m_clrBackground;
		T.m_clrCustomText = T.m_clrText;
	}

	//The other designs have colors of their own
	if (const Palette_t* pPalette = GetPalette(GetDesign()))
	{
		Theme::Accent      = pPalette->m_clrAccent;
		Theme::Panel       = pPalette->m_clrPanel;
		Theme::Background  = pPalette->m_clrBackground;
		Theme::Group       = pPalette->m_clrGroup;
		Theme::GroupHeader = pPalette->m_clrGroupHeader;
		Theme::Line        = pPalette->m_clrLine;
		Theme::Separator   = pPalette->m_clrSeparator;
		Theme::Control     = pPalette->m_clrControl;
		Theme::ControlHot  = pPalette->m_clrControlHot;
		Theme::Input       = pPalette->m_clrInput;
		Theme::InputBorder = pPalette->m_clrInputBorder;
		Theme::Text        = pPalette->m_clrText;
		Theme::TextHot     = pPalette->m_clrTextHot;
		Theme::TextMuted   = pPalette->m_clrTextMuted;
		Theme::Rounding    = pPalette->m_nRounding;
		return;
	}

	//The default settings give exactly the colors the menu always had
	const Color& clrBack = T.m_clrBackground;
	const int nOpacity = U::Math.Clamp(T.m_nOpacity, 20, 100);

	Theme::Accent      = GetAccent();
	Theme::Panel       = Shade(clrBack, 4, (250 * nOpacity) / 100);
	Theme::Background  = Shade(clrBack, 0, (250 * nOpacity) / 100);
	Theme::Group       = Shade(clrBack, 4, (255 * nOpacity) / 100);
	Theme::GroupHeader = Shade(clrBack, 10, (255 * nOpacity) / 100);
	Theme::Line        = Shade(clrBack, 27, 255);
	Theme::Separator   = Shade(clrBack, 12, 255);
	Theme::Control     = Shade(clrBack, 10, 255);
	Theme::ControlHot  = Shade(clrBack, 18, 255);
	Theme::Input       = Shade(clrBack, -2, 255);
	Theme::InputBorder = Shade(clrBack, 16, 255);
	Theme::Text        = { T.m_clrText.r(), T.m_clrText.g(), T.m_clrText.b(), 255 };
	Theme::TextHot     = Mix(Theme::Text, clrBack, 70, 224);
	Theme::TextMuted   = Mix(Theme::Text, clrBack, 134, 224);
	Theme::Rounding    = U::Math.Clamp(T.m_nRounding, 0, 8);
}

void CFeatures_Menu::ApplyPreset(int nPreset)
{
	Vars::Theme_t& T = Vars::Theme;

	if (nPreset == Vars::PRESET_CUSTOM)
	{
		Vars::Menu.m_clrAccent = T.m_clrCustomAccent;
		T.m_clrBackground = T.m_clrCustomBackground;
		T.m_clrText = T.m_clrCustomText;
	}
	else if (nPreset >= 0 && nPreset < static_cast<int>(_countof(g_Presets)))
	{
		Vars::Menu.m_clrAccent = g_Presets[nPreset].m_clrAccent;
		T.m_clrBackground = g_Presets[nPreset].m_clrBackground;
		T.m_clrText = g_Presets[nPreset].m_clrText;
	}
}

bool CFeatures_Menu::MatchesPreset(int nPreset) const
{
	if (nPreset < 0 || nPreset >= static_cast<int>(_countof(g_Presets)))
		return false;

	const Preset_t& Preset = g_Presets[nPreset];

	return (Vars::Menu.m_clrAccent == Preset.m_clrAccent && Vars::Theme.m_clrBackground == Preset.m_clrBackground && Vars::Theme.m_clrText == Preset.m_clrText);
}

#pragma endregion

#pragma region Extra windows

void CFeatures_Menu::RenderWindows()
{
	m_vecWindows.clear();

	const int nDesign = GetDesign();
	const Vars::Theme_t& T = Vars::Theme;

	//Once switched on they stay up, with the menu open or closed and in a map or out of one
	const bool bKeybinds = (nDesign == Vars::DESIGN_MONOLITH && T.m_bMonolithKeybinds) || (nDesign == Vars::DESIGN_EV0M && T.m_bEv0mKeybinds);
	const bool bSpectators = (nDesign == Vars::DESIGN_EV0M && T.m_bEv0mSpectators);

	if (!bKeybinds && !bSpectators)
		return;

	if (bKeybinds)
	{
		std::vector<Row_t> vecRows;

		for (const CFeatures_Indicators::Keybind_t& Keybind : F::Indicators.GetKeybinds())
			vecRows.push_back({ Keybind.m_szName, GetKeyName(Keybind.m_nKey), Keybind.m_bActive });

		ListWindow((nDesign == Vars::DESIGN_EV0M) ? "Keybindings" : "Keybinds", MenuIcons::Keyboard, vecRows, Vars::Theme.m_nKeybindsX, Vars::Theme.m_nKeybindsY);
	}

	if (bSpectators)
	{
		std::vector<Row_t> vecRows;

		for (const std::string& strName : F::Indicators.GetSpectators())
			vecRows.push_back({ strName, "", true });

		ListWindow("Spectating", MenuIcons::People, vecRows, Vars::Theme.m_nSpectatorsX, Vars::Theme.m_nSpectatorsY);
	}
}

//The window in the current design's style: a title, then a row per item. Rows that aren't active right now are dimmed.
void CFeatures_Menu::ListWindow(const char* szTitle, const char* const* pIcon, const std::vector<Row_t>& vecRows, int& nX, int& nY)
{
	constexpr int nRowH = 22;

	const bool bEv0m = (GetDesign() == Vars::DESIGN_EV0M);
	const Palette_t& Palette = bEv0m ? g_Ev0m : g_Monolith;
	const int nHeaderH = bEv0m ? 36 : 25;
	const int nPad = bEv0m ? 14 : 10;

	//Wide enough for the title and the longest row
	int w = U::Math.Max(bEv0m ? 165 : 170, TextWidth(EFonts::MENU_BOLD, szTitle) + (bEv0m ? 52 : 24));

	for (const Row_t& Row : vecRows)
	{
		const int nRightW = Row.m_strRight.empty() ? 0 : (TextWidth(EFonts::MENU_ITEM, Row.m_strRight.c_str()) + 20);
		w = U::Math.Max(w, TextWidth(EFonts::MENU_ITEM, Row.m_strLeft.c_str()) + nRightW + (nPad * 2));
	}

	const int h = nHeaderH + 4 + (static_cast<int>(vecRows.size()) * nRowH) + (bEv0m ? 8 : 6);

	//Always completely on the screen
	nX = U::Math.Max(0, U::Math.Min(nX, G::Draw.m_nScreenW - w));
	nY = U::Math.Max(0, U::Math.Min(nY, G::Draw.m_nScreenH - h));

	const int x = nX, y = nY;
	m_vecWindows.push_back({ &nX, &nY, x, y, w, h });

	Color clrActive, clrInactive, clrRight;

	if (bEv0m)
	{
		RoundedRectR(x, y, w, h, { 45, 45, 47, 255 }, 6);
		RoundedRectR(x, y, w, nHeaderH - 2, { 24, 24, 26, 255 }, 6, true, false);
		G::Draw.Rect(x, y + nHeaderH - 2, w, 2, Palette.m_clrAccent);
		Icon(pIcon, x + 12, y + ((nHeaderH - 2) / 2) - 8, Palette.m_clrAccent);
		Text(EFonts::MENU_BOLD, x + 38, y + ((nHeaderH - 2) / 2), { 235, 235, 235, 255 }, TXT_CENTERY, szTitle);

		clrActive = { 230, 230, 230, 255 };
		clrInactive = { 140, 140, 142, 255 };
		clrRight = { 120, 120, 122, 255 };
	}
	else
	{
		G::Draw.Rect(x, y, w, h, Palette.m_clrBackground);
		G::Draw.Rect(x, y, w, nHeaderH - 1, Palette.m_clrPanel);
		G::Draw.Rect(x, y + nHeaderH - 1, w, 1, Palette.m_clrAccent);
		Text(EFonts::MENU_BOLD, x + (w / 2), y + ((nHeaderH - 1) / 2), Palette.m_clrTextHot, TXT_CENTERXY, szTitle);

		clrActive = Palette.m_clrText;
		clrInactive = Palette.m_clrTextMuted;
		clrRight = { 103, 103, 103, 255 };
	}

	for (int n = 0; n < static_cast<int>(vecRows.size()); n++)
	{
		const Row_t& Row = vecRows[n];
		const int nRowY = y + nHeaderH + 4 + (n * nRowH) + (nRowH / 2);

		Text(EFonts::MENU_ITEM, x + nPad, nRowY, Row.m_bActive ? clrActive : clrInactive, TXT_CENTERY, Row.m_strLeft.c_str());

		if (!Row.m_strRight.empty())
			Text(EFonts::MENU_ITEM, x + w - nPad, nRowY, clrRight, TXT_LEFT | TXT_CENTERY, Row.m_strRight.c_str());
	}
}

#pragma endregion

#pragma region Drawing

void CFeatures_Menu::RoundedRect(int x, int y, int w, int h, const Color& clr, bool bRoundTop, bool bRoundBottom)
{
	RoundedRectR(x, y, w, h, clr, Theme::Rounding, bRoundTop, bRoundBottom);
}

void CFeatures_Menu::RoundedRectR(int x, int y, int w, int h, const Color& clr, int nRadius, bool bRoundTop, bool bRoundBottom)
{
	const int r = U::Math.Max(0, U::Math.Min(nRadius, U::Math.Min(w, h) / 2));
	const int nTop = bRoundTop ? r : 0;
	const int nBottom = bRoundBottom ? r : 0;

	//Row by row, how far in the corner's curve is. A radius of 2 gives the old 2, 1.
	for (int n = 0; n < r; n++)
	{
		const int d = r - n;
		const int nInset = r - static_cast<int>(::sqrtf(static_cast<float>((r * r) - (d * d))));

		if (bRoundTop)
			G::Draw.Rect(x + nInset, y + n, w - (nInset * 2), 1, clr);

		if (bRoundBottom)
			G::Draw.Rect(x + nInset, y + h - 1 - n, w - (nInset * 2), 1, clr);
	}

	//Drawn once, so a see-through color doesn't get darker where rows overlap
	G::Draw.Rect(x, y + nTop, w, h - nTop - nBottom, clr);
}

void CFeatures_Menu::Icon(const char* const* pIcon, int x, int y, const Color& clr)
{
	for (int nRow = 0; nRow < MenuIcons::Size; nRow++)
	{
		const char* const szRow = pIcon[nRow];

		//Neighbours with the same coverage are drawn as one rect
		for (int nStart = 0, nEnd = 0; nStart < MenuIcons::Size; nStart = nEnd)
		{
			const char c = szRow[nStart];

			while (nEnd < MenuIcons::Size && szRow[nEnd] == c)
				nEnd++;

			if (c == '.')
				continue;

			const int nCoverage = (c >= 'A') ? (c - 'A' + 10) : (c - '0');
			G::Draw.Rect(x + nStart, y + nRow, nEnd - nStart, 1, { clr.r(), clr.g(), clr.b(), (clr.a() * nCoverage) / 15 });
		}
	}
}

void CFeatures_Menu::Text(const EFonts& font, int x, int y, const Color& clr, short nAlign, const char* szText)
{
	G::Draw.String(font, x, y, clr, nAlign, "%s", szText);
}

#pragma endregion

#pragma region Input

bool CFeatures_Menu::IsInside(int x, int y, int w, int h) const
{
	return (m_nMouseX >= x && m_nMouseX < (x + w) && m_nMouseY >= y && m_nMouseY < (y + h));
}

bool CFeatures_Menu::IsHovered(int x, int y, int w, int h) const
{
	//Nothing else reacts while something is being dragged or bound
	if (m_pActive || m_pBinding)
		return false;

	//An open popup blocks everything below it
	if ((m_Popup.m_nType != EPopup::NONE) != m_bInPopup)
		return false;

	return IsInside(x, y, w, h);
}

bool CFeatures_Menu::IsClicked(int x, int y, int w, int h)
{
	if (!m_bMousePressed || !IsHovered(x, y, w, h))
		return false;

	m_bMousePressed = false;
	return true;
}

void CFeatures_Menu::SetOpen(bool bOpen)
{
	//The game gets no input while the menu is open, and lets go of whatever was held when it opened
	if (I::InputSystem && bOpen != m_bOpen)
	{
		if (bOpen)
			I::InputSystem->ResetInputState();

		I::InputSystem->EnableInput(!bOpen);
	}

	m_bOpen = bOpen;
	m_bMouseDown = false;
	m_bMousePressed = false;
	m_pActive = nullptr;
	m_pBinding = nullptr;
	m_pTyping = nullptr;
	m_pSubmitted = nullptr;
	m_Popup = { };
}

void CFeatures_Menu::Bind(int nKey)
{
	const bool bMenuKey = (m_pBinding == &Vars::Menu.m_nKey);

	//Escape clears a bind, except for the menu key since there would be no way back in
	if (nKey != VK_ESCAPE)
		*m_pBinding = nKey;
	else if (!bMenuKey)
		*m_pBinding = 0;

	m_pBinding = nullptr;
}

void CFeatures_Menu::Type(unsigned int nChar)
{
	switch (nChar)
	{
		case '\b':
		{
			if (!m_pTyping->empty())
				m_pTyping->pop_back();

			return;
		}

		case '\r':
		{
			m_pSubmitted = m_pTyping;
			m_pTyping = nullptr;
			return;
		}

		case 0x1B: //Escape
		{
			m_pTyping = nullptr;
			return;
		}

		default:
			break;
	}

	//Only what a config name can have, the one thing typed into so far
	const bool bAllowed = (nChar < 0x80u && (isalnum(static_cast<int>(nChar)) || nChar == ' ' || nChar == '-' || nChar == '_'));

	if (bAllowed && m_pTyping->size() < m_nTypingMax)
		m_pTyping->push_back(static_cast<char>(nChar));
}

bool CFeatures_Menu::OnMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	int nButton = 0;
	bool bDown = false;

	switch (uMsg)
	{
		case WM_KEYDOWN:
		case WM_SYSKEYDOWN:
		{
			const int nKey = static_cast<int>(wParam);
			const bool bRepeat = ((lParam & (1 << 30)) != 0);

			//While typing, keys only arrive as the characters below (the game translates them into WM_CHAR)
			if (m_pTyping)
				return true;

			if (m_pBinding)
			{
				if (!bRepeat)
					Bind(nKey);

				return true;
			}

			if (nKey != Vars::Menu.m_nKey)
				return false;

			if (!bRepeat)
				SetOpen(!m_bOpen);

			return true;
		}

		case WM_CHAR:
		{
			if (!m_pTyping)
				return false;

			Type(static_cast<unsigned int>(wParam));
			return true;
		}

		case WM_KILLFOCUS:
		{
			m_bMouseDown = false;
			m_nSwallowed = 0u;
			m_pBinding = nullptr;
			m_pTyping = nullptr;
			return false;
		}

		case WM_MOUSEMOVE:
		{
			m_nMouseX = static_cast<short>(LOWORD(lParam));
			m_nMouseY = static_cast<short>(HIWORD(lParam));
			return false;
		}

		case WM_MOUSEWHEEL:
		{
			if (m_bOpen)
				m_nWheel += GET_WHEEL_DELTA_WPARAM(wParam) / WHEEL_DELTA;

			return m_bOpen;
		}

		//A fast second click arrives as a double click instead of a press
		case WM_LBUTTONDOWN:
		case WM_LBUTTONDBLCLK:
			bDown = true;
			[[fallthrough]];
		case WM_LBUTTONUP:
			nButton = VK_LBUTTON;
			break;

		case WM_RBUTTONDOWN:
		case WM_RBUTTONDBLCLK:
			bDown = true;
			[[fallthrough]];
		case WM_RBUTTONUP:
			nButton = VK_RBUTTON;
			break;

		case WM_MBUTTONDOWN:
		case WM_MBUTTONDBLCLK:
			bDown = true;
			[[fallthrough]];
		case WM_MBUTTONUP:
			nButton = VK_MBUTTON;
			break;

		case WM_XBUTTONDOWN:
		case WM_XBUTTONDBLCLK:
			bDown = true;
			[[fallthrough]];
		case WM_XBUTTONUP:
			nButton = (HIWORD(wParam) == XBUTTON1) ? VK_XBUTTON1 : VK_XBUTTON2;
			break;

		default:
			return false;
	}

	const unsigned int nBit = (1u << nButton);

	if (!bDown)
	{
		if (nButton == VK_LBUTTON)
			m_bMouseDown = false;

		//If the game saw the press it also has to see the release, otherwise it'd keep holding the button
		const bool bSwallow = ((m_nSwallowed & nBit) != 0u);
		m_nSwallowed &= ~nBit;
		return bSwallow;
	}

	if (!m_bOpen)
		return false;

	m_nSwallowed |= nBit;
	m_nMouseX = static_cast<short>(LOWORD(lParam));
	m_nMouseY = static_cast<short>(HIWORD(lParam));

	//Clicking anywhere stops typing, a click on the field starts it again
	m_pTyping = nullptr;

	if (m_pBinding)
	{
		if (nButton == VK_LBUTTON)
			m_pBinding = nullptr;
		else if (m_pBinding != &Vars::Menu.m_nKey) //The menu only opens with a keyboard key
			Bind(nButton);
	}
	else if (nButton == VK_LBUTTON)
	{
		m_bMouseDown = true;
		m_bMousePressed = true;
	}

	return true;
}

std::string CFeatures_Menu::GetKeyName(int nKey) const
{
	switch (nKey)
	{
		case 0:           return "NONE";
		case VK_RBUTTON:  return "MOUSE2";
		case VK_MBUTTON:  return "MOUSE3";
		case VK_XBUTTON1: return "MOUSE4";
		case VK_XBUTTON2: return "MOUSE5";
		case VK_PAUSE:    return "PAUSE";
		default:          break;
	}

	LONG lScan = static_cast<LONG>(MapVirtualKeyA(nKey, MAPVK_VK_TO_VSC) << 16);

	//These share a scan code with the numpad, the extended bit tells them apart
	switch (nKey)
	{
		case VK_INSERT: case VK_DELETE: case VK_HOME: case VK_END: case VK_PRIOR: case VK_NEXT:
		case VK_LEFT: case VK_RIGHT: case VK_UP: case VK_DOWN:
		case VK_DIVIDE: case VK_NUMLOCK: case VK_LWIN: case VK_RWIN: case VK_APPS:
			lScan |= (1 << 24);
			break;
		default:
			break;
	}

	char szName[32] = { };

	if (!GetKeyNameTextA(lScan, szName, sizeof(szName)))
		sprintf_s(szName, "KEY %i", nKey);

	_strupr_s(szName);

	return szName;
}

#pragma endregion
