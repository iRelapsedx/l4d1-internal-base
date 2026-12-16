#include "Config.h"

#include "../Vars.h"

#include <shellapi.h>
#include <algorithm>
#include <sstream>

namespace
{
	struct Entry_t
	{
		enum class EType {
			BOOL,
			INT,
			KEY,
			MENU_KEY, //A keyboard key, there would be no way into the menu otherwise
			COLOR
		};

		Entry_t(const char* szName, bool& bValue)
			: m_szName(szName), m_nType(EType::BOOL), m_pValue(&bValue) { }

		Entry_t(const char* szName, int& nValue, int nMin, int nMax)
			: m_szName(szName), m_nType(EType::INT), m_pValue(&nValue), m_nMin(nMin), m_nMax(nMax) { }

		Entry_t(const char* szName, int& nKey, EType nType)
			: m_szName(szName), m_nType(nType), m_pValue(&nKey) { }

		Entry_t(const char* szName, Color& clrValue)
			: m_szName(szName), m_nType(EType::COLOR), m_pValue(&clrValue) { }

		const char* m_szName;
		EType m_nType;
		void* m_pValue;
		int m_nMin = 0, m_nMax = 0;
	};
}

//The name in the file is the variable's own, like Aimbot.m_nFOV. The ranges are the menu's, so a hand-edited file can't go past them.
#define ENTRY(var)                Entry_t(#var, Vars::var)
#define ENTRY_INT(var, min, max)  Entry_t(#var, Vars::var, min, max)
#define ENTRY_KEY(var)            Entry_t(#var, Vars::var, Entry_t::EType::KEY)
#define ENTRY_MENU_KEY(var)       Entry_t(#var, Vars::var, Entry_t::EType::MENU_KEY)

