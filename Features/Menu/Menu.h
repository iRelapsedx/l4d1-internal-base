#pragma once

#include "../../SDK/SDK.h"

namespace Vars { struct ChamsGroup_t; }

class CFeatures_Menu
{
public:
	//Called every frame from EngineVGui::Paint
	void Render();

	//Background dim. Drawn before everything else, so only the game gets darker.
	void RenderDim();

	//The design's own extra windows, like keybinds and spectators. Drawn under the menu, and while it's closed too.
	void RenderWindows();

	//Called from WndProc, returns true if the game should not see the message
	bool OnMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

	inline bool IsOpen() const {
		return m_bOpen;
	}

	//The accent the theme uses right now, rainbow included. The radar uses it too.
	Color GetAccent() const;

	//For hotkeys, which don't do anything while the menu is open
	inline bool IsKeyDown(const int nKey) const {
		return (nKey && !m_bOpen && (GetAsyncKeyState(nKey) & 0x8000));
	}

private:
	struct Page_t {
		const char* m_szName;
		void (CFeatures_Menu::* m_pfDraw)();
	};

	struct Section_t {
		const char* m_szName;
		const char* const* m_pIcon;
		const char* m_szCategory; //The heading it's listed under, in the designs that group their sections
		std::vector<Page_t> m_vecPages; //A single page is opened directly, without a dropdown
	};

	enum class EPopup {
		NONE,
		COMBO,
		COLOR
	};

	//Something in a design's navigation that can be clicked. m_nPage is -1 for a whole section.
	struct Tab_t {
		int x, y, w, h;
		int m_nSection;
		int m_nPage;
	};

	//A row of a sidebar that lists the sections under their category headings. m_nSection is -1 for a heading.
	struct NavRow_t {
		int y; //Its middle
		int m_nSection;
		const char* m_szHeading;
	};

	struct Row_t {
		std::string m_strLeft, m_strRight;
		bool m_bActive;
	};

	//An extra window drawn this frame, so the menu can let it be dragged
	struct Window_t {
		int* m_pX;
		int* m_pY;
		int x, y, w, h;
	};

	struct Popup_t {
		EPopup m_nType = EPopup::NONE;
		int x = 0, y = 0, w = 0, h = 0;

		//COMBO
		int* m_pSelected = nullptr;
		const char* const* m_pItems = nullptr;
		int m_nItems = 0;

		//COLOR
		Color* m_pColor = nullptr;
		float m_flHue = 0.0f, m_flSat = 0.0f, m_flVal = 0.0f;
	};

private:
	//Pages
	void PageAimbot();
	void PageTargets();
	void PageAccuracy();
	void PageTriggerbot();
	void PageAutoShove();
	void PageMovement();
	void PagePlayers();
	void PageInfected();
	void PageWitches();
	void PageItems();
	void PageESP();
	void PageView();
	void PageChams();
	void PageChamsInfected();
	void PageChamsWitches();
	void PageGlow();
	void PageGlowInfected();
	void PageGlowItems();
	void PageRadar();
	void PageRadarInfected();
	void PageSettings();
	void PageConfigs();
	void PageThemes();
	void PageCredits();

	//Designs. Each draws its own window and navigation, then the page inside it.
	int GetDesign() const;
	void DesignNitrogen();
	void DesignMonolith();
	void DesignEv0m();
	void DesignPrimordial();
	void DesignPandora();
	void DesignGila();
	void DesignNeverlose();
	void DesignHolia();
	void DesignCobalt();
	void DesignSynthetic();
	void DesignSakura();
	std::vector<NavRow_t> CategoryRows(int y, int nToItem, int nItemStep, int nToHeading) const; //y is the first heading's middle
	void ListWindow(const char* szTitle, const char* const* pIcon, const std::vector<Row_t>& vecRows, int& nX, int& nY);

	//Layout
	void Sidebar();
	void Content();
	void SelectSection(int nSection);
	void DragArea(int x, int y, int w, int h); //Grabbing the window there moves it
	void BeginPage(int x, int y, int w, int nBottom, int nHeaderH, int nColumnGap, int nRowGap); //Two columns of groups between x and x + w
	void BeginGroup(const char* szTitle, int nColumn, int nContentH = 0); //0 = fill the rest of the column

