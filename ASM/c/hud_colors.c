#include <stdint.h>
#include "hud_colors.h"
#include "masterganon.h"

/*
      Allows for dynamic manipulation of HUD colours
*/


/*
    Heart Colour Addresses
*/
#define HUD_DEFAULT_BEATING_NO_DD_ADDR    (colorRGB16_t*)0x801D8B92
#define HUD_DEFAULT_NORMAL_NO_DD_ADDR     (colorRGB16_2_t*)0x801D8B9E
#define HUD_DEFAULT_BEATING_DD_ADDR       (colorRGB16_t*)0x8011BD38
#define HUD_DEFAULT_NORMAL_DD_ADDR        (colorRGB16_t*)0x8011BD50

/*
    Button Colour Addresses
*/
#define HUD_A_BUTTON_ADDR                 (colorRGB16_t*)0x801C7950
#define HUD_B_BUTTON_ADDR                 (colorRGB16_t*)0x801C767A
#define HUD_C_BUTTON_ADDR                 (colorRGB16_t*)0x801C7672

/*
    Note Colour Addresses
*/
#define HUD_DEFAULT_A_NOTE_R_ADDR         (uint16_t*)0x8012BE10
#define HUD_DEFAULT_A_NOTE_G_ADDR         (uint16_t*)0x8012BE14
#define HUD_DEFAULT_A_NOTE_B_ADDR         (uint16_t*)0x8012BE12

#define HUD_DEFAULT_C_NOTE_R_ADDR         (uint16_t*)0x8012BE1C
#define HUD_DEFAULT_C_NOTE_G_ADDR         (uint16_t*)0x8012BE20
#define HUD_DEFAULT_C_NOTE_B_ADDR         (uint16_t*)0x8012BE1E

#define HUD_DEFAULT_A_NOTE_GLOW_BASE_ADDR       (colorRGB16_t*)0x801131E0
#define HUD_DEFAULT_A_NOTE_GLOW_MAX_ADDR        (colorRGB16_t*)0x801131E6
#define HUD_DEFAULT_A_NOTE_FONT_GLOW_BASE_ADDR  (colorRGB16_t*)0x801131EC
#define HUD_DEFAULT_A_NOTE_FONT_GLOW_MAX_ADDR   (colorRGB16_t*)0x801131F2

#define HUD_DEFAULT_C_NOTE_GLOW_BASE_ADDR       (colorRGB16_t*)0x801131F8
#define HUD_DEFAULT_C_NOTE_GLOW_MAX_ADDR        (colorRGB16_t*)0x801131FE
#define HUD_DEFAULT_C_NOTE_FONT_GLOW_BASE_ADDR  (colorRGB16_t*)0x80113204
#define HUD_DEFAULT_C_NOTE_FONT_GLOW_MAX_ADDR   (colorRGB16_t*)0x8011320A

/*
    Text Colour Addresses
*/
#define HUD_DEFAULT_TEXT_CURSOR_INNER_BASE_ADDR   (colorRGB16_t*)0x80112F08
#define HUD_DEFAULT_TEXT_CURSOR_INNER_MAX_ADDR    (colorRGB16_t*)0x80112F0E
#define HUD_DEFAULT_TEXT_CURSOR_BORDER_BASE_ADDR  (colorRGB16_t*)0x80112F14
#define HUD_DEFAULT_TEXT_CURSOR_BORDER_MAX_ADDR   (colorRGB16_t*)0x80112F1A

/*
    Default Colours
*/
#define HUD_DEFAULT_HEART_COLOUR                { 0xFF, 0x46, 0x32 }
#define HUD_DEFAULT_DD_HEART_COLOUR             { 0xC8, 0x00, 0x00 }

#define HUD_DEFAULT_A_BUTTON_COLOUR             {90, 90, 255}//GC version. Everything else: {0, 200, 50}
#define HUD_DEFAULT_B_BUTTON_COLOUR             {0, 150, 0} //GC Version. EVerything else: {255, 30, 30}
#define HUD_DEFAULT_C_BUTTON_COLOUR             {255, 160, 0}
#define HUD_DEFAULT_MAGIC_COLOUR                {0, 200, 0}

#define HUD_DEFAULT_BASE_WALLET_RUPEE_COLOUR    { 0xC8, 0xFF, 0x64 } // Base Wallet (Green)
#define HUD_DEFAULT_ADULT_WALLET_RUPEE_COLOUR   { 0x82, 0x82, 0xFF } // Adult's Wallet (Blue)
#define HUD_DEFAULT_GIANT_WALLET_RUPEE_COLOUR   { 0xFF, 0x64, 0x64 } // Giant's Wallet (Red)
#define HUD_DEFAULT_TYCOON_WALLET_RUPEE_COLOUR  { 0xFF, 0x5A, 0xFF } // Tycoon's Wallet (Purple)

#define MIN(a, b) (((a) < (b)) ? (a) : (b))

/*
    User Defined Color Values
*/
extern colorRGB16_t CFG_HEART_COLOR;
extern colorRGB16_t CFG_A_BUTTON_COLOR;
extern colorRGB16_t CFG_B_BUTTON_COLOR;
extern colorRGB16_t CFG_C_BUTTON_COLOR;
extern colorRGB16_t CFG_A_NOTE_COLOR;
extern colorRGB16_t CFG_C_NOTE_COLOR;
extern colorRGB16_t CFG_MAGIC_COLOR;
extern colorRGB16_t CFG_TEXT_CURSOR_COLOR;

/*
    HUD Item Variables
*/
static hud_heart_colour_t       heart_colour;
static hud_item_colour_t        a_button_colour;
static hud_item_colour_t        b_button_colour;
static hud_item_colour_t        c_button_colour;
static hud_note_colour_t        a_note;
static hud_note_colour_t        c_note;
static hud_item_colour_t        magic_colour;
static hud_rupee_colour_t       rupee_colour;
static hud_text_cursor_colour_t cursor_colour;

