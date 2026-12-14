#ifndef KEYMAP_H
#define KEYMAP_H

#include <linux/input.h>
#include <stddef.h>

/* Readable names for common key codes. Codes not listed here map to NULL. */
static const char *const keymap[KEY_CNT] = {
    [KEY_A] = "A", [KEY_B] = "B", [KEY_C] = "C", [KEY_D] = "D",
    [KEY_E] = "E", [KEY_F] = "F", [KEY_G] = "G", [KEY_H] = "H",
    [KEY_I] = "I", [KEY_J] = "J", [KEY_K] = "K", [KEY_L] = "L",
    [KEY_M] = "M", [KEY_N] = "N", [KEY_O] = "O", [KEY_P] = "P",
    [KEY_Q] = "Q", [KEY_R] = "R", [KEY_S] = "S", [KEY_T] = "T",
    [KEY_U] = "U", [KEY_V] = "V", [KEY_W] = "W", [KEY_X] = "X",
    [KEY_Y] = "Y", [KEY_Z] = "Z",
    [KEY_1] = "1", [KEY_2] = "2", [KEY_3] = "3", [KEY_4] = "4",
    [KEY_5] = "5", [KEY_6] = "6", [KEY_7] = "7", [KEY_8] = "8",
    [KEY_9] = "9", [KEY_0] = "0",
    [KEY_F1] = "F1", [KEY_F2] = "F2", [KEY_F3] = "F3", [KEY_F4] = "F4",
    [KEY_F5] = "F5", [KEY_F6] = "F6", [KEY_F7] = "F7", [KEY_F8] = "F8",
    [KEY_F9] = "F9", [KEY_F10] = "F10", [KEY_F11] = "F11", [KEY_F12] = "F12",
    [KEY_SPACE] = "SPACE", [KEY_ENTER] = "ENTER", [KEY_TAB] = "TAB",
    [KEY_BACKSPACE] = "BACKSPACE", [KEY_DELETE] = "DELETE", [KEY_ESC] = "ESC",
    [KEY_LEFTSHIFT] = "LSHIFT", [KEY_RIGHTSHIFT] = "RSHIFT",
    [KEY_LEFTCTRL] = "LCTRL", [KEY_RIGHTCTRL] = "RCTRL",
    [KEY_LEFTALT] = "LALT", [KEY_RIGHTALT] = "RALT",
    [KEY_LEFTMETA] = "LMETA", [KEY_RIGHTMETA] = "RMETA",
    [KEY_CAPSLOCK] = "CAPSLOCK",
    [KEY_UP] = "UP", [KEY_DOWN] = "DOWN", [KEY_LEFT] = "LEFT", [KEY_RIGHT] = "RIGHT",
    [KEY_HOME] = "HOME", [KEY_END] = "END",
    [KEY_PAGEUP] = "PAGEUP", [KEY_PAGEDOWN] = "PAGEDOWN", [KEY_INSERT] = "INSERT",
    [KEY_DOT] = ".", [KEY_COMMA] = ",", [KEY_MINUS] = "-", [KEY_EQUAL] = "=",
    [KEY_SLASH] = "/", [KEY_BACKSLASH] = "\\", [KEY_SEMICOLON] = ";",
    [KEY_APOSTROPHE] = "'", [KEY_GRAVE] = "`",
    [KEY_LEFTBRACE] = "[", [KEY_RIGHTBRACE] = "]",
};

/* Returns the key name, or NULL if the code is unknown or out of range. */
static inline const char *key_name(unsigned int code) {
    return (code < KEY_CNT) ? keymap[code] : NULL;
}

#endif /* KEYMAP_H */
