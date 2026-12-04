
#include "SDL_sysjoystick_c.h"

extern void Android_JoyConInit();
extern void Android_JoyConAddJoystick(SDL_joylist_item* item);
extern SDL_JoystickDevice *Android_JoyConQueryDevices();
extern bool Android_JoyConOpen(SDL_Joystick *joystick, SDL_JoystickDevice *device);