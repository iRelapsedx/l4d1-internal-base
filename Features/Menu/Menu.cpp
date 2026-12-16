#include "Menu.h"

#include "MenuIcons.h"
#include "../Config/Config.h"
#include "../Glow/Glow.h"
#include "../Radar/Radar.h"
#include "../Vars.h"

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
		{ "Combat", MenuIcons::Skull, {
			{ "Aimbot", &CFeatures_Menu::PageAimbot },
			{ "Targets", &CFeatures_Menu::PageTargets },
			{ "Accuracy", &CFeatures_Menu::PageAccuracy },
			{ "Triggerbot", &CFeatures_Menu::PageTriggerbot },
			{ "Auto shove", &CFeatures_Menu::PageAutoShove }
		} },
		{ "Visuals", MenuIcons::Eye, {
			{ "Players", &CFeatures_Menu::PagePlayers },
			{ "Infected", &CFeatures_Menu::PageInfected },
			{ "Witches", &CFeatures_Menu::PageWitches },
			{ "Items", &CFeatures_Menu::PageItems },
			{ "General", &CFeatures_Menu::PageESP },
			{ "View", &CFeatures_Menu::PageView }
		} },
		{ "Chams", MenuIcons::Figure, {
			{ "General", &CFeatures_Menu::PageChams },
			{ "Infected", &CFeatures_Menu::PageChamsInfected },
			{ "Witches", &CFeatures_Menu::PageChamsWitches }
		} },
		{ "Glow", MenuIcons::Sun, {
			{ "General", &CFeatures_Menu::PageGlow },
			{ "Infected", &CFeatures_Menu::PageGlowInfected },
			{ "Items", &CFeatures_Menu::PageGlowItems }
		} },
		{ "Radar", MenuIcons::Radar, {
			{ "General", &CFeatures_Menu::PageRadar },
			{ "Infected", &CFeatures_Menu::PageRadarInfected }
		} },
		{ "Movement", MenuIcons::Bolt, {
			{ "Movement", &CFeatures_Menu::PageMovement }
		} },
		{ "Settings", MenuIcons::Gear, {
			{ "General", &CFeatures_Menu::PageSettings },
			{ "Configs", &CFeatures_Menu::PageConfigs }
		} },
		{ "Themes", MenuIcons::Palette, {
			{ "Themes", &CFeatures_Menu::PageThemes }
		} },
		{ "Credits", MenuIcons::Heart, {
			{ "Credits", &CFeatures_Menu::PageCredits }
		} }
	};

	return vecSections;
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
		const int nRows = U::Math.Max(1, (m_nY + TotalH - GroupMargin - 9 - nTop) / nRowH);

		if (vecConfigs.empty())
			Label("No configs yet", Theme::TextMuted);

		//The wheel scrolls it when there are more than fit
		if (IsHovered(nGroupX, nTop, GroupW, nRows * nRowH))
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
			const int nTrackX = nGroupX + GroupW - 5;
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

	static const char* const szDesigns[] = { "Nitrogen" };
	static const char* const szPresets[] = { "Nitrogen orange", "Blue", "Purple", "Red", "Custom" };

	BeginGroup("Design", 0, ComboH);
	Combobox("Menu design", Vars::Theme.m_nDesign, szDesigns, 1);

	//Everything from here on is the Nitrogen design's own. Changing a color by hand makes it Custom.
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

	if (!m_bPlaced)
	{
		m_nX = (G::Draw.m_nScreenW - Layout::TotalW) / 2;
		m_nY = (G::Draw.m_nScreenH - Layout::TotalH) / 2;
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

	m_nX = U::Math.Max(0, U::Math.Min(m_nX, G::Draw.m_nScreenW - Layout::TotalW));
	m_nY = U::Math.Max(0, U::Math.Min(m_nY, G::Draw.m_nScreenH - Layout::TotalH));

	Sidebar();
	Content();

	//Both headers act as a title bar
	if (IsClicked(m_nX, m_nY, Layout::TotalW, Layout::HeaderH))
	{
		m_pActive = this;
		m_nDragX = m_nMouseX - m_nX;
		m_nDragY = m_nMouseY - m_nY;
	}

	//The radar can be grabbed anywhere the menu doesn't cover it
	const bool bOnRadar = F::Radar.IsInside(m_nMouseX, m_nMouseY) && !IsInside(m_nX, m_nY, Layout::TotalW, Layout::TotalH);

	if (bOnRadar && IsClicked(m_nMouseX, m_nMouseY, 1, 1))
	{
		m_pActive = &F::Radar;
		m_nDragX = m_nMouseX - Vars::Radar.m_nX;
		m_nDragY = m_nMouseY - Vars::Radar.m_nY;
	}

	F::Radar.SetHighlighted(m_pActive == &F::Radar || (bOnRadar && IsHovered(m_nMouseX, m_nMouseY, 1, 1)));

	Popup();

	m_bMousePressed = false;
	m_nWheel = 0;

	if (!m_bMouseDown)
		m_pActive = nullptr;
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

	m_nColumnY[0] = m_nColumnY[1] = m_nY + HeaderH + GroupMargin;

	(this->*Page.m_pfDraw)();
}

