#include <stdint.h>
#include "color.h"
#include "z64.h"

/*
      Allows for dynamic manipulation of HUD colours
*/

typedef struct hud_item_colour_s {
  colorRGB16_t*         data;
  colorRGB16_t          default_colour;
  colorRGB16_t          override_colour;
  bool                  override;
} hud_item_colour_t;

typedef struct hud_item_colour_2_s {
    colorRGB16_2_t*     data;
    colorRGB16_2_t      default_colour;
    colorRGB16_2_t      override_colour;
    bool                override;
} hud_item_colour_2_t;

typedef struct hud_item_colour_raw_s {
    uint16_t*       r;
    uint16_t*       g;
    uint16_t*       b;
    colorRGB16_t    default_colour;
    colorRGB16_t    override_colour;
    bool            override;
} hud_item_colour_raw_t;

typedef struct hud_heart_colour_s {
    hud_item_colour_2_t normal_no_dd;
    hud_item_colour_t   beating_no_dd;
    hud_item_colour_t   normal_dd;
    hud_item_colour_t   beating_dd;
}hud_heart_colour_t;

typedef struct hud_rupee_colour_s {
    hud_item_colour_t   base_wallet;
    hud_item_colour_t   adult_wallet;
    hud_item_colour_t   giants_wallet;
    hud_item_colour_t   tycoon_wallet;
} hud_rupee_colour_t;

typedef struct hud_note_colour_s {
    hud_item_colour_raw_t   base;
    hud_item_colour_t       glow_base;
    hud_item_colour_t       glow_max;
    hud_item_colour_t       font_glow_base;
    hud_item_colour_t       font_glow_max;
} hud_note_colour_t;

typedef struct hud_text_cursor_colour_s {
    hud_item_colour_t   inner_base;
    hud_item_colour_t   inner_max;
    hud_item_colour_t   border_base;
    hud_item_colour_t   border_max;
} hud_text_cursor_colour_t;

typedef enum hud_item_type_e {
  NO_ITEM_TYPE,
  HEART,
  BUTTON,
  MAGIC,
  RUPEE,
  NOTE,
  TEXT,
  ALL_ITEM_TYPES
}hud_item_type_t;

typedef enum hud_wallet_type_e {
    NO_WALLET_TYPE = -1,
    BASE,
    ADULT,
    GIANT,
    TYCOON,
    ALL_WALLET_TYPES
} hud_wallet_type_t;

typedef enum hud_button_type_e {
    NO_BUTTON_TYPE,
    A_BUTTON,
    B_BUTTON,
    C_BUTTON,
    ALL_BUTTON_TYPES
} hud_button_type_t;

typedef enum hud_heart_type_e {
    NO_HEART_TYPE,
    NORMAL_NO_DD,
    BEATING_NO_DD,
    NORMAL_DD,
    BEATING_DD,
    ALL_HEART_TYPES
} hud_heart_type_t;

typedef enum hud_note_type_e {
    NO_NOTE_TYPE,
    A_NOTE,
    C_NOTE,
    ALL_NOTE_TYPES
} hud_note_type_t;

void init_hud_colors();
void update_hud_colors();
void override_hud_color(hud_item_type_t type, 
                        hud_heart_type_t heart_type,
                        hud_button_type_t button_type, 
                        hud_wallet_type_t wallet_type, 
                        hud_note_type_t note_type,
                        colorRGB16_t color);
void hud_override_heart_colour(hud_heart_type_t heart_type, colorRGB16_t color);
void hud_override_button_colour(hud_button_type_t button_type, colorRGB16_t color);
void hud_override_magic_colour(colorRGB16_t color);
void hud_override_rupee_colour(hud_wallet_type_t wallet_type, colorRGB16_t color);
void hud_override_note_colour(hud_note_type_t note_type, colorRGB16_t color);
void hud_override_text_colour(colorRGB16_t color);

colorRGB16_t get_hud_color(hud_item_type_t type, 
                            hud_heart_type_t heart_type,
                            hud_button_type_t button_type, 
                            hud_wallet_type_t wallet_type, 
                            hud_note_type_t note_type);
colorRGB16_t hud_get_heart_colour(hud_heart_type_t heart_type);
colorRGB16_t hud_get_button_colour(hud_button_type_t button_type);
colorRGB16_t hud_get_magic_colour();
colorRGB16_t hud_get_rupee_colour(hud_wallet_type_t wallet_type);
colorRGB16_t hud_get_note_colour(hud_note_type_t note_type);
colorRGB16_t hud_get_text_colour();

void reset_hud_color(hud_item_type_t type, 
                        hud_heart_type_t heart_type,
                        hud_button_type_t button_type, 
                        hud_wallet_type_t wallet_type, 
                        hud_note_type_t note_type);
void hud_reset_heart_colour(hud_heart_type_t heart_type);
void hud_reset_button_colour(hud_button_type_t button_type);
void hud_reset_magic_colour();
void hud_reset_rupee_colour(hud_wallet_type_t wallet_type);
void hud_reset_note_colour(hud_note_type_t note_type);
void hud_reset_text_colour();

uint32_t rupee_hud_color();