/*
    Function Declarations
*/
static void hud_init_heart_colours ();
static void hud_init_button_colours ();
static void hud_init_magic_colours ();
static void hud_init_rupee_colours();
static void hud_init_note_colour();
static void hud_init_text_colour();

static void hud_update_heart_colours ();
static void hud_update_button_colours ();
static void hud_update_magic_colour ();
static void hud_update_rupee_colours();
static void hud_update_note_colour();
static void hud_update_text_colour();

/*
    Init Functions

    Initializes the default colours for hud items. If CFG_XXX_COLOR is set to something
    different then the default value defined by OOT (ie. HUD_DEFAULT_HEART_COLOUR, 
    HUD_DEFAULT_BASE_WALLET_RUPEE_COLOUR, etc), then the new default value will be set to 
    the user defined CFG_XXXX_COLOUR. When resetting a HUD item colour, it will revert to 
    the CFG_XXX_COLOUR and not the OOT defined colour. 
*/
void init_hud_colors()
{
  hud_init_heart_colours();
  hud_init_button_colours ();
  hud_init_magic_colours ();
  hud_init_rupee_colours();
  hud_init_note_colour();
  hud_init_text_colour();
}

/*  Init Heart Colours  */
void hud_init_heart_colours ()
{
  z64_bzero(&heart_colour, sizeof(hud_heart_colour_t));

  heart_colour = (hud_heart_colour_t) {
    .normal_no_dd = (hud_item_colour_2_t){
      .data           = HUD_DEFAULT_NORMAL_NO_DD_ADDR,
      .default_colour = HUD_DEFAULT_HEART_COLOUR
    },

    .beating_no_dd = (hud_item_colour_t) {
      .data           = HUD_DEFAULT_BEATING_NO_DD_ADDR,
      .default_colour = HUD_DEFAULT_HEART_COLOUR
    },

    .normal_dd = (hud_item_colour_t) {
      .data           = HUD_DEFAULT_NORMAL_DD_ADDR,
      .default_colour = HUD_DEFAULT_DD_HEART_COLOUR
    },

    .beating_dd = (hud_item_colour_t) {
      .data           = HUD_DEFAULT_BEATING_DD_ADDR,
      .default_colour = HUD_DEFAULT_DD_HEART_COLOUR
    }
  };

  if(CFG_HEART_COLOR.r != heart_colour.normal_no_dd.default_colour.r1 ||
      CFG_HEART_COLOR.g != heart_colour.normal_no_dd.default_colour.g1 ||
      CFG_HEART_COLOR.b != heart_colour.normal_no_dd.default_colour.b1) {

    heart_colour.normal_no_dd.default_colour.r1 = CFG_HEART_COLOR.r;
    heart_colour.normal_no_dd.default_colour.g1 = CFG_HEART_COLOR.g;
    heart_colour.normal_no_dd.default_colour.b1 = CFG_HEART_COLOR.b;
    heart_colour.beating_no_dd.default_colour   = CFG_HEART_COLOR;
    heart_colour.normal_dd.default_colour       = CFG_HEART_COLOR;
    heart_colour.beating_dd.default_colour      = CFG_HEART_COLOR;

  }
}

/*  Init Button Colours */
void hud_init_button_colours ()
{
  //A Button
  z64_bzero (&a_button_colour, sizeof(hud_item_colour_t));
  a_button_colour = (hud_item_colour_t) {
    .data             = HUD_A_BUTTON_ADDR,
    .default_colour   = CFG_A_BUTTON_COLOR
  };

  //B Button
  z64_bzero (&b_button_colour, sizeof(hud_item_colour_t));
  b_button_colour = (hud_item_colour_t) {
    .data             = HUD_B_BUTTON_ADDR,
    .default_colour   = CFG_B_BUTTON_COLOR
  };

  //C Button
  z64_bzero (&c_button_colour, sizeof(hud_item_colour_t));
  c_button_colour = (hud_item_colour_t) {
    .data             = HUD_C_BUTTON_ADDR,
    .default_colour   = CFG_C_BUTTON_COLOR
  };

}

/*  Init Magic Colours  */
void hud_init_magic_colours ()
{
  z64_bzero(&magic_colour, sizeof(hud_item_colour_t));
  magic_colour = (hud_item_colour_t) {
    .default_colour = CFG_MAGIC_COLOR 
  };
}

/*  Init Rupee Colours  */
void hud_init_rupee_colours()
{
    z64_bzero(&rupee_colour, sizeof(hud_rupee_colour_t));
    rupee_colour.base_wallet.default_colour   = (colorRGB16_t)HUD_DEFAULT_BASE_WALLET_RUPEE_COLOUR;
    rupee_colour.adult_wallet.default_colour  = (colorRGB16_t)HUD_DEFAULT_ADULT_WALLET_RUPEE_COLOUR;
    rupee_colour.giants_wallet.default_colour = (colorRGB16_t)HUD_DEFAULT_GIANT_WALLET_RUPEE_COLOUR;
    rupee_colour.tycoon_wallet.default_colour = (colorRGB16_t)HUD_DEFAULT_TYCOON_WALLET_RUPEE_COLOUR;
}