	//Widgets
	void Checkbox(const char* szLabel, bool& bValue);
	void Slider(const char* szLabel, int& nValue, int nMin, int nMax, bool bTenths = false); //bTenths: 15 is shown as 1.5
	void Combobox(const char* szLabel, int& nValue, const char* const* pItems, int nItems);
	void Colorpicker(const char* szLabel, Color& clrValue);
	void Binder(const char* szLabel, int& nKey);
	bool Button(const char* szLabel);
	bool TextField(const char* szLabel, std::string& strValue, size_t nMax); //True once Enter is pressed in it
	void Label(const char* szText, const Color& clr);
	void ChamsGroup(Vars::ChamsGroup_t& Group); //What all the chams have in common

	//Popups are drawn last so they end up on top of everything
	void Popup();
	void PopupCombo();
	void PopupColor();

	//Drawing helpers
	void RoundedRect(int x, int y, int w, int h, const Color& clr, bool bRoundTop = true, bool bRoundBottom = true);
	void RoundedRectR(int x, int y, int w, int h, const Color& clr, int nRadius, bool bRoundTop = true, bool bRoundBottom = true);
	void Icon(const char* const* pIcon, int x, int y, const Color& clr);
	void Text(const EFonts& font, int x, int y, const Color& clr, short nAlign, const char* szText);

	//Input helpers
	bool IsInside(int x, int y, int w, int h) const;
	bool IsHovered(int x, int y, int w, int h) const;
	bool IsClicked(int x, int y, int w, int h);

	void SetOpen(bool bOpen);
	void Bind(int nKey);
	void Type(unsigned int nChar);

	//Theme
	void UpdateTheme();
	void ApplyPreset(int nPreset);
	bool MatchesPreset(int nPreset) const;
	static Color Rainbow(const Color& clrBase, int nSpeed, double flSeconds);

	//Configs page
	void CreateConfig();
	void SetStatus(const char* szStatus, bool bError);

	const std::vector<Section_t>& GetSections() const;
	std::string GetKeyName(int nKey) const;

private:
	bool m_bOpen = false;
	bool m_bPlaced = false;
	int m_nX = 0, m_nY = 0;
	int m_nW = 0, m_nH = 0; //The design's window size

	//Navigation
	int m_nSection = 1;
	int m_nPage = 0;
	int m_nExpanded = 1;

	//Pandora's rail: whether it shows the section names, and how far it has slid open (0 - 1)
	bool m_bRailOpen = false;
	float m_flRail = 0.0f;
	unsigned long long m_nRailTick = 0u;

	std::vector<Tab_t> m_vecTabs;       //The design's navigation this frame
	std::vector<Window_t> m_vecWindows; //The extra windows this frame

	//Where the groups go, set by the design
	int m_nColumnX[2] = { };
	int m_nGroupW = 0;
	int m_nGroupHeaderH = 0;
	int m_nGroupGap = 0;
	int m_nContentBottom = 0;

	//Where the next widget goes
	int m_nCurX = 0, m_nCurY = 0, m_nCurW = 0;
	int m_nColumnY[2] = { };

	//Mouse
	int m_nMouseX = 0, m_nMouseY = 0;
	int m_nDragX = 0, m_nDragY = 0;
	bool m_bMouseDown = false;
	bool m_bMousePressed = false;
	unsigned int m_nSwallowed = 0u;      //Buttons whose press went to the menu, so their release should as well
	const void* m_pActive = nullptr;     //What's being dragged
	int* m_pBinding = nullptr;           //What's waiting for a key
	std::string* m_pTyping = nullptr;    //What keys type into
	std::string* m_pSubmitted = nullptr; //Enter was pressed in it
	size_t m_nTypingMax = 0u;
	int m_nWheel = 0;                    //Mouse wheel notches since the last frame, up is positive

	Popup_t m_Popup = { };
	bool m_bInPopup = false;

	int m_nAppliedPreset = -1; //So a newly picked preset can be told apart from colors changed by hand

	//Configs page
	std::string m_strNewConfig;
	std::string m_strConfig;         //The one picked in the list
	int m_nConfigScroll = 0;
	bool m_bConfirmDelete = false;
	std::string m_strStatus;
	bool m_bStatusError = false;
	ULONGLONG m_nStatusTime = 0u;
	ULONGLONG m_nRefreshTime = 0u;
};

namespace F { inline CFeatures_Menu Menu; }
