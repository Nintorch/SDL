#include "SDL_android_joycon_combined_c.h"
#include "../usb_ids.h"

// L 057e 2006
// R 057e 2007
// LR 057e 2008

#define JOY_CON_ITEM_COUNT 8

typedef struct JoyConItem {
    SDL_joylist_item *left;
    SDL_joylist_item *right;
} JoyConItem;

static JoyConItem joy_con_items[JOY_CON_ITEM_COUNT]; // Should be enough

void Android_JoyConInit()
{
    SDL_zeroa(joy_con_items);
}

void Android_JoyConAddJoystick(SDL_joylist_item* item)
{
    if (item->vendor_id != USB_VENDOR_NINTENDO) {
        return;
    }

    bool is_left = item->product_id = USB_PRODUCT_NINTENDO_SWITCH_JOYCON_LEFT;
    bool is_right = item->product_id = USB_PRODUCT_NINTENDO_SWITCH_JOYCON_RIGHT;

    if (!is_left && !is_right) {
        return;
    }

    for (int i = 0; i < JOY_CON_ITEM_COUNT; i++) {
        JoyConItem *jcitem = joy_con_items + i;
        if (is_left && jcitem->left == NULL) {
            jcitem->left = item;
        } else if (is_right && jcitem->right == NULL) {
            jcitem->right = item;
        }
        
        if (jcitem->left && jcitem->right) {
            jcitem->left->joycon_combined = true;
            jcitem->right->joycon_combined = true;
        }
    }
}