#include QMK_KEYBOARD_H

enum custom_layers {
    _LAYER0 = 0,
    _LAYER1 = 1,
    _LAYER2 = 2,
    _LAYER3 = 3,
    _LAYER4 = 4
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_LAYER0] = LAYOUT(
        KC_TAB,      KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
        KC_LEFT_GUI, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_ENT,
        KC_LSFT,     KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
        LALT_T(KC_LNG2), KC_LCTL, LT(_LAYER2, KC_SPC), LT(_LAYER1, KC_SPC), LT(_LAYER3, KC_LNG1)
    ),
    [_LAYER1] = LAYOUT(
        _______, _______, _______, KC_LBRC, KC_RBRC, KC_QUOT, _______, _______, KC_UP,   KC_DEL,  _______, _______,
        _______, KC_MINS, KC_UNDS, KC_LCBR, KC_RCBR, KC_DQUO, KC_HOME, KC_LEFT, KC_DOWN, KC_RGHT, KC_END,  _______,
        _______, KC_LABK, KC_RABK, KC_LPRN, KC_RPRN, _______, _______, _______, _______, _______, _______,
        _______, _______, MO(_LAYER4), XXXXXXX, XXXXXXX
    ),
    [_LAYER2] = LAYOUT(
        KC_ESC,  KC_PPLS, KC_7,    KC_8,    KC_9, KC_PAST, _______, KC_AMPR, KC_ASTR, KC_EQL,  _______, _______,
        _______, KC_PMNS, KC_4,    KC_5,    KC_6, KC_PSLS, _______, KC_DLR,  KC_PERC, KC_CIRC, _______, _______,
        _______, KC_0,    KC_1,    KC_2,    KC_3, KC_PDOT, KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_BSLS,
        _______, _______, XXXXXXX, MO(_LAYER4), XXXXXXX
    ),
    [_LAYER3] = LAYOUT(
        _______, KC_F12,  KC_F7,   KC_F8,   KC_F9, _______, _______, _______, _______, _______, _______, _______,
        _______, KC_F11,  KC_F4,   KC_F5,   KC_F6, _______, _______, _______, _______, _______, _______, _______,
        _______, KC_F10,  KC_F1,   KC_F2,   KC_F3, _______, _______, _______, _______, _______, _______,
        _______, _______, XXXXXXX, XXXXXXX, XXXXXXX
    ),
    [_LAYER4] = LAYOUT(
        _______, _______, _______,  MS_WHLU, _______, _______, _______, MS_BTN1, MS_UP,   MS_BTN2, _______, _______,
        MS_ACL0, _______, MS_WHLL,  MS_WHLD, MS_WHLR, _______, _______, MS_LEFT, MS_DOWN, MS_RGHT, _______, _______,
        _______, _______, _______,  _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, XXXXXXX, XXXXXXX, XXXXXXX
    )
};

// bool process_record_user(uint16_t keycode, keyrecord_t *record) {
//     static uint16_t mem_keycode = KC_NO;
//     uint16_t prev_keycode = mem_keycode;
//     bool is_tapped = (!record->event.pressed) && (keycode == prev_keycode);

//     if (record->event.pressed) {
//         mem_keycode = keycode;
//     }

//     switch (keycode) {
//         case KC_SPC: {
//             if (record->event.pressed) {
//                 layer_on(_LAYER1);
//             } else {
//                 layer_off(_LAYER1);
//                 if (is_tapped) {
//                     tap_code(KC_SPC);
//                 }
//             }
//             return false;
//         }
//     }

//     return true;
// }

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static uint16_t mem_keycode = KC_NO;
    uint16_t prev_keycode = mem_keycode;
    bool is_tapped = (!record->event.pressed) && (keycode == prev_keycode);

    if (record->event.pressed) {
        mem_keycode = keycode;
    }

    // Vialで設定されたすべての LT(layer, kc) をイベント駆動ロジックで処理する
    if (IS_QK_LAYER_TAP(keycode)) {
        uint8_t layer = QK_LAYER_TAP_GET_LAYER(keycode);
        uint16_t tap_kc = QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);

        if (record->event.pressed) {
            layer_on(layer);
        } else {
            layer_off(layer);
            if (is_tapped) {
                tap_code16(tap_kc);
            }
        }
        return false; // QMK標準のLT()（時間判定・Permissive Hold等）を完全にスキップ
    }

    return true;
}