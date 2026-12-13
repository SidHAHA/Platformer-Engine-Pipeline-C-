# ifndef INPUT_H
# define INPUT_H

# include "window.h"
# include "utils/list.h"

# include <unordered_map>

enum KeyCode
{
    // look at SDL_keycode.h to see the SDLK_ key codes

    // top number keys
    key0 = SDLK_0, // all rest get automatically enum'd since in increasing int order
    key1, key2, key3, key4, key5, key6, key7, key8, key9,

    // alpha keys
    keyA = SDLK_a,
    keyB, keyC, keyD, keyE, keyF,
    keyG, keyH, keyI, keyJ, keyK,
    keyL, keyM, keyN, keyO,
    keyP, keyQ, keyR, keyS, keyT,
    keyU, keyV, keyW, keyX, keyY, keyZ,

    keyRight = SDLK_RIGHT,
    keyLeft = SDLK_LEFT,
    keyDown = SDLK_DOWN,
    keyUp = SDLK_UP,
    
    keySpace = SDLK_SPACE,
    keyTab = SDLK_TAB,
    keyEsc = SDLK_ESCAPE,

    keyLCtrl = SDLK_LCTRL,
    keyLShift = SDLK_LSHIFT,
    keyLAlt = SDLK_LALT,
    keyLGUI = SDLK_LGUI, // GUI is basically general name for windows/cmd/super key (for window, mac & linux respectively)
    keyRCtrl = SDLK_RCTRL,
    keyRShift = SDLK_RSHIFT,
    keyRAlt = SDLK_RALT,
    keyRGUI = SDLK_RGUI, // apparently theres a right windows key too... i had no idea

};


class Key
{
public:
    Key() {}
    Key(const KeyCode& keyCode);
    KeyCode keyCode;
    bool pressing = false;
};

namespace Input
{
    inline std::unordered_map<int, bool> pressing;

    void pollEvents();

    bool pressingKey(KeyCode keyCode);
};


# endif