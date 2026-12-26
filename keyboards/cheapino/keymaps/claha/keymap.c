#include QMK_KEYBOARD_H
#include "keymap_swedish.h"
#include "gpio.h"
#include "claha.h"

#define DECODER KC_NO

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

[BASE] = LAYOUT_split_3x5_3(
    KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,               DECODER,  KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,
    HOME_A,   HOME_S,   HOME_D,   HOME_F,   KC_G,                         KC_H,     HOME_J,   HOME_K,   HOME_L,   HOME_SCLN,
    KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,                         KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,
                                  THUMB_L1, THUMB_L0, XXXXXXX,  XXXXXXX,  THUMB_R0, THUMB_R1
),

[NAV] = LAYOUT_split_3x5_3(
    KC_ESC,   KC_NO,    KC_NO,    KC_NO,    KC_NO,              DECODER,  KC_NO,    KC_NO,    KC_NO,    KC_NO,    KC_NO,
    KC_LSFT,  KC_LCTL,  KC_LGUI,  KC_LALT,  DICTATE,                      KC_LEFT,  KC_DOWN,  KC_UP,    KC_RIGHT, KC_NO,
    KC_NO,    KC_NO,    KC_NO,    KC_NO,    KC_NO,                        KC_HOME,  KC_PGDN,  KC_PGUP,  KC_END,   KC_DEL,
                                  KC_TRNS,  KC_TRNS,  XXXXXXX,  XXXXXXX,  KC_TRNS,  KC_TRNS
),

[NUM] = LAYOUT_split_3x5_3(
    KC_1,     KC_2,     KC_3,     KC_4,     KC_5,               DECODER,  KC_6,     KC_7,     KC_8,     KC_9,     KC_0,
    KC_LSFT,  KC_NUHS,  KC_NO,    KC_NO,    KC_NO,                        KC_NO,    KC_LALT,  KC_LGUI,  KC_LCTL,  KC_LSFT,
    KC_RALT,  KC_DOT,   KC_RBRC,  KC_PLUS,  KC_NO,                        KC_NO,    SE_ARNG,  SE_ADIA,  SE_ODIA,  KC_RALT,
                                  KC_TRNS,  KC_TRNS,  XXXXXXX,  XXXXXXX,  KC_TRNS,  KC_TRNS
),

[SYM] = LAYOUT_split_3x5_3(
    SE_BSLS,  SE_LABK,  SE_RABK,  SE_MINS,  SE_PIPE,            DECODER,  SE_CIRC,  SE_LCBR,  SE_RCBR,  SE_DLR,   SE_QUES,
    SE_EXLM,  SE_ASTR,  SE_SLSH,  SE_EQL,   SE_AMPR,                      SE_HASH,  SE_LPRN,  SE_RPRN,  SE_SCLN,  SE_DQUO,
    SE_TILD,  SE_PLUS,  SE_LBRC,  SE_RBRC,  SE_PERC,                      SE_AT,    SE_COLN,  SE_COMM,  SE_DOT,   SE_QUOT,
                                  KC_TRNS,  KC_TRNS,  XXXXXXX,  XXXXXXX,  KC_TRNS,  KC_TRNS
),

[FUN] = LAYOUT_split_3x5_3(
    KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,              DECODER,  KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,
    KC_NO,    KC_NO,    KC_NO,    KC_NO,    KC_F11,                       KC_F12,   KC_NO,    KC_NO,    KC_NO,    KC_NO,
    KC_NO,    KC_NO,    KC_NO,    KC_NO,    KC_NO,                        KC_NO,    KC_NO,    KC_NO,    KC_NO,    KC_NO,
                                  KC_TRNS,  KC_TRNS,  XXXXXXX,  XXXXXXX,  KC_TRNS,  KC_TRNS
),

[SYS] = LAYOUT_split_3x5_3(
    QK_BOOT,  KC_NO,    KC_NO,    KC_NO,    KC_NO,              DECODER,  KC_NO,    KC_NO,    KC_NO,    KC_NO,    KC_NO,
    KC_NO,    KC_NO,    KC_NO,    KC_NO,    KC_NO,                        KC_NO,    KC_NO,    KC_NO,    KC_NO,    KC_NO,
    KC_NO,    KC_NO,    KC_NO,    KC_NO,    KC_NO,                        KC_NO,    KC_NO,    KC_NO,    KC_NO,    KC_NO,
                                  KC_NO,    KC_NO,    XXXXXXX,  XXXXXXX,  KC_NO,    KC_NO
)
};

combo_t key_combos[] = {
  [COMBO_CAPSWORD] = COMBO(combo_capsword, CW_TOGG),
  [COMBO_SYSLAYER] = COMBO(combo_syslayer, MO(SYS)),
  [COMBO_REPEAT_LEFT] = COMBO(combo_repeat_left, QK_REP),
  [COMBO_REPEAT_RIGHT] = COMBO(combo_repeat_right, QK_REP),
  [COMBO_ALT_REPEAT_LEFT] = COMBO(combo_alt_repeat_left, QK_AREP),
  [COMBO_ALT_REPEAT_RIGHT] = COMBO(combo_alt_repeat_right, QK_AREP),
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (claha_handle_dead_keys(keycode, record)) {
    return false;
  }
  return true;
}

bool encoder_update_user(uint8_t index, bool clockwise) {
  tap_code(clockwise ? MS_WHLD : MS_WHLU);
  return false;
}
