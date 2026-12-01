#ifndef COLOR_STORAGE_H
#define COLOR_STORAGE_H

#include <globals.h>

#define UI_COLOR_DEFAULT_PRI DEFAULT_PRICOLOR
#define UI_COLOR_DEFAULT_SEC DEFAULT_SECCOLOR
#define UI_COLOR_DEFAULT_BG 0x0
#define UI_COLOR_WHITE_PRI 0xFFFF
#define UI_COLOR_WHITE_SEC 0xCE79
#define UI_COLOR_WHITE_BG 0x0
#define UI_COLOR_DARK_GRAY_PRI 0x8430
#define UI_COLOR_DARK_GRAY_SEC 0x4228
#define UI_COLOR_DARK_GRAY_BG 0x18A3
#define UI_COLOR_RED_PRI 0xF800
#define UI_COLOR_RED_SEC 0xC8E4
#define UI_COLOR_RED_BG 0x0
#define UI_COLOR_ORANGE_PRI 0xFC40
#define UI_COLOR_ORANGE_SEC 0xFE30
#define UI_COLOR_ORANGE_BG 0x0
#define UI_COLOR_YELLOW_PRI 0xFFE0
#define UI_COLOR_YELLOW_SEC 0xCE6A
#define UI_COLOR_YELLOW_BG 0x0
#define UI_COLOR_LIME_GREEN_PRI 0xBFE0
#define UI_COLOR_LIME_GREEN_SEC 0xF7F0
#define UI_COLOR_LIME_GREEN_BG 0x0
#define UI_COLOR_GREEN_PRI 0x07E0
#define UI_COLOR_GREEN_SEC 0x75E4
#define UI_COLOR_GREEN_BG 0x0
#define UI_COLOR_DARK_GREEN_PRI 0x0620
#define UI_COLOR_DARK_GREEN_SEC 0x2524
#define UI_COLOR_DARK_GREEN_BG 0x00E0
#define UI_COLOR_LIGHT_BLUE_PRI 0x96FE
#define UI_COLOR_LIGHT_BLUE_SEC 0xD79F
#define UI_COLOR_LIGHT_BLUE_BG 0x0
#define UI_COLOR_BLUE_PRI 0x001F
#define UI_COLOR_BLUE_SEC 0x0019
#define UI_COLOR_BLUE_BG 0x0
#define UI_COLOR_MIDNIGHT_BLUE_PRI 0x1917
#define UI_COLOR_MIDNIGHT_BLUE_SEC 0x52B4
#define UI_COLOR_MIDNIGHT_BLUE_BG 0x0007
#define UI_COLOR_PURPLE_PRI 0x7819
#define UI_COLOR_PURPLE_SEC 0x93B9
#define UI_COLOR_PURPLE_BG 0x0
#define UI_COLOR_MAGENTA_PRI 0xF81F
#define UI_COLOR_MAGENTA_SEC 0xE5FC
#define UI_COLOR_MAGENTA_BG 0x0
#define UI_COLOR_SHOCKING_PINK_PRI 0xEF7C
#define UI_COLOR_SHOCKING_PINK_SEC 0xFE39
#define UI_COLOR_SHOCKING_PINK_BG 0xE015

struct ColorEntry {
    const char *name;
    uint16_t priColor;
    uint16_t secColor;
    uint16_t bgColor;
};