/*  Init Note Colour  */
void hud_init_note_colour()
{
  //A Note
  z64_bzero(&a_note, sizeof(hud_note_colour_t));
  a_note = (hud_note_colour_t) {
    .base = (hud_item_colour_raw_t) {
      .r        = HUD_DEFAULT_A_NOTE_R_ADDR,
      .g        = HUD_DEFAULT_A_NOTE_G_ADDR,
      .b        = HUD_DEFAULT_A_NOTE_B_ADDR,
      .default_colour  = CFG_A_NOTE_COLOR
    },

    .glow_base = (hud_item_colour_t) {
      .data             = HUD_DEFAULT_A_NOTE_GLOW_BASE_ADDR,
      .default_colour   = CFG_A_NOTE_COLOR
    },

    .glow_max = (hud_item_colour_t) {
      .data     = HUD_DEFAULT_A_NOTE_GLOW_MAX_ADDR,
      .default_colour.r  = MIN(CFG_A_NOTE_COLOR.r + 0x32, 0xFF),
      .default_colour.g  = MIN(CFG_A_NOTE_COLOR.g + 0x32, 0xFF),
      .default_colour.b  = MIN(CFG_A_NOTE_COLOR.b + 0x32, 0xFF)
    },

    .font_glow_base = (hud_item_colour_t) {
      .data     = HUD_DEFAULT_A_NOTE_GLOW_BASE_ADDR,
      .default_colour  = CFG_A_NOTE_COLOR
    },

    .font_glow_max = (hud_item_colour_t) {
      .data     = HUD_DEFAULT_A_NOTE_GLOW_MAX_ADDR,
      .default_colour.r  = MIN(CFG_A_NOTE_COLOR.r + 0x32, 0xFF),
      .default_colour.g  = MIN(CFG_A_NOTE_COLOR.g + 0x32, 0xFF),
      .default_colour.b  = MIN(CFG_A_NOTE_COLOR.b + 0x32, 0xFF)
    }
  };

  //C Note
  z64_bzero(&c_note, sizeof(hud_note_colour_t));
  c_note = (hud_note_colour_t) {
    .base = (hud_item_colour_raw_t) {
      .r  = HUD_DEFAULT_C_NOTE_R_ADDR,
      .g  = HUD_DEFAULT_C_NOTE_G_ADDR,
      .b  = HUD_DEFAULT_C_NOTE_B_ADDR,
      .default_colour = CFG_A_NOTE_COLOR
    },

    .glow_base = (hud_item_colour_t) {
      .data           = HUD_DEFAULT_C_NOTE_GLOW_BASE_ADDR,
      .default_colour = CFG_C_NOTE_COLOR
    },

    .glow_max = (hud_item_colour_t) {
      .data           = HUD_DEFAULT_C_NOTE_GLOW_MAX_ADDR,
      .default_colour.r = MIN(CFG_C_NOTE_COLOR.r + 0x32, 0xFF),
      .default_colour.g = MIN(CFG_C_NOTE_COLOR.g + 0x32, 0xFF),
      .default_colour.b = MIN(CFG_C_NOTE_COLOR.b + 0x32, 0xFF)
    },

    .font_glow_base = (hud_item_colour_t) {
      .data           = HUD_DEFAULT_C_NOTE_FONT_GLOW_BASE_ADDR,
      .default_colour = CFG_C_NOTE_COLOR
    },

    .font_glow_max = (hud_item_colour_t) {
      .data           = HUD_DEFAULT_C_NOTE_FONT_GLOW_MAX_ADDR,
      .default_colour.r = MIN(CFG_C_NOTE_COLOR.r + 0x32, 0xFF),
      .default_colour.g = MIN(CFG_C_NOTE_COLOR.g + 0x32, 0xFF),
      .default_colour.b = MIN(CFG_C_NOTE_COLOR.b + 0x32, 0xFF)
    }
  };
}

/*  Init Text Colour*/
void hud_init_text_colour()
{
  z64_bzero(&cursor_colour, sizeof(hud_text_cursor_colour_t));
  cursor_colour = (hud_text_cursor_colour_t) {
    .inner_base = (hud_item_colour_t) {
      .data     = HUD_DEFAULT_TEXT_CURSOR_INNER_BASE_ADDR,
      .default_colour  = CFG_TEXT_CURSOR_COLOR
    },

    .inner_max = (hud_item_colour_t) {
      .data       = HUD_DEFAULT_TEXT_CURSOR_INNER_MAX_ADDR,
      .default_colour.r  = MIN(CFG_TEXT_CURSOR_COLOR.r + 0x32, 0xFF),
      .default_colour.g  = MIN(CFG_TEXT_CURSOR_COLOR.g + 0x32, 0xFF),
      .default_colour.b  = MIN(CFG_TEXT_CURSOR_COLOR.b + 0x32, 0xFF)
    },

    .border_base = (hud_item_colour_t) {
      .data     = HUD_DEFAULT_TEXT_CURSOR_BORDER_BASE_ADDR,
      .default_colour  = CFG_TEXT_CURSOR_COLOR
    },

    .border_max = (hud_item_colour_t) {
      .data       = HUD_DEFAULT_TEXT_CURSOR_BORDER_MAX_ADDR,
      .default_colour.r  = MIN(CFG_TEXT_CURSOR_COLOR.r + 0x32, 0xFF),
      .default_colour.g  = MIN(CFG_TEXT_CURSOR_COLOR.g + 0x32, 0xFF),
      .default_colour.b  = MIN(CFG_TEXT_CURSOR_COLOR.b + 0x32, 0xFF)
    }
  };
}

/*
    Update Functions
*/
void update_hud_colors() {
  hud_update_heart_colours ();
  hud_update_button_colours ();
  hud_update_magic_colour ();
  //hud_update_rupee_colours();
  hud_update_note_colour();
  hud_update_text_colour();
}

/*  Update Heart Colours  */
void hud_update_heart_colours ()
{
  //Normal No DD
  if (heart_colour.normal_no_dd.override) 
    (*heart_colour.normal_no_dd.data) = heart_colour.normal_no_dd.override_colour; 
  else
    (*heart_colour.normal_no_dd.data) = heart_colour.normal_no_dd.default_colour;

  //Beating No DD
  if (heart_colour.beating_no_dd.override)
    (*heart_colour.beating_no_dd.data) = heart_colour.beating_no_dd.override_colour; 
  else
    (*heart_colour.beating_no_dd.data) = (colorRGB16_t)HUD_DEFAULT_HEART_COLOUR;//heart_colour.beating_no_dd.default_colour;

  //Normal DD
  if (heart_colour.normal_dd.override)
    (*heart_colour.normal_dd.data) = heart_colour.normal_dd.override_colour; 
  else
    (*heart_colour.normal_dd.data) = heart_colour.normal_dd.default_colour;

  //Beating DD
  if (heart_colour.beating_dd.override)
    (*heart_colour.beating_dd.data) = heart_colour.beating_dd.override_colour; 
  else
    (*heart_colour.beating_dd.data) = heart_colour.beating_dd.default_colour;
}

