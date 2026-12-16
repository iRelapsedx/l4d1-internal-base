#pragma once

#include "../SDK/SDK.h"

//Everything the menu can change. The defaults match how the base behaves without a menu.
namespace Vars
{
	enum ETeams {
		TEAMS_BOTH = 0,
		TEAMS_SURVIVORS,
		TEAMS_INFECTED
	};

	enum EBox {
		BOX_OFF = 0,
		BOX_2D,
		BOX_3D
	};

	enum EHealth {
		HEALTH_OFF = 0,
		HEALTH_TEXT,
		HEALTH_BAR,
		HEALTH_BOTH
	};

	enum ELines {
		LINES_OFF = 0,
		LINES_BOTTOM,
		LINES_TOP,
		LINES_CENTER
	};

	enum EItems {
		ITEMS_OFF = 0,
		ITEMS_NAME,
		ITEMS_2D,
		ITEMS_3D
	};

	enum ERadar {
		RADAR_SQUARE = 0,
		RADAR_CIRCLE
	};

	enum EMethod {
		METHOD_PLAIN = 0,
		METHOD_SMOOTH,
		METHOD_SILENT,
		METHOD_PERFECT
	};

	enum ESort {
		SORT_CROSSHAIR = 0,
		SORT_DISTANCE
	};

	enum EHitbox {
		HITBOX_HEAD = 0,
		HITBOX_CHEST
	};

	enum EIcon {
		ICON_DEFAULT = 0,
		ICON_AVATAR
	};

	enum EMaterial {
		MATERIAL_ORIGINAL = 0,
		MATERIAL_DEBUG,
		MATERIAL_SHADED,
		MATERIAL_SHINY,
		MATERIAL_FLAT
	};

	enum EGlow {
		GLOW_BLUR = 0,
		GLOW_OUTLINE,
		GLOW_TF2
	};

	enum EGlowColor {
		GLOW_TEAM = 0,
		GLOW_HEALTH
	};

	enum EDesign {
		DESIGN_NITROGEN = 0,
		DESIGN_MONOLITH,
		DESIGN_EV0M,
		DESIGN_PRIMORDIAL,
		DESIGN_PANDORA,
		DESIGN_GILA,
		DESIGN_NEVERLOSE,
		DESIGN_HOLIA,
		DESIGN_COBALT,
		DESIGN_SYNTHETIC,
		DESIGN_SAKURA
	};

	enum EPreset {
		PRESET_ORANGE = 0,
		PRESET_BLUE,
		PRESET_PURPLE,
		PRESET_RED,
		PRESET_CUSTOM
	};

	struct Aimbot_t {
		bool m_bEnabled = true;
		int m_nKey = VK_XBUTTON2;
		int m_nFOV = 60;
		int m_nMethod = METHOD_SILENT;
		int m_nSmoothing = 5;
		int m_nSort = SORT_DISTANCE;
		int m_nHitbox = HITBOX_HEAD;
		bool m_bScanHitboxes = false;
		bool m_bAutoShoot = true;
		bool m_bAutoPistol = true;
		bool m_bAutoWall = true;
		bool m_bPlayers = true;
		bool m_bIgnoreTeam = true;
		bool m_bCommons = true;
		bool m_bIgnorePipebomb = true;
		bool m_bIgnoreBurning = true;
		bool m_bSpecials = true;
		bool m_bWitches = true;
		bool m_bIgnoreCalm = true;
	};

	struct Triggerbot_t {
		bool m_bEnabled = false;
		int m_nKey = 0;    //None means always on
		int m_nDelay = 0;  //Milliseconds the crosshair has to stay on the target
		bool m_bHeadOnly = false;
		bool m_bCommons = true;
		bool m_bSpecials = true;
		bool m_bWitches = true;
		bool m_bIgnoreCalm = true;
	};

	struct AutoShove_t {
		bool m_bEnabled = false;
		int m_nRange = 75; //The game's own shove range (z_gun_range)
		bool m_bCommons = true;
		bool m_bSpecials = true;
	};

	struct NoSpread_t {
		bool m_bEnabled = true;
		bool m_bSpread = true;
		bool m_bPunch = true;
		bool m_bNoInterp = true; //Animations switch right away, like they do on the server
	};

	struct Movement_t {
		bool m_bBunnyhop = true;
		bool m_bAutoStrafe = true;
		bool m_bAntiFallDamage = true;
	};

	struct Speed_t {
		bool m_bEnabled = true;
		int m_nKey = VK_XBUTTON1;
		int m_nExtraMoves = 5;
	};

	struct ESP_t {
		bool m_bEnabled = true;
		int m_nArrowRadius = 100;
		int m_nArrowDistance = 1000;
	};

	struct Players_t {
		bool m_bEnabled = true;
		bool m_bIgnoreTeam = false;
		int m_nTeams = TEAMS_BOTH;
		bool m_bName = true;
		bool m_bWeapon = true;
		bool m_bConditions = true;
		int m_nHealth = HEALTH_BAR;
		int m_nBox = BOX_OFF;
		int m_nLines = LINES_OFF;
		bool m_bArrows = false;
		Color m_clrName = { 255, 255, 255, 255 };
		Color m_clrWeapon = { 204, 204, 204, 255 };
	};

	struct Commons_t {
		bool m_bEnabled = true;
		bool m_bName = true;
		bool m_bConditions = true;
		int m_nBox = BOX_OFF;
		int m_nLines = LINES_OFF;
		bool m_bArrows = false;
	};

