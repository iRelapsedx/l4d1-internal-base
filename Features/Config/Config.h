#pragma once

#include "../../SDK/SDK.h"

#include <filesystem>

//Every setting in Vars, saved as a text file in the game's folder: left 4 dead\Nitrogen\Configs\<name>.cfg
class CFeatures_Config
{
public:
	//Names without the extension, sorted, as they were when the folder was last read
	inline const std::vector<std::string>& GetConfigs() const {
		return m_vecConfigs;
	}

	void Refresh();

	bool Save(const std::string& strName) const;
	bool Load(const std::string& strName) const; //Anything the file leaves out goes back to its default
	bool Remove(const std::string& strName) const;
	bool Exists(const std::string& strName) const;
	void OpenFolder() const;

	//Letters, digits, spaces, - and _, at most MaxName of them, and not a name Windows keeps for itself
	static bool IsValidName(const std::string& strName);
	static constexpr size_t MaxName = 24u;

	std::filesystem::path GetFolder() const;

private:
	std::filesystem::path GetPath(const std::string& strName) const;

private:
	std::vector<std::string> m_vecConfigs;
};

namespace F { inline CFeatures_Config Config; }