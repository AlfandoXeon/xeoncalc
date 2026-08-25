#include "ThemeManager.hpp"

ThemeManager::ThemeManager() {
    updateColors(AppTheme::DarkRed);
}

void ThemeManager::init() {
    if (m_initialized) return;
    refreshStyles();
    m_initialized = true;
}

void ThemeManager::updateColors(AppTheme theme) {
    switch (theme) {
        case AppTheme::DarkRed:
        default:
            m_colorBg = lv_color_hex(0x121212);
            m_colorSurface = lv_color_hex(0x1A1A1A);
            m_colorCard = lv_color_hex(0x222222);
            m_colorAccent = lv_color_hex(0xE50914);
            m_colorAccentHover = lv_color_hex(0xFF2E4D);
            m_colorText = lv_color_hex(0xFFFFFF);
            m_colorTextMuted = lv_color_hex(0xAAAAAA);
            m_colorBorder = lv_color_hex(0x333333);
            m_colorBtnNum = lv_color_hex(0x242424);
            m_colorBtnOp = lv_color_hex(0x1C1C1C);
            break;

        case AppTheme::DarkObsidian:
            m_colorBg = lv_color_hex(0x080808);
            m_colorSurface = lv_color_hex(0x101010);
            m_colorCard = lv_color_hex(0x181818);
            m_colorAccent = lv_color_hex(0xD32F2F);
            m_colorAccentHover = lv_color_hex(0xF44336);
            m_colorText = lv_color_hex(0xF5F5F5);
            m_colorTextMuted = lv_color_hex(0x888888);
            m_colorBorder = lv_color_hex(0x262626);
            m_colorBtnNum = lv_color_hex(0x1A1A1A);
            m_colorBtnOp = lv_color_hex(0x141414);
            break;

        case AppTheme::DarkWine:
            m_colorBg = lv_color_hex(0x140C10);
            m_colorSurface = lv_color_hex(0x1E1218);
            m_colorCard = lv_color_hex(0x281820);
            m_colorAccent = lv_color_hex(0xC2185B);
            m_colorAccentHover = lv_color_hex(0xE91E63);
            m_colorText = lv_color_hex(0xFFFFFF);
            m_colorTextMuted = lv_color_hex(0xB09AA6);
            m_colorBorder = lv_color_hex(0x38222E);
            m_colorBtnNum = lv_color_hex(0x261620);
            m_colorBtnOp = lv_color_hex(0x1E1018);
            break;

        case AppTheme::LightRed:
            m_colorBg = lv_color_hex(0xF0F0F3);
            m_colorSurface = lv_color_hex(0xFFFFFF);
            m_colorCard = lv_color_hex(0xFFFFFF);
            m_colorAccent = lv_color_hex(0xD32F2F);
            m_colorAccentHover = lv_color_hex(0xB71C1C);
            m_colorText = lv_color_hex(0x1F1F1F);
            m_colorTextMuted = lv_color_hex(0x666666);
            m_colorBorder = lv_color_hex(0xDCDCE0);
            m_colorBtnNum = lv_color_hex(0xFCFCFC);
            m_colorBtnOp = lv_color_hex(0xF0F0F2);
            break;
    }
}