void CFeatures_Menu::BeginGroup(const char* szTitle, int nColumn, int nContentH)
{
	using namespace Layout;

	const int x = m_nX + SidebarW + Gap + GroupMargin + (nColumn * (ContentW - (GroupMargin * 2) - GroupW));
	const int y = m_nColumnY[nColumn];
	const int h = nContentH ? (GroupHeaderH + nContentH + 18) : (m_nY + TotalH - GroupMargin - y);

	RoundedRect(x, y, GroupW, h, Theme::Group);
	RoundedRect(x, y, GroupW, GroupHeaderH - 1, Theme::GroupHeader, true, false); //Square where it meets the line under it
	G::Draw.Rect(x, y + GroupHeaderH - 1, GroupW, 1, Theme::Line);
	Text(EFonts::MENU_BOLD, x + GroupPad, y + (GroupHeaderH / 2), Theme::Text, TXT_CENTERY, szTitle);

	m_nColumnY[nColumn] += h + 10;

	m_nCurX = x + GroupPad;
	m_nCurY = y + GroupHeaderH + 9;
	m_nCurW = GroupW - (GroupPad * 2);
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

	RoundedRect(m_nCurX, y, nSize, nSize, bValue ? Theme::Accent : (bHovered ? Theme::Line : Theme::InputBorder));

	if (bValue)
		Icon(MenuIcons::Check, m_nCurX + 1, y + 1, Theme::Text);
	else
		RoundedRect(m_nCurX + 1, y + 1, nSize - 2, nSize - 2, Theme::Input);

	Text(EFonts::MENU_ITEM, m_nCurX + 24, m_nCurY + (Layout::RowH / 2), Theme::Text, TXT_CENTERY, szLabel);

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

	if (bTenths)
		sprintf_s(szValue, "(%i.%i)", nValue / 10, nValue % 10);
	else
		sprintf_s(szValue, "(%i)", nValue);

	Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + 12, Theme::TextMuted, TXT_CENTERY, szLabel);
	Text(EFonts::MENU_ITEM, m_nCurX + m_nCurW, m_nCurY + 12, Theme::Text, TXT_LEFT | TXT_CENTERY, szValue);

	RoundedRect(m_nCurX, nMidY - 8, 16, 16, IsHovered(m_nCurX, nMidY - 8, 16, 16) ? Theme::ControlHot : Theme::Control);
	G::Draw.Rect(m_nCurX + 5, nMidY - 1, 6, 2, Theme::Text);

	RoundedRect(nPlusX, nMidY - 8, 16, 16, IsHovered(nPlusX, nMidY - 8, 16, 16) ? Theme::ControlHot : Theme::Control);
	G::Draw.Rect(nPlusX + 5, nMidY - 1, 6, 2, Theme::Text);
	G::Draw.Rect(nPlusX + 7, nMidY - 3, 2, 6, Theme::Text);

	const int nFilled = (nTrackW * (nValue - nMin)) / (nMax - nMin);

	G::Draw.Rect(nTrackX, nMidY - 2, nTrackW, 4, Theme::Input);
	G::Draw.Rect(nTrackX, nMidY - 2, nFilled, 4, Theme::Accent);
	Icon(MenuIcons::Dot, nTrackX + nFilled - 8, nMidY - 8, { 255, 255, 255, 255 });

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

	Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + 12, Theme::TextMuted, TXT_CENTERY, szLabel);
	RoundedRect(m_nCurX, y, m_nCurW, 32, (bOpen || IsHovered(m_nCurX, y, m_nCurW, 32)) ? Theme::ControlHot : Theme::Control);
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

	Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + (Layout::RowH / 2), Theme::Text, TXT_CENTERY, szLabel);

	//A color close to the panel's, like the theme's own background, gets an outline so the swatch can still be seen
	if ((abs(clrValue.r() - Theme::Group.r()) + abs(clrValue.g() - Theme::Group.g()) + abs(clrValue.b() - Theme::Group.b())) < 60)
		RoundedRect(x - 1, y - 1, nSize + 2, nSize + 2, Theme::Line);

	RoundedRect(x, y, nSize, nSize, clrValue);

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

	Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + (Layout::RowH / 2), Theme::Text, TXT_CENTERY, szLabel);
	RoundedRect(x, y, w, 26, bBinding ? Theme::Accent : (IsHovered(x, y, w, 26) ? Theme::Line : Theme::InputBorder));
	RoundedRect(x + 1, y + 1, w - 2, 24, Theme::Input);
	Text(EFonts::MENU_ITEM, x + (w / 2), y + 13, Theme::Text, TXT_CENTERXY, strKey.c_str());

	m_nCurY += Layout::RowH;
}

