#pragma once

/*
// The versions the game was made with. Only what comes before the functions we need is listed.
*/

//Two 32 bit parts: the account, and what kind of account it is
typedef unsigned long long SteamID_t;

class ISteamFriends
{
public:
	virtual const char*		GetPersonaName(void) = 0;
	virtual void			SetPersonaName(const char* szName) = 0;
	virtual int				GetPersonaState(void) = 0;
	virtual int				GetFriendCount(int nFlags) = 0;
	virtual SteamID_t		GetFriendByIndex(int nIndex, int nFlags) = 0;
	virtual int				GetFriendRelationship(SteamID_t nSteamID) = 0;
	virtual int				GetFriendPersonaState(SteamID_t nSteamID) = 0;
	virtual const char*		GetFriendPersonaName(SteamID_t nSteamID) = 0;
	virtual int				GetFriendAvatar(SteamID_t nSteamID, int nAvatarSize) = 0; //0 = 32x32, 1 = 64x64
};

class ISteamUser
{
public:
	virtual int				GetHSteamUser(void) = 0;
	virtual bool			BLoggedOn(void) = 0;
	virtual SteamID_t*		GetSteamID(SteamID_t* pSteamID) = 0; //Gives back a CSteamID, which is handed back through a pointer the caller passes
};

class ISteamUtils
{
public:
	virtual unsigned int	GetSecondsSinceAppActive(void) = 0;
	virtual unsigned int	GetSecondsSinceComputerActive(void) = 0;
	virtual int				GetConnectedUniverse(void) = 0;
	virtual unsigned int	GetServerRealTime(void) = 0;
	virtual const char*		GetIPCountry(void) = 0;
	virtual bool			GetImageSize(int nImage, unsigned int* pWidth, unsigned int* pHeight) = 0;
	virtual bool			GetImageRGBA(int nImage, unsigned char* pBuffer, int nBufferSize) = 0;
};

class ISteamClient
{
public:
	virtual int				CreateSteamPipe(void) = 0;
	virtual bool			ReleaseSteamPipe(int nPipe) = 0;
	virtual int				ConnectToGlobalUser(int nPipe) = 0;
	virtual int				CreateLocalUser(int* pPipe, int nAccountType) = 0;
	virtual void			ReleaseUser(int nPipe, int nUser) = 0;
	virtual void*			GetISteamUser(int nUser, int nPipe, const char* szVersion) = 0;
	virtual void*			GetISteamGameServer(int nUser, int nPipe, const char* szVersion) = 0;
	virtual void			SetLocalIPBinding(unsigned int nIP, unsigned short nPort) = 0;
	virtual ISteamFriends*	GetISteamFriends(int nUser, int nPipe, const char* szVersion) = 0;
	virtual ISteamUtils*	GetISteamUtils(int nPipe, const char* szVersion) = 0;
};