void ThemeManager::refreshStyles() {
    // 1. Card Style
    lv_style_init(&m_styleCard);
    lv_style_set_bg_color(&m_styleCard, m_colorCard);
    lv_style_set_bg_opa(&m_styleCard, LV_OPA_COVER);
    lv_style_set_radius(&m_styleCard, 10);
    lv_style_set_border_color(&m_styleCard, m_colorBorder);
    lv_style_set_border_width(&m_styleCard, 1);
    lv_style_set_pad_all(&m_styleCard, 10);
    lv_style_set_text_color(&m_styleCard, m_colorText);

    // 2. Number Button Style (with Hover & Pressed Glow)
    lv_style_init(&m_styleBtnNum);
    lv_style_set_bg_color(&m_styleBtnNum, m_colorBtnNum);
    lv_style_set_bg_opa(&m_styleBtnNum, LV_OPA_COVER);
    lv_style_set_radius(&m_styleBtnNum, 8);
    lv_style_set_border_color(&m_styleBtnNum, m_colorBorder);
    lv_style_set_border_width(&m_styleBtnNum, 1);
    lv_style_set_text_color(&m_styleBtnNum, m_colorText);
    lv_style_set_text_font(&m_styleBtnNum, &lv_font_montserrat_18);
    lv_style_set_shadow_width(&m_styleBtnNum, 0);

    // Hover state for Number Button
    lv_style_set_bg_color(&m_styleBtnNum, lv_color_hex(0x323232));
    lv_style_set_border_color(&m_styleBtnNum, m_colorAccent);
    lv_style_set_border_width(&m_styleBtnNum, 1);
    lv_style_set_shadow_color(&m_styleBtnNum, m_colorAccent);
    lv_style_set_shadow_width(&m_styleBtnNum, 6);
    lv_style_set_shadow_opa(&m_styleBtnNum, LV_OPA_30);

    // 3. Operator Button Style (with Hover & Pressed)
    lv_style_init(&m_styleBtnOp);
    lv_style_set_bg_color(&m_styleBtnOp, m_colorBtnOp);
    lv_style_set_bg_opa(&m_styleBtnOp, LV_OPA_COVER);
    lv_style_set_radius(&m_styleBtnOp, 8);
    lv_style_set_border_color(&m_styleBtnOp, m_colorBorder);
    lv_style_set_border_width(&m_styleBtnOp, 1);
    lv_style_set_text_color(&m_styleBtnOp, m_colorAccentHover);
    lv_style_set_text_font(&m_styleBtnOp, &lv_font_montserrat_16);

    // 4. Accent / Equals / Action Button Style (Neon Crimson Glow)
    lv_style_init(&m_styleBtnAccent);
    lv_style_set_bg_color(&m_styleBtnAccent, m_colorAccent);
    lv_style_set_bg_opa(&m_styleBtnAccent, LV_OPA_COVER);
    lv_style_set_radius(&m_styleBtnAccent, 8);
    lv_style_set_border_width(&m_styleBtnAccent, 0);
    lv_style_set_text_color(&m_styleBtnAccent, lv_color_hex(0xFFFFFF));
    lv_style_set_text_font(&m_styleBtnAccent, &lv_font_montserrat_18);
    lv_style_set_shadow_color(&m_styleBtnAccent, m_colorAccent);
    lv_style_set_shadow_width(&m_styleBtnAccent, 10);
    lv_style_set_shadow_opa(&m_styleBtnAccent, LV_OPA_50);

    // 5. Sidebar Button Style
    lv_style_init(&m_styleSidebarBtn);
    lv_style_set_bg_opa(&m_styleSidebarBtn, LV_OPA_TRANSP);
    lv_style_set_radius(&m_styleSidebarBtn, 8);
    lv_style_set_border_width(&m_styleSidebarBtn, 0);
    lv_style_set_text_color(&m_styleSidebarBtn, m_colorTextMuted);
    lv_style_set_text_font(&m_styleSidebarBtn, &lv_font_montserrat_14);
    lv_style_set_pad_all(&m_styleSidebarBtn, 8);

    // 6. Sidebar Button Active Style
    lv_style_init(&m_styleSidebarBtnActive);
    lv_style_set_bg_color(&m_styleSidebarBtnActive, m_colorCard);
    lv_style_set_bg_opa(&m_styleSidebarBtnActive, LV_OPA_COVER);
    lv_style_set_radius(&m_styleSidebarBtnActive, 8);
    lv_style_set_border_color(&m_styleSidebarBtnActive, m_colorAccent);
    lv_style_set_border_width(&m_styleSidebarBtnActive, 1);
    lv_style_set_text_color(&m_styleSidebarBtnActive, m_colorAccentHover);
    lv_style_set_text_font(&m_styleSidebarBtnActive, &lv_font_montserrat_14);

    // 7. Input Textarea Style
    lv_style_init(&m_styleInput);
    lv_style_set_bg_color(&m_styleInput, m_colorBg);
    lv_style_set_bg_opa(&m_styleInput, LV_OPA_COVER);
    lv_style_set_radius(&m_styleInput, 6);
    lv_style_set_border_color(&m_styleInput, m_colorBorder);
    lv_style_set_border_width(&m_styleInput, 1);
    lv_style_set_text_color(&m_styleInput, m_colorText);
    lv_style_set_text_font(&m_styleInput, &lv_font_montserrat_14);
    lv_style_set_pad_all(&m_styleInput, 8);

    // 8. Title Style
    lv_style_init(&m_styleTitle);
    lv_style_set_text_color(&m_styleTitle, m_colorText);
    lv_style_set_text_font(&m_styleTitle, &lv_font_montserrat_20);
}

void ThemeManager::applyTheme(AppTheme theme) {
    updateColors(theme);
    refreshStyles();
}