static constexpr ColorEntry UI_COLORS[] = {
    {"Default",       UI_COLOR_DEFAULT_PRI,       UI_COLOR_DEFAULT_SEC,       UI_COLOR_DEFAULT_BG      },
    {"White",         UI_COLOR_WHITE_PRI,         UI_COLOR_WHITE_SEC,         UI_COLOR_WHITE_BG        },
    {"Dark Gray",     UI_COLOR_DARK_GRAY_PRI,     UI_COLOR_DARK_GRAY_SEC,     UI_COLOR_DARK_GRAY_BG    },
    {"Red",           UI_COLOR_RED_PRI,           UI_COLOR_RED_SEC,           UI_COLOR_RED_BG          },
    {"Orange",        UI_COLOR_ORANGE_PRI,        UI_COLOR_ORANGE_SEC,        UI_COLOR_ORANGE_BG       },
    {"Yellow",        UI_COLOR_YELLOW_PRI,        UI_COLOR_YELLOW_SEC,        UI_COLOR_YELLOW_BG       },
    {"Lime Green",    UI_COLOR_LIME_GREEN_PRI,    UI_COLOR_LIME_GREEN_SEC,    UI_COLOR_LIME_GREEN_BG   },
    {"Green",         UI_COLOR_GREEN_PRI,         UI_COLOR_GREEN_SEC,         UI_COLOR_GREEN_BG        },
    {"Dark Green",    UI_COLOR_DARK_GREEN_PRI,    UI_COLOR_DARK_GREEN_SEC,    UI_COLOR_DARK_GREEN_BG   },
    {"Light Blue",    UI_COLOR_LIGHT_BLUE_PRI,    UI_COLOR_LIGHT_BLUE_SEC,    UI_COLOR_LIGHT_BLUE_BG   },
    {"Blue",          UI_COLOR_BLUE_PRI,          UI_COLOR_BLUE_SEC,          UI_COLOR_BLUE_BG         },
    {"Midnight Blue", UI_COLOR_MIDNIGHT_BLUE_PRI, UI_COLOR_MIDNIGHT_BLUE_SEC, UI_COLOR_MIDNIGHT_BLUE_BG},
    {"Purple",        UI_COLOR_PURPLE_PRI,        UI_COLOR_PURPLE_SEC,        UI_COLOR_PURPLE_BG       },
    {"Magenta",       UI_COLOR_MAGENTA_PRI,       UI_COLOR_MAGENTA_SEC,       UI_COLOR_MAGENTA_BG      },
    {"Shocking Pink", UI_COLOR_SHOCKING_PINK_PRI, UI_COLOR_SHOCKING_PINK_SEC, UI_COLOR_SHOCKING_PINK_BG},
};

static constexpr int UI_COLOR_COUNT = sizeof(UI_COLORS) / sizeof(UI_COLORS[0]);

// CLEAR_UI_V05 shared palette, reused by both the submenu renderer and the main-menu carousel.
struct ClearUiPalette {
    uint16_t bg;
    uint16_t panel;
    uint16_t accent;
    uint16_t text;
    uint16_t muted;
    uint16_t disabled;
};

// Approximate perceptual luminance (0..255) from an RGB565 color.
inline uint8_t clearUiLum(uint16_t c) {
    unsigned r = (c >> 11) & 0x1F;
    unsigned g = (c >> 5) & 0x3F;
    unsigned b = c & 0x1F;
    unsigned r8 = r << 3, g6 = g << 2, b8 = b << 3;
    return (uint8_t)((299u * r8 + 587u * g6 + 114u * b8) / 1000u);
}

// Linear blend of two RGB565 colors; t is the weight of b (0..255).
inline uint16_t clearUiBlend(uint16_t a, uint16_t b, unsigned t) {
    int ar = (a >> 11) & 0x1F, ag = (a >> 5) & 0x3F, ab = a & 0x1F;
    int br = (b >> 11) & 0x1F, bg = (b >> 5) & 0x3F, bb = b & 0x1F;
    int r = ar + (br - ar) * (int)t / 255;
    int g = ag + (bg - ag) * (int)t / 255;
    int bl = ab + (bb - ab) * (int)t / 255;
    return (uint16_t)((r << 11) | (g << 5) | bl);
}

// CLEAR_UI_V08_THEME: Bruce's saved colors are the single source of truth.
inline ClearUiPalette clearUiPalette(uint16_t bg, uint16_t accent, uint16_t secondary) {
    // CLEAR_UI_V11: keep the charcoal+cyan look when saved UI colors are unset.
    if (!bg) bg = 0x2945;
    if (!accent) accent = 0x07FF;
    if (!secondary) secondary = 0x4228;
    ClearUiPalette p;
    p.bg = bg;
    p.panel = secondary;
    p.accent = accent;
    p.text = clearUiLum(bg) < 128 ? 0xFFFF : 0x0000;
    p.muted = clearUiBlend(p.text, bg, 65);
    p.disabled = clearUiBlend(p.text, bg, 120);
    return p;
}

#endif // COLOR_STORAGE_H