/*  Update Button Colours */
void hud_update_button_colours ()
{
  //A Button
  if(a_button_colour.override)
    (*a_button_colour.data) = a_button_colour.override_colour;
  else
    (*a_button_colour.data) = a_button_colour.default_colour;

  //B Button
  if(b_button_colour.override)
    (*b_button_colour.data) = b_button_colour.override_colour;
  else
    (*b_button_colour.data) = b_button_colour.default_colour;

  //C Button
  if(c_button_colour.override)
    (*c_button_colour.data) = c_button_colour.override_colour;
  else
    (*c_button_colour.data) = c_button_colour.default_colour;
}

/*  Update Magic Color  */
void hud_update_magic_colour ()
{
  //TODO: test if magic colour is working correctly
  //TODO: remove comments if needed
  /*if(magic_colour.override)
    (*magic_colour.data) = magic_colour.override_colour;
  else
    (*magic_colour.data) = magic_colour.default_colour;*/
}

/*  Update Rupee Colours  */
void hud_update_rupee_colours()
{
  //TODO: remove comments once rupee_hud_colour is removed
  /*uint32_t wallet_type = z64_file.wallet;

  switch(wallet_type) {
    case BASE://Base Wallet
        if(rupee_colour.base_wallet.override) 
          (*rupee_colour.base_wallet.data) = rupee_colour.base_wallet.override_colour;
        else
          (*rupee_colour.base_wallet.data) = rupee_colour.base_wallet.default_colour;
      break;

    case ADULT://Adult Wallet
        if(rupee_colour.adult_wallet.override) 
          (*rupee_colour.adult_wallet.data) = rupee_colour.adult_wallet.override_colour;
        else
          (*rupee_colour.adult_wallet.data) = rupee_colour.adult_wallet.default_colour;
      break;

    case GIANT://Giant's Wallet
      if(rupee_colour.giants_wallet.override) 
          (*rupee_colour.giants_wallet.data) = rupee_colour.giants_wallet.override_colour;
        else
          (*rupee_colour.giants_wallet.data) = rupee_colour.giants_wallet.default_colour;
      break;

    case TYCOON://Tycoon Wallet
      if(rupee_colour.tycoon_wallet.override) 
          (*rupee_colour.tycoon_wallet.data) = rupee_colour.tycoon_wallet.override_colour;
        else
          (*rupee_colour.tycoon_wallet.data) = rupee_colour.tycoon_wallet.default_colour;
      break;

  }*/
}

/*  Update Note Colour  */
void hud_update_note_colour()
{
  //A Note Base Colour
  if(a_note.base.override) {
    (*a_note.base.r) = a_note.base.override_colour.r;
    (*a_note.base.g) = a_note.base.override_colour.g;
    (*a_note.base.b) = a_note.base.override_colour.b;
  } else {
    (*a_note.base.r) = a_note.base.default_colour.r;
    (*a_note.base.g) = a_note.base.default_colour.g;
    (*a_note.base.b) = a_note.base.default_colour.b;
  }

  //A Note Glow Base Colour
  if(a_note.glow_base.override)
    (*a_note.glow_base.data)  = a_note.glow_base.override_colour;
  else
    (*a_note.glow_base.data)  = a_note.glow_base.default_colour;

  //A Note Glow Max Colour
  if(a_note.glow_max.override)
    (*a_note.glow_max.data)   = a_note.glow_max.override_colour;
  else
    (*a_note.glow_max.data)   = a_note.glow_max.default_colour;

  //A Note Font Glow Base Colour
  if(a_note.font_glow_base.override)
    (*a_note.font_glow_base.data)  = a_note.font_glow_base.override_colour;
  else
    (*a_note.font_glow_base.data)  = a_note.font_glow_base.default_colour;

  //A Note Font Glow Max Colour
  if(a_note.font_glow_max.override)
    (*a_note.font_glow_max.data)   = a_note.font_glow_max.override_colour;
  else
    (*a_note.font_glow_max.data)   = a_note.font_glow_max.default_colour;

  //C Note Base Colour
  if(c_note.base.override) {
    (*c_note.base.r) = c_note.base.override_colour.r;
    (*c_note.base.g) = c_note.base.override_colour.g;
    (*c_note.base.b) = c_note.base.override_colour.b;
  } else {
    (*c_note.base.r) = c_note.base.default_colour.r;
    (*c_note.base.g) = c_note.base.default_colour.g;
    (*c_note.base.b) = c_note.base.default_colour.b;
  }

  //C Note Glow Base Colour
  if(c_note.glow_base.override)
    (*c_note.glow_base.data)  = c_note.glow_base.override_colour;
  else
    (*c_note.glow_base.data)  = c_note.glow_base.default_colour;

  //C Note Glow Max Colour
  if(c_note.glow_max.override)
    (*c_note.glow_max.data)   = c_note.glow_max.override_colour;
  else
    (*c_note.glow_max.data)   = c_note.glow_max.default_colour;

  //C Note Font Glow Base Colour
  if(c_note.font_glow_base.override)
    (*c_note.font_glow_base.data)  = c_note.font_glow_base.override_colour;
  else
    (*c_note.font_glow_base.data)  = c_note.font_glow_base.default_colour;

  //C Note Font Glow Max Colour
  if(c_note.font_glow_max.override)
    (*c_note.font_glow_max.data)   = c_note.font_glow_max.override_colour;
  else
    (*c_note.font_glow_max.data)   = c_note.font_glow_max.default_colour;
  
}

/*  Update Text Colour  */
void hud_update_text_colour()
{
  //Inner Base Colour
  if(cursor_colour.inner_base.override)
    (*cursor_colour.inner_base.data) = cursor_colour.inner_base.override_colour;
  else
    (*cursor_colour.inner_base.data) = cursor_colour.inner_base.default_colour;

  //Inner Max Colour
  if(cursor_colour.inner_max.override)
    (*cursor_colour.inner_max.data) = cursor_colour.inner_max.override_colour;
  else
    (*cursor_colour.inner_max.data) = cursor_colour.inner_max.default_colour;

  //Border Base Colour
  if(cursor_colour.border_base.override)
    (*cursor_colour.border_base.data) = cursor_colour.border_base.override_colour;
  else
    (*cursor_colour.border_base.data) = cursor_colour.border_base.default_colour;

  //Border Max Colour
  if(cursor_colour.border_max.override)
    (*cursor_colour.border_max.data) = cursor_colour.border_max.override_colour;
  else
    (*cursor_colour.border_max.data) = cursor_colour.border_max.default_colour;
}