	struct Specials_t {
		bool m_bEnabled = true;
		bool m_bName = true;
		int m_nHealth = HEALTH_BAR;
		int m_nBox = BOX_OFF;
		int m_nLines = LINES_BOTTOM;
		bool m_bArrows = true;
	};

	struct Witches_t {
		bool m_bEnabled = true;
		bool m_bName = true;
		bool m_bConditions = true;
		int m_nBox = BOX_OFF;
		int m_nLines = LINES_OFF;
		bool m_bArrows = true;
	};

	struct Items_t {
		bool m_bEnabled = true;
		int m_nWeapons = ITEMS_NAME;
		int m_nAmmo = ITEMS_NAME;
		bool m_bActiveThrowables = true;
		bool m_bGuns = true;
		bool m_bHealing = true;
		bool m_bThrowables = true;
	};

	struct RadarIcon_t {
		bool m_bEnabled = true;
		bool m_bOutlines = true;
		int m_nSize = 24;
	};

	struct Radar_t {
		bool m_bEnabled = true;
		bool m_bCenterLines = true;
		int m_nStyle = RADAR_CIRCLE;
		int m_nRange = 1600;        //Distance from the center to the edge
		int m_nSize = 110;          //Same, but in pixels
		int m_nX = 200, m_nY = 200; //The center
		bool m_bIgnoreTeam = false;
		int m_nIconType = ICON_DEFAULT; //Only for players
		RadarIcon_t m_Players = { };
		RadarIcon_t m_Commons = { true, true, 4 };
		RadarIcon_t m_Specials = { };
		RadarIcon_t m_Witches = { };
	};

	struct ChamsGroup_t {
		bool m_bEnabled = true;
		bool m_bIgnoreZ = false;
		int m_nMaterial = MATERIAL_FLAT;
		int m_nAlpha = 20; //Percent
	};

	struct Chams_t {
		bool m_bEnabled = true;
		bool m_bSuppressLighting = true;
		bool m_bIgnoreTeam = false;
		bool m_bActiveWeapon = true;
		ChamsGroup_t m_Players = { };
		ChamsGroup_t m_Commons = { };
		ChamsGroup_t m_Specials = { };
		ChamsGroup_t m_Witches = { };
	};

	struct GlowGroup_t {
		bool m_bEnabled = true;
		int m_nAlpha = 100; //Percent
	};

	struct Glow_t {
		bool m_bEnabled = true;
		bool m_bSuppressLighting = true;
		int m_nStyle = GLOW_OUTLINE;
		int m_nScale = 50; //Tenths
		bool m_bIgnoreTeam = false;
		bool m_bActiveWeapon = true;
		int m_nColor = GLOW_TEAM;
		GlowGroup_t m_Players = { };
		GlowGroup_t m_Commons = { };
		GlowGroup_t m_Specials = { };
		GlowGroup_t m_Witches = { };
		bool m_bWeaponSpawns = true;
		bool m_bAmmoSpawns = true;
		int m_nItemAlpha = 100; //Percent
	};

	struct View_t {
		bool m_bNoVisualRecoil = true;
		bool m_bViewmodelFOV = true;
		int m_nViewmodelFOV = 100;
	};

	struct Thirdperson_t {
		bool m_bEnabled = false;
		int m_nKey = 0;          //Flips it on and off, none means always on
		int m_nDistance = 150;   //The game's own cam_idealdist
	};

	//The accent is Menu_t's. Everything except the design only changes the Nitrogen design.
	struct Theme_t {
		int m_nDesign = DESIGN_NITROGEN;
		int m_nPreset = PRESET_ORANGE;
		Color m_clrBackground = { 16, 16, 16, 255 }; //The other panel colors are worked out from it
		Color m_clrText = { 240, 240, 240, 255 };
		Color m_clrCustomAccent = { 220, 104, 48, 255 }; //Kept while a preset is picked, so Custom brings them back
		Color m_clrCustomBackground = { 16, 16, 16, 255 };
		Color m_clrCustomText = { 240, 240, 240, 255 };
		bool m_bRainbow = false;
		int m_nRainbowSpeed = 5;
		int m_nOpacity = 100;  //Percent
		int m_nRounding = 2;   //Corner radius in pixels
		bool m_bDim = false;   //Darkens the game while the menu is open
		int m_nDim = 40;       //Percent

		//The other designs' own extra windows. Where they sit is shared, so they stay put when the design changes.
		bool m_bMonolithKeybinds = false;
		bool m_bEv0mKeybinds = false;
		bool m_bEv0mSpectators = false;
		int m_nKeybindsX = 10, m_nKeybindsY = 300;
		int m_nSpectatorsX = 200, m_nSpectatorsY = 300;
	};

	struct Menu_t {
		int m_nKey = VK_INSERT;
		Color m_clrAccent = { 220, 104, 48, 255 };
		bool m_bDisplayInfo = false;
	};

	inline Aimbot_t Aimbot;
	inline Triggerbot_t Triggerbot;
	inline AutoShove_t AutoShove;
	inline NoSpread_t NoSpread;
	inline Movement_t Movement;
	inline Speed_t Speed;
	inline ESP_t ESP;
	inline Players_t Players;
	inline Commons_t Commons;
	inline Specials_t Specials;
	inline Witches_t Witches;
	inline Items_t Items;
	inline Radar_t Radar;
	inline Chams_t Chams;
	inline Glow_t Glow;
	inline View_t View;
	inline Thirdperson_t Thirdperson;
	inline Theme_t Theme;
	inline Menu_t Menu;

	void Reset();
}
