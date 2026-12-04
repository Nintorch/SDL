
#include "SDL_sysjoystick_c.h"

extern void Android_JoyConInit();
extern void Android_JoyConQuit();
extern void Android_JoyConAddJoystick(SDL_joylist_item* item);
extern SDL_JoystickDevice *Android_JoyConQueryDevices();
extern bool Android_JoyConOpen(SDL_Joystick *joystick, SDL_JoystickDevice *device);
extern bool Android_JoyConClose(SDL_Joystick *joystick);
extern bool Android_JoyConUpdate(SDL_Joystick *joystick);
extern bool Android_JoyConOnJoyButton(int device_id, int button, bool down);
extern bool Android_JoyConOnJoyAxis(int device_id, int axis, float value);
extern bool Android_JoyConOnJoySensor(int device_id, SDL_SensorType sensor, Uint64 sensor_timestamp, float x, float y, float z);
extern bool Android_JoyConRumble(SDL_Joystick *joystick, Uint16 low_frequency_rumble, Uint16 high_frequency_rumble);
extern bool Android_JoyConSetLED(SDL_Joystick *joystick, Uint8 red, Uint8 green, Uint8 blue);
extern bool Android_JoyConSetSensorsEnabled(SDL_Joystick *joystick, bool enabled);