/*
      Override Functions

    Override the default colour of hud item type 'type' to color. If 'type' is a button, button_type needs to be specified. 
    If 'type' is not a button, button_type will be ignored. If 'type' is a wallet, wallet_type needs to be specified.
    If 'type' is not a wallet, wallet_type will be ignored.
*/
void override_hud_color(hud_item_type_t type, 
                        hud_heart_type_t heart_type,
                        hud_button_type_t button_type, 
                        hud_wallet_type_t wallet_type, 
                        hud_note_type_t note_type,
                        colorRGB16_t color)
{
  switch(type) {
    case HEART:
      hud_override_heart_colour(heart_type, color);
      break;
    
    case BUTTON:
      hud_override_button_colour(button_type, color);
      break;

    case MAGIC:
      hud_override_magic_colour(color);
      break;

    case RUPEE:
      hud_override_rupee_colour(wallet_type, color);
      break;

    case NOTE:
      hud_override_note_colour(note_type, color);
      break;

    case TEXT:
      hud_override_text_colour(color);
      break;

    case ALL_ITEM_TYPES:
      hud_override_heart_colour(heart_type, color);
      hud_override_button_colour(button_type, color);
      hud_override_magic_colour(color);
      hud_override_rupee_colour(wallet_type, color);
      hud_override_note_colour(note_type, color);
      hud_override_text_colour(color);
      break;

  }
}

/*  Override Heart Colour */
void hud_override_heart_colour(hud_heart_type_t heart_type, colorRGB16_t color)
{
  switch(heart_type) {
    case NORMAL_NO_DD:
      heart_colour.normal_no_dd.override_colour.r1 = color.r;
      heart_colour.normal_no_dd.override_colour.g1 = color.g;
      heart_colour.normal_no_dd.override_colour.b1 = color.b;
      heart_colour.normal_no_dd.override  = true;
      break;

    case BEATING_NO_DD:
      heart_colour.beating_no_dd.override_colour = color;
      heart_colour.beating_no_dd.override = true;
      break;

    case NORMAL_DD:
      heart_colour.normal_dd.override_colour  = color;
      heart_colour.normal_dd.override = true;
      break;

    case BEATING_DD:
      heart_colour.beating_dd.override_colour = color;
      heart_colour.beating_dd.override  = true;
      break;
    
    case ALL_HEART_TYPES:
      heart_colour.normal_no_dd.override_colour.r1 = color.r;
      heart_colour.normal_no_dd.override_colour.g1 = color.g;
      heart_colour.normal_no_dd.override_colour.b1 = color.b;
      heart_colour.normal_no_dd.override  = true;

      heart_colour.beating_no_dd.override_colour = color;
      heart_colour.beating_no_dd.override = true;

      heart_colour.normal_dd.override_colour  = color;
      heart_colour.normal_dd.override = true;

      heart_colour.beating_dd.override_colour = color;
      heart_colour.beating_dd.override  = true;
      break;
  }
}

/*  Override Button Colour  */
void hud_override_button_colour(hud_button_type_t button_type, colorRGB16_t color)
{
  switch(button_type) {
    case A_BUTTON:
      a_button_colour.override_colour = color;
      a_button_colour.override  = true;
      break;

    case B_BUTTON:
      b_button_colour.override_colour = color;
      b_button_colour.override = true;
      break;

    case C_BUTTON:
      c_button_colour.override_colour = color;
      c_button_colour.override = true;
      break;

    case ALL_BUTTON_TYPES:
      a_button_colour.override_colour = color;
      a_button_colour.override  = true;
      
      b_button_colour.override_colour = color;
      b_button_colour.override = true;
      
      c_button_colour.override_colour = color;
      c_button_colour.override = true;
      break;
  }
}

/*  Override Magic Colour */
void hud_override_magic_colour(colorRGB16_t color)
{
  magic_colour.override_colour = color;
  magic_colour.override = true;
}

/*  Override Rupee Colour */
void hud_override_rupee_colour(hud_wallet_type_t wallet_type, colorRGB16_t color)
{
  switch(wallet_type){
    case BASE:
      rupee_colour.base_wallet.override_colour = color;
      rupee_colour.base_wallet.override = true;
      break;
    
    case ADULT:
      rupee_colour.adult_wallet.override_colour = color;
      rupee_colour.adult_wallet.override = true;
      break;

    case GIANT:
      rupee_colour.giants_wallet.override_colour = color;
      rupee_colour.giants_wallet.override = true;
      break;

    case TYCOON:
      rupee_colour.tycoon_wallet.override_colour = color;
      rupee_colour.tycoon_wallet.override = true;
      break;

    case ALL_WALLET_TYPES:
      rupee_colour.base_wallet.override_colour = color;
      rupee_colour.base_wallet.override = true;
      
      rupee_colour.adult_wallet.override_colour = color;
      rupee_colour.adult_wallet.override = true;
      
      rupee_colour.giants_wallet.override_colour = color;
      rupee_colour.giants_wallet.override = true;
      
      rupee_colour.tycoon_wallet.override_colour = color;
      rupee_colour.tycoon_wallet.override = true;
      break;
  }
}

