#include "SDL_android_joycon_combined_c.h"
#include "../usb_ids.h"
#include <stdio.h>

/*
    TODO:
    Close
    Capabilities
*/

#define JOY_CON_ITEM_COUNT 8

enum
{
    SDL_GAMEPAD_BUTTON_SWITCH_SHARE = SDL_GAMEPAD_BUTTON_MISC1,
    SDL_GAMEPAD_BUTTON_SWITCH_ZL = SDL_GAMEPAD_BUTTON_TOUCHPAD,
    SDL_GAMEPAD_BUTTON_SWITCH_ZR,
    SDL_GAMEPAD_NUM_SWITCH_BUTTONS,
};

typedef struct JoyConItem {
    SDL_JoystickID instance_id;
    SDL_Joystick *joystick;
    SDL_joylist_item *left;
    SDL_joylist_item *right;
} JoyConItem;

static JoyConItem joy_con_items[JOY_CON_ITEM_COUNT]; // Should be enough

void Android_JoyConInit()
{
    // printf("SDLJoy Android_JoyConInit\n");
    SDL_zeroa(joy_con_items);
}

void Android_JoyConAddJoystick(SDL_joylist_item* item)
{
    // printf("SDLJoy Android_JoyConAddJoystick %x %x\n", item->vendor_id, item->product_id);
    if (item->vendor_id != USB_VENDOR_NINTENDO) {
        return;
    }

    bool is_left = item->product_id == USB_PRODUCT_NINTENDO_SWITCH_JOYCON_LEFT;
    bool is_right = item->product_id == USB_PRODUCT_NINTENDO_SWITCH_JOYCON_RIGHT;

    if (!is_left && !is_right) {
        return;
    }

    for (int i = 0; i < JOY_CON_ITEM_COUNT; i++) {
        JoyConItem *jcitem = joy_con_items + i;
        if (is_left && jcitem->left == NULL) {
            // printf("SDLJoy Android_JoyConAddJoystick set left for %d\n", i);
            jcitem->left = item;
        } else if (is_right && jcitem->right == NULL) {
            // printf("SDLJoy Android_JoyConAddJoystick set right for %d\n", i);
            jcitem->right = item;
        }
        
        if (jcitem->left && jcitem->right && !jcitem->instance_id) {
            // printf("SDLJoy Android_JoyConAddJoystick init %d\n", i);
            jcitem->left->joycon_combined = true;
            jcitem->right->joycon_combined = true;
            jcitem->instance_id = SDL_GetNextObjectID();
        }
    }
}

static SDL_JoystickDevice *Android_JoyConCreateJoystickDevice(JoyConItem *item)
{
    SDL_JoystickDevice *device = SDL_CreateJoystickDevice(&SDL_ANDROID_JoystickDriver, sizeof(bool));
    if (!device) {
        return NULL;
    }

    device->internal = (SDL_JoystickDeviceData *)item;
    device->instance_id = item->instance_id;
    device->unique_id = &device->instance_id;
    device->unique_id_len = sizeof(device->instance_id);
    *(bool*)(device + 1) = true;

    device->name = SDL_strdup("Nintendo Switch Joy-Con (L/R)");
    if (!device->name) {
        SDL_DestroyJoystickDevice(device);
        return NULL;
    }
    device->guid = SDL_CreateJoystickGUID(SDL_HARDWARE_BUS_BLUETOOTH, USB_VENDOR_NINTENDO, USB_PRODUCT_NINTENDO_SWITCH_JOYCON_PAIR, 0, NULL, "Nintendo Switch Joy-Con (L/R)", 0, 0);
    SDL_AddJoystickDeviceMatchVIDPID(device, USB_VENDOR_NINTENDO, USB_PRODUCT_NINTENDO_SWITCH_JOYCON_PAIR);

    return device;
}

SDL_JoystickDevice *Android_JoyConQueryDevices()
{
    // printf("SDLJoy Android_JoyConQueryDevices\n");
    SDL_JoystickDevice *devices = NULL;
    SDL_JoystickDevice *tail = NULL;

    for (int i = 0; i < JOY_CON_ITEM_COUNT; i++) {
        JoyConItem *jcitem = joy_con_items + i;
        if (jcitem->instance_id) {
            // printf("SDLJoy Android_JoyConQueryDevices has jcitem->instance_id for %d\n", i);
            SDL_JoystickDevice *device = Android_JoyConCreateJoystickDevice(jcitem);
            if (device) {
                if (tail) {
                    tail->next = device;
                } else {
                    devices = device;
                }
                tail = device;
            }
        }
    }
    return devices;
}

#define IS_JOY_CON_ITEM(device) (*(bool*)(device + 1))

