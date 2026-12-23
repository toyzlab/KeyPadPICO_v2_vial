#include QMK_KEYBOARD_H

// レイヤーに名前をつける
enum layers {
    _BASE = 0, // レイヤー0 (緑)
    _L1,       // レイヤー1 (青)
    _L2,       // レイヤー2 (赤)
    _L3,       // レイヤー3 (黄)
    _FN        // レイヤー4 (白: Fn押下中)
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // レイヤー0 (緑): 基本レイヤー
    [_BASE] = LAYOUT(
        KC_HOME, KC_END,  LT(_FN, KC_ENT), KC_MUTE,
        KC_1,    KC_2,    KC_3
    ),
    // レイヤー1 (青): 矢印キー・Esc
    [_L1] = LAYOUT(
        KC_ESC,  KC_UP,   KC_TRNS, KC_TRNS,
        KC_LEFT, KC_DOWN, KC_RGHT
    ),
    // レイヤー2 (赤): Q, W, A, S, D
    [_L2] = LAYOUT(
        KC_Q,    KC_W,    KC_TRNS, KC_TRNS,
        KC_A,    KC_S,    KC_D
    ),
    // レイヤー3 (黄): I, O, J, K, L
    [_L3] = LAYOUT(
        KC_I,    KC_O,    KC_TRNS, KC_TRNS,
        KC_J,    KC_K,    KC_L
    ),
    // レイヤー4 (白 / Fn押下中): レイヤー切り替え用
    [_FN] = LAYOUT(
        TO(_BASE), KC_NO, KC_TRNS, KC_TRNS,
        TO(_L1),   TO(_L2), TO(_L3)
    )
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [_L1]   = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [_L2]   = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [_L3]   = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [_FN]   = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS) }
};
#endif

// 各レイヤーの色定義（{ 開始LED番号, LED個数, 色相(H), 彩度(S), 明るさ(V) }）
const rgblight_segment_t PROGMEM my_layer0_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, 85, 255, 25}   // レイヤー0: 緑（明るさ10%）
);
const rgblight_segment_t PROGMEM my_layer1_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, 170, 255, 25}  // レイヤー1: 青（明るさ10%）
);
const rgblight_segment_t PROGMEM my_layer2_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, 0, 255, 25}    // レイヤー2: 赤（明るさ10%）
);
const rgblight_segment_t PROGMEM my_layer3_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, 43, 255, 25}   // レイヤー3: 黄（明るさ10%）
);
const rgblight_segment_t PROGMEM my_layer4_layer[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, 0, 0, 25}      // レイヤー4 (Fn): 白（明るさ10%）
);

// レイヤー配列の登録（順番が優先度になります：下にあるほど優先）
const rgblight_segment_t* const PROGMEM my_rgb_layers[] = RGBLIGHT_LAYERS_LIST(
    my_layer0_layer,
    my_layer1_layer,
    my_layer2_layer,
    my_layer3_layer,
    my_layer4_layer
);

// 起動時にレイヤー配列をシステムへ登録し、レイヤー0の色を有効化する
void keyboard_post_init_user(void) {
    rgblight_layers = my_rgb_layers;
    rgblight_set_layer_state(_BASE, true);
}

// ベースレイヤー（DF/TOなど）変更時の連動
layer_state_t default_layer_state_set_user(layer_state_t state) {
    rgblight_set_layer_state(_BASE, layer_state_cmp(state, _BASE));
    return state;
}

// 一時レイヤー（MO/TO/TGなど）変更時の連動
layer_state_t layer_state_set_user(layer_state_t state) {
    rgblight_set_layer_state(_L1, layer_state_cmp(state, _L1));
    rgblight_set_layer_state(_L2, layer_state_cmp(state, _L2));
    rgblight_set_layer_state(_L3, layer_state_cmp(state, _L3));
    rgblight_set_layer_state(_FN, layer_state_cmp(state, _FN));
    return state;
}
