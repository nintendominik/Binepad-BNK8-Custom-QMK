#include QMK_KEYBOARD_H
#if __has_include("keymap.h")
#    include "keymap.h"
#endif

enum custom_keycodes {
    MACCOPY = SAFE_RANGE,
    MACPASTE,
    MACCUT,
    MACUNDO,
    MACREDO,
    WINCOPY,
    WINPASTE,
    WINCUT,
    WINUNDO,
    WINREDO
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_ortho_3x3(MACUNDO, MACREDO, PDF(1), KC_MEDIA_PREV_TRACK, KC_MEDIA_PLAY_PAUSE, KC_MEDIA_NEXT_TRACK, MACCOPY, MACPASTE, MACCUT),
    [1] = LAYOUT_ortho_3x3(WINUNDO, WINREDO, PDF(2), KC_MEDIA_PREV_TRACK, KC_MEDIA_PLAY_PAUSE, KC_MEDIA_NEXT_TRACK, WINCOPY, WINPASTE, WINCUT),
    [2] = LAYOUT_ortho_3x3(KC_TILDE, KC_F6, PDF(0), KC_F7, KC_F8, KC_F9, KC_F11, KC_F10, KC_F12)
};
#if defined(ENCODER_ENABLE) && defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [1] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [2] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)}
};
#endif // defined(ENCODER_ENABLE) && defined(ENCODER_MAP_ENABLE)

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case MACCOPY:
            if (record->event.pressed) {
                SEND_STRING(SS_LCMD("c"));
            }
            break;
        case MACPASTE:
            if (record->event.pressed) {
                SEND_STRING(SS_LCMD("v"));
            }
            break;
        case MACCUT:
            if (record->event.pressed) {
                SEND_STRING(SS_LCMD("x"));
            }
            break;
        case MACUNDO:
            if (record->event.pressed) {
                SEND_STRING(SS_LCMD("z"));
            }
            break;
        case MACREDO:
            if (record->event.pressed) {
               tap_code16(LGUI(LSFT(KC_Z)));
            }
            break;
        case WINCOPY:
            if (record->event.pressed) {
                SEND_STRING(SS_LCTL("c"));
            }
            break;
        case WINPASTE:
            if (record->event.pressed) {
                SEND_STRING(SS_LCTL("v"));
            }
            break;
        case WINCUT:
            if (record->event.pressed) {
                SEND_STRING(SS_LCTL("x"));
            }
            break;
        case WINUNDO:
            if (record->event.pressed) {
                SEND_STRING(SS_LCTL("z"));
            }
            break;
        case WINREDO:
            if (record->event.pressed) {
               tap_code16(LCTL(LSFT(KC_Z)));
            }
            break;
    }


    return true;
};



bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    for (uint8_t i = led_min; i < led_max; i++) {
        switch(get_highest_layer(layer_state|default_layer_state)) {
            case 2:
                rgb_matrix_set_color(i, RGB_OFF);
                break;
            case 1:
                rgb_matrix_set_color(i, RGB_TEAL);
                break;
            case 0:
                rgb_matrix_set_color(i, RGB_PURPLE);
                break;
            default:
                break;
        }
    }
    return false;
}

#ifdef OTHER_KEYMAP_C
#    include OTHER_KEYMAP_C
#endif // OTHER_KEYMAP_C

