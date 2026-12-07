#include "sambaum.h"
#ifdef SAMBAUM_KEYCHRON
#    include "backlit_indicator.h"
#endif

////////////// Tapping Term //////////////
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case LSFT_T(KC_NUBS):
            return 125;
        case LT(_TABFN, KC_TAB):
        	return 200;
        case LT(_SPACEFN, KC_SPC):
            return 350;
        default:
            return 499;
    }
}

////////////// Tapping Force Hold //////////////
// Enables hold action on quick re-press instead of double-tap.
// e.g. for RSFT_T(KC_SLSH): SINGLE_HOLD is "- + SHIFT", not "--"
bool get_tapping_force_hold(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case RSFT_T(KC_SLSH):
        case LT(_SPACEFN, KC_SPC):
        case LT(_TABFN, KC_TAB):
        case LT(_SFN, KC_CAPS):
            return true;
        default:
            return false;
    }
}

////////////// Hold On Other Key Press //////////////
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case LT(_TABFN, KC_TAB):
        case LT_RBRC:
        case LT(_SFN, KC_CAPS):
            // Immediately select the hold action when another key is pressed.
            return true;
        default:
            // Do not select the hold action when another key is pressed.
            return false;
    }
}

////////////// Retro Tapping //////////////
bool get_retro_tapping(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case LT(_SFN, KC_CAPS):
            return true;
        default:
            return false;
    }
}

///////////////////// Macros /////////////////////
bool is_LALT_active = false;

