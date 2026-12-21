/**
 * Copyright 2021 Charly Delay <charly@codesink.dev> (@0xcharly)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include QMK_KEYBOARD_H
#include "bk_pointing_device.h"
#include "trackball_filter.h"

enum charybdis_keymap_layers {
    LAYER_BASE = 0,
    LAYER_NUMBERS, // LOWER
    LAYER_SYMBOLS, // UPPER
    LAYER_NAV, // ADJUST
    LAYER_POINTER
};

_Static_assert(LAYER_POINTER == AUTO_MOUSE_DEFAULT_LAYER, "Argos must use the Pointer layer");

#define NUMBERS TL_LOWR
#define SYMBOLS TL_UPPR
#define PT_Z LT(LAYER_POINTER, KC_Z)
#define PT_SLSH LT(LAYER_POINTER, KC_SLSH)

const uint16_t PROGMEM escape_combo[] = {KC_N, KC_E, COMBO_END};
combo_t key_combos[ARGOS_COMBO_ENTRIES] = {
    COMBO(escape_combo, KC_ESC),
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [LAYER_BASE] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
        KC_ESC,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,       KC_6,    KC_7,    KC_8,    KC_9,   KC_0,   KC_DEL,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
        KC_TAB,    KC_Q,    KC_W,    KC_F,    KC_P,    KC_B,       KC_J,    KC_L,    KC_U,    KC_Y, KC_QUOT, KC_BSPC,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       KC_LCTL,    KC_A,    KC_R,    KC_S,    KC_T,    KC_G,       KC_M, RGUI_T(KC_N), RALT_T(KC_E), RCTL_T(KC_I), RSFT_T(KC_O), KC_ENT,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       KC_LALT,    PT_Z,    KC_X,    KC_C,    KC_D,    KC_V,       KC_K,    KC_H, KC_COMM,  KC_DOT, PT_SLSH, KC_MINS,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                 KC_LGUI,   KC_SPC, NUMBERS,     NUMBERS,  QK_REP,
                                           KC_LSFT, SYMBOLS,     SYMBOLS
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),
  [LAYER_NUMBERS] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
        KC_F12,   KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,      KC_F6,   KC_F7,   KC_F8,   KC_F9,  KC_F10,  KC_F11,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______, KC_EXLM,   KC_AT, KC_HASH,  KC_DLR, KC_PERC,    KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, _______,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,       KC_6, RGUI_T(KC_7), RALT_T(KC_8), RCTL_T(KC_9), RSFT_T(KC_0), _______,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_TILD, KC_PLUS,  KC_EQL,   KC_GT, KC_QUES, _______,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  _______, _______, _______,    _______, _______,
                                           _______, SYMBOLS,    SYMBOLS
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),
  [LAYER_SYMBOLS] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
       XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_PSCR,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______, KC_EXLM,   KC_AT, KC_HASH,  KC_DLR, KC_PERC,    KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, _______,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______,  KC_GRV, KC_LBRC, KC_RBRC, KC_COLN, KC_QUOT,    KC_DQUO, KC_SCLN, KC_UNDS, KC_LCBR, KC_RCBR, _______,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______, KC_BSLS,   KC_LT, XXXXXXX, KC_MINS, KC_PIPE,    KC_TILD, KC_PLUS,  KC_EQL,   KC_GT, KC_QUES, _______,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  _______, _______, NUMBERS,    NUMBERS, _______,
                                           _______, _______,    _______
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),

  [LAYER_NAV] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
       XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    KC_HOME, KC_PGDN, KC_PGUP,  KC_END, XXXXXXX, _______,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______, KC_1, LCTL_T(KC_2), LALT_T(KC_3), LGUI_T(KC_4), KC_5, KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, _______, _______,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT, KC_MPLY, KC_MUTE,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  _______, _______, XXXXXXX,    _______, _______,
                                           _______, XXXXXXX,    _______
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),
  [LAYER_POINTER] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
       _______, _______, _______, _______, _______, _______,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, QK_BOOT,  EE_CLR,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______, _______, _______, _______, _______, _______,    S_D_MOD, DPI_MOD, XXXXXXX, XXXXXXX, XXXXXXX, _______,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______, _______, _______, _______, _______, _______,    XXXXXXX, KC_RGUI, KC_RALT, KC_RCTL, XXXXXXX, XXXXXXX,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       _______, _______, _______, _______, _______, _______,    MS_BTN3, MS_BTN1, MS_BTN2, DRGSCRL, _______, XXXXXXX,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                                  _______, _______, XXXXXXX,    _______, _______,
                                           _______, XXXXXXX,    XXXXXXX
  //                            ╰───────────────────────────╯ ╰──────────────────╯
  ),
};
// clang-format on

// Keep the existing pointer defaults and saved filter mode across upgrades.
enum {
    POINTER_SEEDED = 1u << 0,
    FILTER_SHIFT = 1,
    FILTER_MASK = 3u << FILTER_SHIFT,
    DPI_1200_SEEDED = 1u << 3,
};
static filter_mode_t filter_mode;
static motion_filter_t motion_filter;

void keyboard_post_init_user(void) {
    uint32_t settings = eeconfig_read_user();
    if (!(settings & POINTER_SEEDED)) {
        bkpd_mode_change_dpi(MODE_SNIPING, 200);
        bkpd_mode_set_invert(MODE_DRAGSCROLL, 0, true); // Reverse horizontal scroll.
    }
    // Set normal DPI once, including on boards already running r14. After
    // that, respect changes made with the DPI keys or Argos.
    if (!(settings & DPI_1200_SEEDED)) {
        bkpd_mode_change_dpi(MODE_NORMAL, 1200);
    }
    const uint32_t seeded = settings | POINTER_SEEDED | DPI_1200_SEEDED;
    if (seeded != settings) {
        eeconfig_update_user(seeded);
    }
    filter_mode = (settings & FILTER_MASK) >> FILTER_SHIFT;
}

// Pointer + Ctrl + DPI (hold Z, hold I, tap L). Consume the press before
// BastardKB processes DPI_MOD. Plain and shifted DPI still work as before.
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode != DPI_MOD || !record->event.pressed || !(get_mods() & MOD_MASK_CTRL)) {
        return true;
    }
    filter_mode = filter_mode == FILTER_FIRM ? FILTER_OFF : filter_mode + 1;
    reset_motion_filter(&motion_filter);
    eeconfig_update_user((eeconfig_read_user() & ~FILTER_MASK) | (filter_mode << FILTER_SHIFT));
    return false;
}

bool remember_last_key_user(uint16_t keycode, keyrecord_t *record, uint8_t *remembered_mods) {
    return keycode != DPI_MOD; // Repeat must not switch modes or step DPI.
}

// r14 calls pointing_device_task_user twice: from the module and from
// QMK's weak kb hook. Override the latter to filter exactly once, after Argos.
report_mouse_t pointing_device_task_kb(report_mouse_t report) {
    if (bkpd_mode_get_active_id() != MODE_NORMAL || bkpd_mode_is_sniping()) {
        reset_motion_filter(&motion_filter);
        return report;
    }
    return filter_motion(&motion_filter, filter_mode, report, timer_read32());
}

#ifdef RGB_MATRIX_ENABLE
bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    const uint8_t led = g_led_config.matrix_co[6][4]; // L on the right half
    if (led < led_min || led >= led_max || !layer_state_is(LAYER_POINTER) || bkpd_is_changing_dpi_settings()) {
        return true;
    }
    const uint8_t v = rgb_matrix_get_val();
    switch (filter_mode) {
        case FILTER_OFF:    rgb_matrix_set_color(led, v, v, v);     break;
        case FILTER_LIGHT:  rgb_matrix_set_color(led, 0, v, 0);     break;
        case FILTER_MEDIUM: rgb_matrix_set_color(led, v, v / 3, 0); break;
        case FILTER_FIRM:   rgb_matrix_set_color(led, v, 0, v);     break;
    }
    return true;
}
#endif