/*  Override Note Colour  */
void hud_override_note_colour(hud_note_type_t note_type, colorRGB16_t color)
{
  switch(note_type) {
    case A_NOTE:
      a_note.base.override_colour   = color;
      a_note.base.override          = true;

      a_note.glow_base.override_colour    = color;
      a_note.glow_base.override           = true;

      a_note.glow_max.override_colour.r   = MIN(color.r + 0x32, 0xFF);
      a_note.glow_max.override_colour.g   = MIN(color.g + 0x32, 0xFF);
      a_note.glow_max.override_colour.b   = MIN(color.b + 0x32, 0xFF);
      a_note.glow_max.override            = true;

      a_note.font_glow_base.override_colour   = color;
      a_note.font_glow_base.override          = true;

      a_note.font_glow_max.override_colour.r  = MIN(color.r + 0x32, 0xFF);
      a_note.font_glow_max.override_colour.g  = MIN(color.g + 0x32, 0xFF);
      a_note.font_glow_max.override_colour.b  = MIN(color.b + 0x32, 0xFF);
      a_note.font_glow_max.override           = true;
      break;
    
    case C_NOTE:
      c_note.base.override_colour   = color;
      c_note.base.override          = true;

      c_note.glow_base.override_colour    = color;
      c_note.glow_base.override           = true;

      c_note.glow_max.override_colour.r   = MIN(color.r + 0x32, 0xFF);
      c_note.glow_max.override_colour.g   = MIN(color.g + 0x32, 0xFF);
      c_note.glow_max.override_colour.b   = MIN(color.b + 0x32, 0xFF);
      c_note.glow_max.override            = true;

      c_note.font_glow_base.override_colour   = color;
      c_note.font_glow_base.override          = true;

      c_note.font_glow_max.override_colour.r  = MIN(color.r + 0x32, 0xFF);
      c_note.font_glow_max.override_colour.g  = MIN(color.g + 0x32, 0xFF);
      c_note.font_glow_max.override_colour.b  = MIN(color.b + 0x32, 0xFF);
      c_note.font_glow_max.override           = true;
      break;

    case ALL_NOTE_TYPES:
    default:
      //Ignore
      break;
  }
}

/*  Override Text Colour  */
void hud_override_text_colour(colorRGB16_t color)
{
  cursor_colour.border_base.override_colour   = color;
  cursor_colour.border_base.override          = true;

  cursor_colour.border_max.override_colour.r  = MIN(color.r + 0x32, 0xFF);
  cursor_colour.border_max.override_colour.g  = MIN(color.g + 0x32, 0xFF);
  cursor_colour.border_max.override_colour.b  = MIN(color.b + 0x32, 0xFF);
  cursor_colour.border_max.override           = true;

  cursor_colour.inner_base.override_colour    = color;
  cursor_colour.inner_base.override           = true;

  cursor_colour.inner_max.override_colour.r   = MIN(color.r + 0x32, 0xFF);
  cursor_colour.inner_max.override_colour.g   = MIN(color.g + 0x32, 0xFF);
  cursor_colour.inner_max.override_colour.b   = MIN(color.b + 0x32, 0xFF);
  cursor_colour.inner_max.override            = true;
}

/*
    Get Functions

    Returns a specified HUD item colour
*/
colorRGB16_t get_hud_color(hud_item_type_t type, 
                            hud_heart_type_t heart_type,
                            hud_button_type_t button_type, 
                            hud_wallet_type_t wallet_type, 
                            hud_note_type_t note_type)
{
  colorRGB16_t  return_colour;

  switch(type) {
    case HEART:
      return_colour = hud_get_heart_colour(heart_type);
      break;
    
    case BUTTON:
      return_colour = hud_get_button_colour(button_type);
      break;
    
    case MAGIC:
      return_colour = hud_get_magic_colour();
      break;

    case RUPEE:
      return_colour = hud_get_rupee_colour(wallet_type);
      break;

    case NOTE:
      return_colour = hud_get_note_colour(note_type);
      break;

    case TEXT:
      return_colour = hud_get_text_colour();
      break;

    case NO_ITEM_TYPE:
    case ALL_ITEM_TYPES:
    default:
      //Ignore
      break;
  }

  return return_colour;
}

/*  Get Heart Colour  */
colorRGB16_t hud_get_heart_colour(hud_heart_type_t heart_type)
{
  colorRGB16_t  return_colour = {0,0,0};
  switch(heart_type) {
    case NORMAL_NO_DD:
      if(heart_colour.normal_no_dd.override) { 
        return_colour.r = heart_colour.normal_no_dd.override_colour.r1;
        return_colour.g = heart_colour.normal_no_dd.override_colour.g1;
        return_colour.b = heart_colour.normal_no_dd.override_colour.b1;
      } else {
        return_colour.r = heart_colour.normal_no_dd.default_colour.r1;
        return_colour.g = heart_colour.normal_no_dd.default_colour.g1;
        return_colour.b = heart_colour.normal_no_dd.default_colour.b1;
      }
      break;

    case BEATING_NO_DD:
      if(heart_colour.beating_no_dd.override)
        return_colour = heart_colour.beating_no_dd.override_colour;
      else
        return_colour = heart_colour.beating_no_dd.default_colour;
      break;

    case NORMAL_DD:
      if(heart_colour.normal_dd.override)
        return_colour = heart_colour.normal_dd.override_colour;
      else
        return_colour = heart_colour.normal_dd.default_colour;
      break;

    case BEATING_DD:
      if(heart_colour.beating_dd.override)
        return_colour = heart_colour.beating_dd.override_colour;
      else
        return_colour = heart_colour.beating_dd.default_colour;
      break;
    
    case ALL_HEART_TYPES:
    default:
      //Ignored
      break;
  }
  return return_colour;
}

/*  Get Button Colour */
colorRGB16_t hud_get_button_colour(hud_button_type_t button_type)
{
  colorRGB16_t  return_colour = {0,0,0};

  switch(button_type) {

    case A_BUTTON:
      if(a_button_colour.override)
        return_colour = a_button_colour.override_colour;
      else
        return_colour = a_button_colour.default_colour;
      break;

    case B_BUTTON:
      if(b_button_colour.override)
        return_colour = b_button_colour.override_colour;
      else
        return_colour = b_button_colour.default_colour;
      break;
    
    case C_BUTTON:
      if(c_button_colour.override)
        return_colour = c_button_colour.override_colour;
      else
        return_colour = c_button_colour.default_colour;
      break;

    case ALL_BUTTON_TYPES:
    default:
      //Ignored
      break;
  }

  return return_colour;
}