bool Android_JoyConOpen(SDL_Joystick *joystick, SDL_JoystickDevice *device)
{
    // printf("SDLJoy Android_JoyConOpen %d\n", IS_JOY_CON_ITEM(device));
    if (!IS_JOY_CON_ITEM(device)) {
        return false;
    }
    JoyConItem *item = (JoyConItem *)device->internal;
    
    if (item->joystick) {
        return SDL_SetError("Joystick already opened");
    }

    joystick->hwdata = (struct joystick_hwdata *)item;
    item->joystick = joystick;
    joystick->nhats = 0;
    joystick->nbuttons = SDL_GAMEPAD_NUM_SWITCH_BUTTONS;
    joystick->naxes = 4;

    // if (item->can_rumble) {
    //     SDL_SetBooleanProperty(SDL_GetJoystickProperties(joystick), SDL_PROP_JOYSTICK_CAP_RUMBLE_BOOLEAN, true);
    // }

    // if (item->has_rgb_led) {
    //     SDL_SetBooleanProperty(SDL_GetJoystickProperties(joystick), SDL_PROP_JOYSTICK_CAP_RGB_LED_BOOLEAN, true);
    // }

    // if (item->has_accelerometer) {
    //     SDL_PrivateJoystickAddSensor(joystick, SDL_SENSOR_ACCEL, 0.0f);
    // }
    // if (item->has_gyroscope) {
    //     SDL_PrivateJoystickAddSensor(joystick, SDL_SENSOR_GYRO, 0.0f);
    // }
    return true;
}

static int JoyConGetLeftButton(int button)
{
    switch (button) {
        case 4:     return SDL_GAMEPAD_BUTTON_BACK;
        case 7:     return SDL_GAMEPAD_BUTTON_LEFT_STICK;
        case 9:     return SDL_GAMEPAD_BUTTON_LEFT_SHOULDER;
        case 10:    return SDL_GAMEPAD_BUTTON_LEFT_PADDLE1;
        case 11:    return SDL_GAMEPAD_BUTTON_DPAD_UP;
        case 12:    return SDL_GAMEPAD_BUTTON_DPAD_DOWN;
        case 13:    return SDL_GAMEPAD_BUTTON_DPAD_LEFT;
        case 14:    return SDL_GAMEPAD_BUTTON_DPAD_RIGHT;
        case 15:    return SDL_GAMEPAD_BUTTON_SWITCH_ZL;
        case 16:    return SDL_GAMEPAD_BUTTON_LEFT_PADDLE2;
        case 18:    return SDL_GAMEPAD_BUTTON_SWITCH_SHARE;
    }
    return -1;
}

static int JoyConGetRightButton(int button)
{
    switch (button) {
        case 0:     return SDL_GAMEPAD_BUTTON_SOUTH;
        case 1:     return SDL_GAMEPAD_BUTTON_EAST;
        case 2:     return SDL_GAMEPAD_BUTTON_NORTH;
        case 3:     return SDL_GAMEPAD_BUTTON_WEST;
        case 5:     return SDL_GAMEPAD_BUTTON_GUIDE;
        case 6:     return SDL_GAMEPAD_BUTTON_START;
        case 8:     return SDL_GAMEPAD_BUTTON_RIGHT_STICK;
        case 9:     return SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2;
        case 10:    return SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER;
        case 15:    return SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1;
        case 16:    return SDL_GAMEPAD_BUTTON_SWITCH_ZR;
    }
    return -1;
}

bool Android_JoyConOnJoyButton(int device_id, int button, bool down)
{
    Uint64 timestamp = SDL_GetTicksNS();
    for (int i = 0; i < JOY_CON_ITEM_COUNT; i++) {
        JoyConItem *jcitem = joy_con_items + i;
        if (jcitem->instance_id) {
            SDL_Joystick *joystick = jcitem->joystick;
            if (jcitem->left->device_id == device_id) {
                int new_button = JoyConGetLeftButton(button);
                if (new_button >= 0) {
                    SDL_SendJoystickButton(timestamp, joystick, button, down);
                }
                return true;
            } else if (jcitem->right->device_id == device_id) {
                int new_button = JoyConGetRightButton(button);
                if (new_button >= 0) {
                    SDL_SendJoystickButton(timestamp, joystick, button, down);
                }
                return true;
            }
        }
    }
    return false;
}

bool Android_JoyConOnJoyAxis(int device_id, int axis, float value)
{
    Uint64 timestamp = SDL_GetTicksNS();
    for (int i = 0; i < JOY_CON_ITEM_COUNT; i++) {
        JoyConItem *jcitem = joy_con_items + i;
        if (jcitem->instance_id) {
            SDL_Joystick *joystick = jcitem->joystick;
            if (jcitem->left->device_id == device_id) {
                SDL_SendJoystickAxis(timestamp, joystick, axis, (Sint16)(32767. * value));
                return true;
            } else if (jcitem->right->device_id == device_id) {
                SDL_SendJoystickAxis(timestamp, joystick, axis + 2, (Sint16)(32767. * value));
                return true;
            }
        }
    }
    return false;
}