static const std::vector<Entry_t>& GetEntries()
{
	static const std::vector<Entry_t> vecEntries = {
		ENTRY(Aimbot.m_bEnabled),
		ENTRY_KEY(Aimbot.m_nKey),
		ENTRY_INT(Aimbot.m_nFOV, 1, 180),
		ENTRY_INT(Aimbot.m_nMethod, Vars::METHOD_PLAIN, Vars::METHOD_PERFECT),
		ENTRY_INT(Aimbot.m_nSmoothing, 1, 30),
		ENTRY_INT(Aimbot.m_nSort, Vars::SORT_CROSSHAIR, Vars::SORT_DISTANCE),
		ENTRY_INT(Aimbot.m_nHitbox, Vars::HITBOX_HEAD, Vars::HITBOX_CHEST),
		ENTRY(Aimbot.m_bScanHitboxes),
		ENTRY(Aimbot.m_bAutoShoot),
		ENTRY(Aimbot.m_bAutoPistol),
		ENTRY(Aimbot.m_bAutoWall),
		ENTRY(Aimbot.m_bPlayers),
		ENTRY(Aimbot.m_bIgnoreTeam),
		ENTRY(Aimbot.m_bCommons),
		ENTRY(Aimbot.m_bIgnorePipebomb),
		ENTRY(Aimbot.m_bIgnoreBurning),
		ENTRY(Aimbot.m_bSpecials),
		ENTRY(Aimbot.m_bWitches),
		ENTRY(Aimbot.m_bIgnoreCalm),

		ENTRY(Triggerbot.m_bEnabled),
		ENTRY_KEY(Triggerbot.m_nKey),
		ENTRY_INT(Triggerbot.m_nDelay, 0, 500),
		ENTRY(Triggerbot.m_bHeadOnly),
		ENTRY(Triggerbot.m_bCommons),
		ENTRY(Triggerbot.m_bSpecials),
		ENTRY(Triggerbot.m_bWitches),
		ENTRY(Triggerbot.m_bIgnoreCalm),

		ENTRY(AutoShove.m_bEnabled),
		ENTRY_INT(AutoShove.m_nRange, 30, 100),
		ENTRY(AutoShove.m_bCommons),
		ENTRY(AutoShove.m_bSpecials),

		ENTRY(NoSpread.m_bEnabled),
		ENTRY(NoSpread.m_bSpread),
		ENTRY(NoSpread.m_bPunch),
		ENTRY(NoSpread.m_bNoInterp),

		ENTRY(Movement.m_bBunnyhop),
		ENTRY(Movement.m_bAutoStrafe),
		ENTRY(Movement.m_bAntiFallDamage),

		ENTRY(Speed.m_bEnabled),
		ENTRY_KEY(Speed.m_nKey),
		ENTRY_INT(Speed.m_nExtraMoves, 0, 13),

		ENTRY(ESP.m_bEnabled),
		ENTRY_INT(ESP.m_nArrowRadius, 30, 350),
		ENTRY_INT(ESP.m_nArrowDistance, 100, 2500),

		ENTRY(Players.m_bEnabled),
		ENTRY(Players.m_bIgnoreTeam),
		ENTRY_INT(Players.m_nTeams, Vars::TEAMS_BOTH, Vars::TEAMS_INFECTED),
		ENTRY(Players.m_bName),
		ENTRY(Players.m_bWeapon),
		ENTRY(Players.m_bConditions),
		ENTRY_INT(Players.m_nHealth, Vars::HEALTH_OFF, Vars::HEALTH_BOTH),
		ENTRY_INT(Players.m_nBox, Vars::BOX_OFF, Vars::BOX_3D),
		ENTRY_INT(Players.m_nLines, Vars::LINES_OFF, Vars::LINES_CENTER),
		ENTRY(Players.m_bArrows),
		ENTRY(Players.m_clrName),
		ENTRY(Players.m_clrWeapon),

		ENTRY(Commons.m_bEnabled),
		ENTRY(Commons.m_bName),
		ENTRY(Commons.m_bConditions),
		ENTRY_INT(Commons.m_nBox, Vars::BOX_OFF, Vars::BOX_3D),
		ENTRY_INT(Commons.m_nLines, Vars::LINES_OFF, Vars::LINES_CENTER),
		ENTRY(Commons.m_bArrows),

		ENTRY(Specials.m_bEnabled),
		ENTRY(Specials.m_bName),
		ENTRY_INT(Specials.m_nHealth, Vars::HEALTH_OFF, Vars::HEALTH_BOTH),
		ENTRY_INT(Specials.m_nBox, Vars::BOX_OFF, Vars::BOX_3D),
		ENTRY_INT(Specials.m_nLines, Vars::LINES_OFF, Vars::LINES_CENTER),
		ENTRY(Specials.m_bArrows),

		ENTRY(Witches.m_bEnabled),
		ENTRY(Witches.m_bName),
		ENTRY(Witches.m_bConditions),
		ENTRY_INT(Witches.m_nBox, Vars::BOX_OFF, Vars::BOX_3D),
		ENTRY_INT(Witches.m_nLines, Vars::LINES_OFF, Vars::LINES_CENTER),
		ENTRY(Witches.m_bArrows),

		ENTRY(Items.m_bEnabled),
		ENTRY_INT(Items.m_nWeapons, Vars::ITEMS_OFF, Vars::ITEMS_3D),
		ENTRY_INT(Items.m_nAmmo, Vars::ITEMS_OFF, Vars::ITEMS_3D),
		ENTRY(Items.m_bActiveThrowables),
		ENTRY(Items.m_bGuns),
		ENTRY(Items.m_bHealing),
		ENTRY(Items.m_bThrowables),

		ENTRY(Radar.m_bEnabled),
		ENTRY(Radar.m_bCenterLines),
		ENTRY_INT(Radar.m_nStyle, Vars::RADAR_SQUARE, Vars::RADAR_CIRCLE),
		ENTRY_INT(Radar.m_nRange, 200, 3500),
		ENTRY_INT(Radar.m_nSize, 30, 200),
		ENTRY_INT(Radar.m_nX, 0, 16384), //The radar keeps itself on the screen
		ENTRY_INT(Radar.m_nY, 0, 16384),
		ENTRY(Radar.m_bIgnoreTeam),
		ENTRY_INT(Radar.m_nIconType, Vars::ICON_DEFAULT, Vars::ICON_AVATAR),
		ENTRY(Radar.m_Players.m_bEnabled),
		ENTRY(Radar.m_Players.m_bOutlines),
		ENTRY_INT(Radar.m_Players.m_nSize, 18, 34),
		ENTRY(Radar.m_Commons.m_bEnabled),
		ENTRY(Radar.m_Commons.m_bOutlines),
		ENTRY_INT(Radar.m_Commons.m_nSize, 4, 8),
		ENTRY(Radar.m_Specials.m_bEnabled),
		ENTRY(Radar.m_Specials.m_bOutlines),
		ENTRY_INT(Radar.m_Specials.m_nSize, 18, 34),
		ENTRY(Radar.m_Witches.m_bEnabled),
		ENTRY(Radar.m_Witches.m_bOutlines),
		ENTRY_INT(Radar.m_Witches.m_nSize, 18, 34),

		ENTRY(Chams.m_bEnabled),
		ENTRY(Chams.m_bSuppressLighting),
		ENTRY(Chams.m_bIgnoreTeam),
		ENTRY(Chams.m_bActiveWeapon),
		ENTRY(Chams.m_Players.m_bEnabled),
		ENTRY(Chams.m_Players.m_bIgnoreZ),
		ENTRY_INT(Chams.m_Players.m_nMaterial, Vars::MATERIAL_ORIGINAL, Vars::MATERIAL_FLAT),
		ENTRY_INT(Chams.m_Players.m_nAlpha, 10, 100),
		ENTRY(Chams.m_Commons.m_bEnabled),
		ENTRY(Chams.m_Commons.m_bIgnoreZ),
		ENTRY_INT(Chams.m_Commons.m_nMaterial, Vars::MATERIAL_ORIGINAL, Vars::MATERIAL_FLAT),
		ENTRY_INT(Chams.m_Commons.m_nAlpha, 10, 100),
		ENTRY(Chams.m_Specials.m_bEnabled),
		ENTRY(Chams.m_Specials.m_bIgnoreZ),
		ENTRY_INT(Chams.m_Specials.m_nMaterial, Vars::MATERIAL_ORIGINAL, Vars::MATERIAL_FLAT),
		ENTRY_INT(Chams.m_Specials.m_nAlpha, 10, 100),
		ENTRY(Chams.m_Witches.m_bEnabled),
		ENTRY(Chams.m_Witches.m_bIgnoreZ),
		ENTRY_INT(Chams.m_Witches.m_nMaterial, Vars::MATERIAL_ORIGINAL, Vars::MATERIAL_FLAT),
		ENTRY_INT(Chams.m_Witches.m_nAlpha, 10, 100),

		ENTRY(Glow.m_bEnabled),
		ENTRY(Glow.m_bSuppressLighting),
		ENTRY_INT(Glow.m_nStyle, Vars::GLOW_BLUR, Vars::GLOW_TF2),
		ENTRY_INT(Glow.m_nScale, 1, 50),
		ENTRY(Glow.m_bIgnoreTeam),
		ENTRY(Glow.m_bActiveWeapon),
		ENTRY_INT(Glow.m_nColor, Vars::GLOW_TEAM, Vars::GLOW_HEALTH),
		ENTRY(Glow.m_Players.m_bEnabled),
		ENTRY_INT(Glow.m_Players.m_nAlpha, 10, 100),
		ENTRY(Glow.m_Commons.m_bEnabled),
		ENTRY_INT(Glow.m_Commons.m_nAlpha, 10, 100),
		ENTRY(Glow.m_Specials.m_bEnabled),
		ENTRY_INT(Glow.m_Specials.m_nAlpha, 10, 100),
		ENTRY(Glow.m_Witches.m_bEnabled),
		ENTRY_INT(Glow.m_Witches.m_nAlpha, 10, 100),
		ENTRY(Glow.m_bWeaponSpawns),
		ENTRY(Glow.m_bAmmoSpawns),
		ENTRY_INT(Glow.m_nItemAlpha, 10, 100),

		ENTRY(View.m_bNoVisualRecoil),
		ENTRY(View.m_bViewmodelFOV),
		ENTRY_INT(View.m_nViewmodelFOV, 1, 200),

		ENTRY(Thirdperson.m_bEnabled),
		ENTRY_KEY(Thirdperson.m_nKey),
		ENTRY_INT(Thirdperson.m_nDistance, 50, 300),

		ENTRY_INT(Theme.m_nDesign, Vars::DESIGN_NITROGEN, Vars::DESIGN_NEVERLOSE),
		ENTRY_INT(Theme.m_nPreset, Vars::PRESET_ORANGE, Vars::PRESET_CUSTOM),
		ENTRY(Theme.m_clrBackground),
		ENTRY(Theme.m_clrText),
		ENTRY(Theme.m_clrCustomAccent),
		ENTRY(Theme.m_clrCustomBackground),
		ENTRY(Theme.m_clrCustomText),
		ENTRY(Theme.m_bRainbow),
		ENTRY_INT(Theme.m_nRainbowSpeed, 1, 10),
		ENTRY_INT(Theme.m_nOpacity, 20, 100),
		ENTRY_INT(Theme.m_nRounding, 0, 8),
		ENTRY(Theme.m_bDim),
		ENTRY_INT(Theme.m_nDim, 10, 90),
		ENTRY(Theme.m_bMonolithKeybinds),
		ENTRY(Theme.m_bEv0mKeybinds),
		ENTRY(Theme.m_bEv0mSpectators),
		ENTRY_INT(Theme.m_nKeybindsX, 0, 16384), //The windows keep themselves on the screen
		ENTRY_INT(Theme.m_nKeybindsY, 0, 16384),
		ENTRY_INT(Theme.m_nSpectatorsX, 0, 16384),
		ENTRY_INT(Theme.m_nSpectatorsY, 0, 16384),

		ENTRY_MENU_KEY(Menu.m_nKey),
		ENTRY(Menu.m_clrAccent),
		ENTRY(Menu.m_bDisplayInfo)
	};

	return vecEntries;
}