__attribute__ ((weak))
bool process_record_keymap(uint16_t keycode, keyrecord_t *record) {
  return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {

   // remove dead key for ^ and ~
  case MA_EQL:
    if (record->event.pressed) {
      if (get_mods() & MOD_BIT(KC_RALT)) {
        tap_code(KC_EQL);       // RALT still active → RALT+EQL = dead tilde
        del_mods(MOD_BIT(KC_RALT));
        tap_code(KC_SPC);       // plain space resolves dead tilde to ~
        add_mods(MOD_BIT(KC_RALT));
      } else {
        tap_code(KC_EQL);
        tap_code(KC_SPC);
      }
    }
    break;

  // remove dead key for ´
  case MA_MINS:
    if (record->event.pressed) {
      if (get_mods() & MOD_BIT(KC_RALT)) {
        del_mods(MOD_BIT(KC_RALT));
        tap_code(KC_MINS);
        tap_code(KC_SPC);
        add_mods(MOD_BIT(KC_RALT));
      } else {
        register_code(KC_MINS);
      }
    } else {
      unregister_code(KC_MINS);
    }
    break;

  // ö
  case MA_SCLN:
    if (record->event.pressed) {
      uint8_t shift = get_mods() & MOD_MASK_SHIFT;
      if (shift) {
        del_mods(shift);
        tap_code(KC_RBRC);
        tap_code16(S(KC_O));
        add_mods(shift);
      } else {
        register_code(KC_SCLN);
      }
    } else {
      unregister_code(KC_SCLN);
    }
    break;

  // ä
  case MA_QUOT:
    if (record->event.pressed) {
      uint8_t shift = get_mods() & MOD_MASK_SHIFT;
      if (shift) {
        del_mods(shift);
        tap_code(KC_RBRC);
        tap_code16(S(KC_A));
        add_mods(shift);
      } else {
        register_code(KC_QUOT);
      }
    } else {
      unregister_code(KC_QUOT);
    }
    break;

  // ü
  case MA_LBRC:
    if (record->event.pressed) {
      uint8_t shift = get_mods() & MOD_MASK_SHIFT;
      if (shift) {
        del_mods(shift);
        tap_code(KC_RBRC);
        tap_code16(S(KC_U));
        add_mods(shift);
      } else {
        register_code(KC_LBRC);
      }
    } else {
      unregister_code(KC_LBRC);
    }
    break;

  // Mouse middle button with delay for RDP
  case MA_BTN3:
    if (record->event.pressed) {
      // when keycode is pressed
      register_code16(MA_BTN3);
      wait_ms(50); //RDP
    } else {
      // when keycode is released
      unregister_code16(MA_BTN3);
    }
    break;

  // Mouse right button with delay for RDP
  case MA_BTN2:
    if (record->event.pressed) {
      // when keycode is pressed
      register_code16(MA_BTN2);
      wait_ms(50); //RDP
    } else {
      // when keycode is released
      unregister_code16(MA_BTN2);
    }
    break;

  // Alt-PageUp for RDP
   case ALTPGUP:
     if (record->event.pressed) {
       is_LALT_active = true;
       register_code(KC_LALT);
       wait_ms(30); //RDP
       register_code(KC_PGUP);
     } else {
       wait_ms(30); //RDP
       unregister_code(KC_PGUP);
     }
     break;

  // Alt-PageDown for RDP
   case ALTPGDN:
     if (record->event.pressed) {
       is_LALT_active = true;
       register_code(KC_LALT);
       wait_ms(30); //RDP
       register_code(KC_PGDN);
     } else {
       wait_ms(30); //RDP
       unregister_code(KC_PGDN);
     }
     break;

  // Space-FN Alt-Tab
   case ALTTAB:
     if (record->event.pressed) {
       is_LALT_active = true;
       register_code(KC_LALT);
       register_code(KC_TAB);
     } else {
       unregister_code(KC_TAB);
     }
     break;

  // Return to base layer
   case IIIIIII:
     if (record->event.pressed) {
       // when keycode is pressed
       layer_move(_BASE);
     } else {
       // when keycode is released
     }
     break;

#ifdef SAMBAUM_KEYCHRON
   // "Is the keyboard on? Which mode?": Right Ctrl on a base layer gives one short blink in the
   // mode colour (cyan = productivity / Mac switch position, red = gaming / Win).
   // The Space-FN layer's KC_RCTL is excluded by the layer check.
   case KC_RCTL:
     if (record->event.pressed) {
       uint8_t layer = get_highest_layer(layer_state);
       if (layer == _BASE || layer == _KC_WIN_BASE) {
         bool win = get_highest_layer(default_layer_state) == _KC_WIN_BASE;
         RGB color = win ? (RGB){.r = 255, .g = 0, .b = 0} : (RGB){.r = 0, .g = 255, .b = 255};
         backlight_indicator_start(100, 100, 1, color);
       }
     }
     return true;
#endif

   default:
     return true;
   }
  return true;
};

void matrix_scan_user(void) {

	uint8_t layer = biton32(layer_state);

	if (is_LALT_active) {
		if (layer == _BASE) {
			unregister_code(KC_LALT);
			is_LALT_active = false;
		}
	}

}


///////////////////// Key override  /////////////////////
#ifdef SAMBAUM_KEYCHRON
// Keep the stock Keychron Windows layers (gaming) free of our overrides
#    define KO_LAYERS ((layer_state_t)~((1UL << _KC_WIN_BASE) | (1UL << _KC_WIN_FN)))
#else
#    define KO_LAYERS (~0)
#endif
const key_override_t kc_4_key_override = ko_make_with_layers(MOD_MASK_SHIFT, KC_4, KC_BSLS, KO_LAYERS);
const key_override_t nubs_key_override = ko_make_with_layers(MOD_MASK_SHIFT, ALTNUBS, RALT(KC_NUBS), KO_LAYERS);

#ifdef SAMBAUM_KEYCHRON
// Used by patches/keychron/keyboard_mod_packet_delay.patch: the RDP packet delay
// only applies in productivity mode (Mac switch position); the Win position (gaming)
// stays stock Keychron.
bool keyboard_packet_delay_enabled(void) {
    return get_highest_layer(default_layer_state) != _KC_WIN_BASE;
}
#endif