/*  Get Magic Colour  */
colorRGB16_t hud_get_magic_colour()
{
  if(magic_colour.override)
    return magic_colour.override_colour;
  else 
    return magic_colour.default_colour;
}

/*  Get Rupee Colour  */
colorRGB16_t hud_get_rupee_colour(hud_wallet_type_t wallet_type)
{
  colorRGB16_t  return_colour;

  switch(wallet_type) {
    case BASE:
      if (rupee_colour.base_wallet.override)
        return_colour = rupee_colour.base_wallet.override_colour;
      else
        return_colour = rupee_colour.base_wallet.default_colour;
      break;

    case ADULT:
      if (rupee_colour.adult_wallet.override)
        return_colour = rupee_colour.adult_wallet.override_colour;
      else
        return_colour = rupee_colour.adult_wallet.default_colour;
      break;

    case GIANT:
      if (rupee_colour.giants_wallet.override)
        return_colour = rupee_colour.giants_wallet.override_colour;
      else
        return_colour = rupee_colour.giants_wallet.default_colour;
      break;

    case TYCOON:
      if (rupee_colour.tycoon_wallet.override)
        return_colour = rupee_colour.tycoon_wallet.override_colour;
      else
        return_colour = rupee_colour.tycoon_wallet.default_colour;
      break;

    case NO_WALLET_TYPE:
    case ALL_WALLET_TYPES:
    default:
      //Ignore
      break;
  }
  return return_colour;
}

/*  Get Note Colour */
colorRGB16_t hud_get_note_colour(hud_note_type_t note_type)
{
  colorRGB16_t  return_colour = {0,0,0};
  switch(note_type) {
    case A_NOTE:
      if (a_note.base.override) {
        return_colour.r = a_note.base.default_colour.r;
        return_colour.g = a_note.base.default_colour.g;
        return_colour.b = a_note.base.default_colour.b;
      } else {
        return_colour.r = a_note.base.override_colour.r;
        return_colour.g = a_note.base.override_colour.g;
        return_colour.b = a_note.base.override_colour.b;
      }
      break;

    case C_NOTE:
      if (a_note.base.override) {
        return_colour.r = c_note.base.default_colour.r;
        return_colour.g = c_note.base.default_colour.g;
        return_colour.b = c_note.base.default_colour.b;
      } else {
        return_colour.r = c_note.base.override_colour.r;
        return_colour.g = c_note.base.override_colour.g;
        return_colour.b = c_note.base.override_colour.b;
      }
      break;

    case NO_NOTE_TYPE:
    case ALL_NOTE_TYPES:
    default:
      //Ignore
      break;
  }
  return return_colour;
}

/*  Get Text Colour */
colorRGB16_t hud_get_text_colour()
{
  if(cursor_colour.inner_base.override)
    return cursor_colour.inner_base.override_colour;
  else
    return cursor_colour.inner_base.default_colour;
}

/*
    Reset Functions

    Resets a specified HUD colour to the value specified in CFG_XXX_COLOR
*/
void reset_hud_color(hud_item_type_t type, 
                        hud_heart_type_t heart_type,
                        hud_button_type_t button_type, 
                        hud_wallet_type_t wallet_type, 
                        hud_note_type_t note_type)
{

}

/*  Reset Heart Colour*/
void hud_reset_heart_colour(hud_heart_type_t heart_type)
{
  switch(heart_type) {
    case NORMAL_NO_DD:
      z64_bzero(&heart_colour.normal_no_dd.override_colour, sizeof(colorRGB16_t));
      heart_colour.normal_no_dd.override = false;
      break;

    case BEATING_NO_DD:
      z64_bzero(&heart_colour.beating_no_dd.override_colour, sizeof(colorRGB16_t));
      heart_colour.beating_no_dd.override = false;
      break;

    case NORMAL_DD:
      z64_bzero(&heart_colour.normal_dd.override_colour, sizeof(colorRGB16_t));
      heart_colour.normal_dd.override = false;
      break;

    case BEATING_DD:
      z64_bzero(&heart_colour.beating_dd.override_colour, sizeof(colorRGB16_t));
      heart_colour.beating_dd.override = false;
      break;

    case ALL_HEART_TYPES:
      z64_bzero(&heart_colour.normal_no_dd.override_colour, sizeof(colorRGB16_t));
      heart_colour.normal_no_dd.override = false;

      z64_bzero(&heart_colour.beating_no_dd.override_colour, sizeof(colorRGB16_t));
      heart_colour.beating_no_dd.override = false;
      
      z64_bzero(&heart_colour.normal_dd.override_colour, sizeof(colorRGB16_t));
      heart_colour.normal_dd.override = false;
      
      z64_bzero(&heart_colour.beating_dd.override_colour, sizeof(colorRGB16_t));
      heart_colour.beating_dd.override = false;
      break;

    case NO_HEART_TYPE:
    default:
      //Ignore
      break;
  }
}

/*  Reset Button Colour */
void hud_reset_button_colour(hud_button_type_t button_type)
{
  switch(button_type) {
    case A_BUTTON:
      z64_bzero(&a_button_colour.override_colour, sizeof(colorRGB16_t));
      a_button_colour.override = false;
      break;

    case B_BUTTON:
      z64_bzero(&b_button_colour.override_colour, sizeof(colorRGB16_t));
      b_button_colour.override = false;
      break;

    case C_BUTTON:
      z64_bzero(&c_button_colour.override_colour, sizeof(colorRGB16_t));
      c_button_colour.override = false;
      break;

    case ALL_BUTTON_TYPES:
      z64_bzero(&a_button_colour.override_colour, sizeof(colorRGB16_t));
      a_button_colour.override = false;

      z64_bzero(&b_button_colour.override_colour, sizeof(colorRGB16_t));
      b_button_colour.override = false;

      z64_bzero(&c_button_colour.override_colour, sizeof(colorRGB16_t));
      c_button_colour.override = false;
      break;

    case NO_BUTTON_TYPE:
    default:
      //Ignore
      break;
  }
}

