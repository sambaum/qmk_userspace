#pragma once

#include "quantum.h"
#include "action.h"
#include "version.h"

// Custom keycodes (for macros)
enum custom_keycodes {
    ATEN = SAFE_RANGE,
    MA_4, // DEPRECATED
    MA_ENT, // used for } on ANSI board
    MA_EQL,
    MA_MINS,
    MA_SCLN, // ö
    MA_QUOT, // ä
    MA_LBRC, // ü
    MA_BTN2, // RDP
    MA_BTN3, // RDP
    ALTPGUP,
    ALTPGDN,
    ALTTAB,
    IIIIIII, // Numpad return
    // NEXTTAB, // LCTL(KC_PGUP) for RDP - Previous tab
    // PREVTAB, // LCTL(KC_PGDN) for RDP - Next tab
#ifndef SAMBAUM_KEYCHRON // keychron_common.h already defines NEW_SAFE_RANGE
    NEW_SAFE_RANGE  //use "NEW_SAFE_RANGE" for keymap specific codes
#endif
};

// Layers
#ifdef SAMBAUM_KEYCHRON
// Keychron K2 HE: layers 0-3 are Keychron's slots (the FN key is hard-wired to
// MO(1) / MO(3) in keychron code). The Mac switch position selects layer 0 -> our
// layers; the Win position selects layer 2 -> stock Keychron layers.
#define _BASE 0
#define _FN 1
#define _KC_WIN_BASE 2
#define _KC_WIN_FN 3
#define _SPACEFN 4
#define _SFN 4
#define _TABFN 5
#define _TFN 5
#define _QFN 6
#define _BRACKETS 7
#define _SPECCHAR 8
#define _SCR 8
#define _NUMPAD 9
#define _NUM 9
#else
#define _BASE 0
#define _SPACEFN 1
#define _SFN 1
#define _TABFN 2
#define _TFN 2
#define _FN 3
#define _QFN 5
#define _GAMING 6
#define _BRACKETS 7
#define _SPECCHAR 8
#define _SCR 8
#define _NUMPAD 9
#define _NUM 9
#endif

// Aliases
#define EN_U S(C(KC_U)) // Enpass copy user
#define EN_O LCA(KC_O)  // Enpass global key
#define EN_P S(C(KC_P)) // Enpass copy password
#define CLIPT LCA(KC_V) // Left Control + Alt + V (Clipboard manager paste by typing)
#define LCA_PAU LCA(KC_PAUS) // Toggle fullscreen in RDP sessions
#define PREVTAB LCTL(KC_PGUP) // Previous tab
#define NEXTTAB LCTL(KC_PGDN) // Next tab
#define COLON LSFT(KC_DOT)
#define LOCK LGUI(KC_L) // Lock PC
#define LT_Q LT(_QFN, KC_Q)
#define AHKTYPE LCAG(KC_V)
#define ALTNUBS RALT(KC_7)
#define LT_RBRC LT(_BRACKETS, KC_RBRC)
#define CS_C C(S(KC_C))
#define CS_V C(S(KC_V))
// Numpad
#define DIVIDE KC_PSLS // LSFT(KC_7)
#define MULPLY KC_PAST // LSFT(KC_3)
#define PLUS KC_PPLS // LSFT(KC_1)
#define MINUS KC_PMNS // KC_SLSH
// Brackets
#define LCBR RALT(KC_QUOT)
#define RCBR RALT(KC_BSLS)
#define LSBR RALT(KC_LBRC)
#define RSBR RALT(KC_RBRC)
#define LABK KC_NUBS
#define RABK LSFT(KC_NUBS)
// Windows
#define LGUI1 LGUI(KC_1)
#define LGUI2 LGUI(KC_2)
#define LGUI3 LGUI(KC_3)
#define LGUI4 LGUI(KC_4)
#define LGUI5 LGUI(KC_5)
#define LGUI6 LGUI(KC_6)
#define LGUI7 LGUI(KC_7)
#define LGUI8 LGUI(KC_8)
#define LGUI9 LGUI(KC_9)
#define VDNEW C(G(KC_D))
#define VDLEFT C(G(KC_LEFT))
#define VDRGHT C(G(KC_RGHT))
#define VDREM C(G(KC_F4))

// RGB
#ifndef SAMBAUM_KEYCHRON
#define RM_TOG QK_RGB_MATRIX_TOGGLE
#define RM_MOD QK_RGB_MATRIX_MODE_NEXT
#define RM_HUI QK_RGB_MATRIX_HUE_UP
#define RM_HUD QK_RGB_MATRIX_HUE_DOWN
#define RM_VAI QK_RGB_MATRIX_VALUE_UP
#define RM_VAD QK_RGB_MATRIX_VALUE_DOWN
#define RM_SAI QK_RGB_MATRIX_HUE_UP
#define RM_SAD QK_RGB_MATRIX_HUE_DOWN
#endif