static std::string Trim(const std::string& str)
{
	const size_t nStart = str.find_first_not_of(" \t\r");

	if (nStart == std::string::npos)
		return { };

	return str.substr(nStart, str.find_last_not_of(" \t\r") - nStart + 1u);
}

static bool IsMouseButton(const int nKey)
{
	return (nKey == VK_LBUTTON || nKey == VK_RBUTTON || nKey == VK_MBUTTON || nKey == VK_XBUTTON1 || nKey == VK_XBUTTON2);
}

static void Apply(const Entry_t& Entry, std::istringstream& Value)
{
	switch (Entry.m_nType)
	{
		case Entry_t::EType::BOOL:
		{
			int n = 0;

			if (Value >> n)
				*static_cast<bool*>(Entry.m_pValue) = (n != 0);

			break;
		}

		case Entry_t::EType::INT:
		{
			int n = 0;

			if (Value >> n)
				*static_cast<int*>(Entry.m_pValue) = U::Math.Clamp(n, Entry.m_nMin, Entry.m_nMax);

			break;
		}

		//A key that isn't one keeps the default
		case Entry_t::EType::KEY:
		case Entry_t::EType::MENU_KEY:
		{
			int n = 0;

			if (!(Value >> n) || n < 0 || n > 0xFE)
				break;

			if (Entry.m_nType == Entry_t::EType::MENU_KEY && (n == 0 || IsMouseButton(n)))
				break;

			*static_cast<int*>(Entry.m_pValue) = n;
			break;
		}

		case Entry_t::EType::COLOR:
		{
			int r = 0, g = 0, b = 0, a = 0;

			if (Value >> r >> g >> b >> a)
				*static_cast<Color*>(Entry.m_pValue) = { U::Math.Clamp(r, 0, 255), U::Math.Clamp(g, 0, 255), U::Math.Clamp(b, 0, 255), U::Math.Clamp(a, 0, 255) };

			break;
		}
	}
}