bool CFeatures_Menu::Button(const char* szLabel)
{
	const int y = m_nCurY + 5;
	const bool bClicked = IsClicked(m_nCurX, y, m_nCurW, 32);

	RoundedRect(m_nCurX, y, m_nCurW, 32, IsHovered(m_nCurX, y, m_nCurW, 32) ? Theme::ControlHot : Theme::Control);
	Text(EFonts::MENU_ITEM, m_nCurX + (m_nCurW / 2), y + 16, Theme::Text, TXT_CENTERXY, szLabel);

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

	Text(EFonts::MENU_ITEM, m_nCurX, m_nCurY + 12, Theme::TextMuted, TXT_CENTERY, szLabel);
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
		RoundedRect(m_Popup.x - 1, m_Popup.y - 1, m_Popup.w + 2, m_Popup.h + 2, Theme::Line);
		RoundedRect(m_Popup.x, m_Popup.y, m_Popup.w, m_Popup.h, Theme::Control);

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
			G::Draw.Rect(m_Popup.x, y, m_Popup.w, Layout::ComboItemH, Theme::ControlHot);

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
	if (!m_bOpen || !Vars::Theme.m_bDim)
		return;

	G::Draw.Rect(0, 0, G::Draw.m_nScreenW, G::Draw.m_nScreenH, { 0, 0, 0, (255 * U::Math.Clamp(Vars::Theme.m_nDim, 10, 90)) / 100 });
}

Color CFeatures_Menu::GetAccent() const
{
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

#pragma region Drawing

void CFeatures_Menu::RoundedRect(int x, int y, int w, int h, const Color& clr, bool bRoundTop, bool bRoundBottom)
{
	const int r = U::Math.Min(Theme::Rounding, U::Math.Min(w, h) / 2);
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
