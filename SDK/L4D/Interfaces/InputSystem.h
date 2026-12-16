#pragma once

//inputsystem.dll, "InputSystemVersion001"
class IInputSystem
{
public:
	//IAppSystem
	virtual bool	Connect(void* pFactory) = 0;
	virtual void	Disconnect(void) = 0;
	virtual void*	QueryInterface(const char* szInterfaceName) = 0;
	virtual int		Init(void) = 0;
	virtual void	Shutdown(void) = 0;

	virtual void	AttachToWindow(void* hWnd) = 0;
	virtual void	DetachFromWindow(void) = 0;
	virtual void	EnableInput(bool bEnable) = 0; //While off the game gets no keys or mouse from the window
	virtual void	EnableMessagePump(bool bEnable) = 0;
	virtual void	PollInputState(void) = 0;
	virtual int		GetPollTick(void) const = 0;
	virtual bool	IsButtonDown(int nCode) const = 0;
	virtual int		GetButtonPressedTick(int nCode) const = 0;
	virtual int		GetButtonReleasedTick(int nCode) const = 0;
	virtual int		GetAnalogValue(int nCode) const = 0;
	virtual int		GetAnalogDelta(int nCode) const = 0;
	virtual int		GetEventCount(void) const = 0;
	virtual const void*	GetEventData(void) const = 0;
	virtual void	PostUserEvent(const void* pEvent) = 0;
	virtual int		GetJoystickCount(void) const = 0;
	virtual void	EnableJoystickInput(int nJoystick, bool bEnable) = 0;
	virtual void	EnableJoystickDiagonalPOV(int nJoystick, bool bEnable) = 0;
	virtual void	SampleDevices(void) = 0;
	virtual void	SetRumble(float flLeftMotor, float flRightMotor, int nUserId) = 0;
	virtual void	StopRumble(int nUserId) = 0;
	virtual void	ResetInputState(void) = 0; //Lets go of every key and button the game thinks is held
};

namespace I { inline IInputSystem* InputSystem = nullptr; }