void CFeatures_Config::Refresh()
{
	m_vecConfigs.clear();

	std::error_code ec;

	for (std::filesystem::directory_iterator it(GetFolder(), ec), end; !ec && it != end; it.increment(ec))
	{
		const std::filesystem::path& Path = it->path();

		if (!it->is_regular_file(ec) || _wcsicmp(Path.extension().c_str(), L".cfg") != 0)
			continue;

		const std::string strName = Path.stem().u8string();

		if (IsValidName(strName))
			m_vecConfigs.push_back(strName);
	}

	std::sort(m_vecConfigs.begin(), m_vecConfigs.end(), [](const std::string& a, const std::string& b) {
		return (_stricmp(a.c_str(), b.c_str()) < 0);
	});
}

bool CFeatures_Config::Save(const std::string& strName) const
{
	if (!IsValidName(strName))
		return false;

	std::error_code ec;
	std::filesystem::create_directories(GetFolder(), ec);

	std::ofstream File(GetPath(strName), std::ios::out | std::ios::trunc);

	if (!File)
		return false;

	File << "//Nitrogen config\n";

	for (const Entry_t& Entry : GetEntries())
	{
		File << Entry.m_szName << " = ";

		switch (Entry.m_nType)
		{
			case Entry_t::EType::BOOL:
				File << (*static_cast<const bool*>(Entry.m_pValue) ? 1 : 0);
				break;

			case Entry_t::EType::COLOR:
			{
				const Color& clr = *static_cast<const Color*>(Entry.m_pValue);
				File << clr.r() << ' ' << clr.g() << ' ' << clr.b() << ' ' << clr.a();
				break;
			}

			default:
				File << *static_cast<const int*>(Entry.m_pValue);
				break;
		}

		File << '\n';
	}

	File.flush();

	return File.good();
}