/*  Reset Magic Colour  */
void hud_reset_magic_colour()
{
  z64_bzero(&magic_colour.override_colour, sizeof(colorRGB16_t));
  magic_colour.override = false;
}

/*  Reset Rupee Colour  */
void hud_reset_rupee_colour(hud_wallet_type_t wallet_type)
{
  switch(wallet_type) {
    case BASE:
      z64_bzero(&rupee_colour.base_wallet.override_colour, sizeof(colorRGB16_t));
      rupee_colour.base_wallet.override = false;
      break;

    case ADULT:
      z64_bzero(&rupee_colour.adult_wallet.override_colour, sizeof(colorRGB16_t));
      rupee_colour.adult_wallet.override = false;
      break;

    case GIANT:
      z64_bzero(&rupee_colour.giants_wallet.override_colour, sizeof(colorRGB16_t));
      rupee_colour.giants_wallet.override = false;
      break;

    case TYCOON:
      z64_bzero(&rupee_colour.tycoon_wallet.override_colour, sizeof(colorRGB16_t));
      rupee_colour.tycoon_wallet.override = false;
      break;

    case ALL_WALLET_TYPES:
      z64_bzero(&rupee_colour.base_wallet.override_colour, sizeof(colorRGB16_t));
      rupee_colour.base_wallet.override = false;

      z64_bzero(&rupee_colour.adult_wallet.override_colour, sizeof(colorRGB16_t));
      rupee_colour.adult_wallet.override = false;

      z64_bzero(&rupee_colour.giants_wallet.override_colour, sizeof(colorRGB16_t));
      rupee_colour.giants_wallet.override = false;

      z64_bzero(&rupee_colour.tycoon_wallet.override_colour, sizeof(colorRGB16_t));
      rupee_colour.tycoon_wallet.override = false;
      break;

    case NO_WALLET_TYPE:
    default:
      //Ignore
      break;
  }
}

/*  Reset Note Colour */
void hud_reset_note_colour(hud_note_type_t note_type)
{
  switch(note_type) {
    case A_NOTE:
      z64_bzero(&a_note.base.override_colour, sizeof(colorRGB16_t));
      a_note.base.override = false;
      
      z64_bzero(&a_note.glow_base.override_colour, sizeof(colorRGB16_t));
      a_note.glow_base.override = false;

      z64_bzero(&a_note.glow_max.override_colour, sizeof(colorRGB16_t));
      a_note.glow_max.override = false;
      
      z64_bzero(&a_note.font_glow_base.override_colour, sizeof(colorRGB16_t));
      a_note.font_glow_base.override = false;

      z64_bzero(&a_note.font_glow_max.override_colour, sizeof(colorRGB16_t));
      a_note.font_glow_max.override = false;
      break;

    case C_NOTE:
      z64_bzero(&c_note.base.override_colour, sizeof(colorRGB16_t));
      a_note.base.override = false;
      
      z64_bzero(&c_note.glow_base.override_colour, sizeof(colorRGB16_t));
      a_note.glow_base.override = false;

      z64_bzero(&c_note.glow_max.override_colour, sizeof(colorRGB16_t));
      a_note.glow_max.override = false;
      
      z64_bzero(&c_note.font_glow_base.override_colour, sizeof(colorRGB16_t));
      a_note.font_glow_base.override = false;

      z64_bzero(&c_note.font_glow_max.override_colour, sizeof(colorRGB16_t));
      a_note.font_glow_max.override = false;
      break;

    case ALL_NOTE_TYPES:
      //A Note
      z64_bzero(&a_note.base.override_colour, sizeof(colorRGB16_t));
      a_note.base.override = false;
      
      z64_bzero(&a_note.glow_base.override_colour, sizeof(colorRGB16_t));
      a_note.glow_base.override = false;

      z64_bzero(&a_note.glow_max.override_colour, sizeof(colorRGB16_t));
      a_note.glow_max.override = false;
      
      z64_bzero(&a_note.font_glow_base.override_colour, sizeof(colorRGB16_t));
      a_note.font_glow_base.override = false;

      z64_bzero(&a_note.font_glow_max.override_colour, sizeof(colorRGB16_t));
      a_note.font_glow_max.override = false;

      //C Note
      z64_bzero(&c_note.base.override_colour, sizeof(colorRGB16_t));
      a_note.base.override = false;
      
      z64_bzero(&c_note.glow_base.override_colour, sizeof(colorRGB16_t));
      a_note.glow_base.override = false;

      z64_bzero(&c_note.glow_max.override_colour, sizeof(colorRGB16_t));
      a_note.glow_max.override = false;
      
      z64_bzero(&c_note.font_glow_base.override_colour, sizeof(colorRGB16_t));
      a_note.font_glow_base.override = false;

      z64_bzero(&c_note.font_glow_max.override_colour, sizeof(colorRGB16_t));
      a_note.font_glow_max.override = false;
      break;

    case NO_NOTE_TYPE:
    default:
      //Ignore
      break;
  }
}

/*  Reset Text Colour */
void hud_reset_text_colour()
{
  z64_bzero(&cursor_colour.inner_base.override_colour, sizeof(colorRGB16_t));
  cursor_colour.inner_base.override = false;
  
  z64_bzero(&cursor_colour.inner_max.override_colour, sizeof(colorRGB16_t));
  cursor_colour.inner_max.override = false;

  z64_bzero(&cursor_colour.border_base.override_colour, sizeof(colorRGB16_t));
  cursor_colour.border_base.override = false;
  
  z64_bzero(&cursor_colour.border_max.override_colour, sizeof(colorRGB16_t));
  cursor_colour.border_max.override = false;
}

/*  TODO: remove rupee_hud_color*/
uint32_t rupee_hud_color() {
  colorRGB16_t current_color = hud_get_rupee_colour(z64_file.wallet);
  return (current_color.r << 24) +  (current_color.g << 16) +  (current_color.b << 8);
}