bool CFeatures_Config::Load(const std::string& strName) const
{
	if (!IsValidName(strName))
		return false;

	std::ifstream File(GetPath(strName));

	if (!File)
		return false;

	static const std::map<std::string, const Entry_t*> mapEntries = [] {
		std::map<std::string, const Entry_t*> map;

		for (const Entry_t& Entry : GetEntries())
			map[Entry.m_szName] = &Entry;

		return map;
	}();

	Vars::Reset();

	std::string strLine;

	while (std::getline(File, strLine))
	{
		const size_t nEquals = strLine.find('=');

		if (nEquals == std::string::npos)
			continue;

		const auto it = mapEntries.find(Trim(strLine.substr(0u, nEquals)));

		if (it == mapEntries.end())
			continue;

		std::istringstream Value(strLine.substr(nEquals + 1u));
		Apply(*it->second, Value);
	}

	return true;
}

bool CFeatures_Config::Remove(const std::string& strName) const
{
	if (!IsValidName(strName))
		return false;

	std::error_code ec;
	return std::filesystem::remove(GetPath(strName), ec);
}

bool CFeatures_Config::Exists(const std::string& strName) const
{
	if (!IsValidName(strName))
		return false;

	std::error_code ec;
	return std::filesystem::is_regular_file(GetPath(strName), ec);
}

void CFeatures_Config::OpenFolder() const
{
	std::error_code ec;
	std::filesystem::create_directories(GetFolder(), ec);

	ShellExecuteW(nullptr, L"open", GetFolder().c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

bool CFeatures_Config::IsValidName(const std::string& strName)
{
	if (strName.empty() || strName.size() > MaxName)
		return false;

	for (const char c : strName)
	{
		const bool bLetter = ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'));

		if (!bLetter && c != ' ' && c != '-' && c != '_')
			return false;
	}

	//Windows drops spaces from the ends of file names
	if (strName.front() == ' ' || strName.back() == ' ')
		return false;

	//These are devices on Windows, even with an extension
	static const char* const szReserved[] = {
		"CON", "PRN", "AUX", "NUL",
		"COM1", "COM2", "COM3", "COM4", "COM5", "COM6", "COM7", "COM8", "COM9",
		"LPT1", "LPT2", "LPT3", "LPT4", "LPT5", "LPT6", "LPT7", "LPT8", "LPT9"
	};

	for (const char* const szName : szReserved)
	{
		if (_stricmp(strName.c_str(), szName) == 0)
			return false;
	}

	return true;
}

std::filesystem::path CFeatures_Config::GetFolder() const
{
	wchar_t szGame[MAX_PATH] = { };
	GetModuleFileNameW(nullptr, szGame, MAX_PATH);

	return (std::filesystem::path(szGame).parent_path() / L"Nitrogen" / L"Configs");
}

std::filesystem::path CFeatures_Config::GetPath(const std::string& strName) const
{
	return (GetFolder() / std::filesystem::u8path(strName + ".cfg"));
}