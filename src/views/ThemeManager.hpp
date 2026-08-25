#pragma once

#include "../../lvgl/lvgl.h"
#include "../models/SettingsModel.hpp"

class ThemeManager {
public:
    static ThemeManager& getInstance() {
        static ThemeManager instance;
        return instance;
    }

    void init();
    void applyTheme(AppTheme theme);

    // Color getters
    lv_color_t getColorBg() const { return m_colorBg; }
    lv_color_t getColorSurface() const { return m_colorSurface; }
    lv_color_t getColorCard() const { return m_colorCard; }
    lv_color_t getColorAccent() const { return m_colorAccent; }
    lv_color_t getColorAccentHover() const { return m_colorAccentHover; }
    lv_color_t getColorText() const { return m_colorText; }
    lv_color_t getColorTextMuted() const { return m_colorTextMuted; }
    lv_color_t getColorBorder() const { return m_colorBorder; }
    lv_color_t getColorBtnNum() const { return m_colorBtnNum; }
    lv_color_t getColorBtnOp() const { return m_colorBtnOp; }

    // Reusable styles with hover & active states
    lv_style_t* getCardStyle() { return &m_styleCard; }
    lv_style_t* getBtnNumStyle() { return &m_styleBtnNum; }
    lv_style_t* getBtnOpStyle() { return &m_styleBtnOp; }
    lv_style_t* getBtnAccentStyle() { return &m_styleBtnAccent; }
    lv_style_t* getSidebarBtnStyle() { return &m_styleSidebarBtn; }
    lv_style_t* getSidebarBtnActiveStyle() { return &m_styleSidebarBtnActive; }
    lv_style_t* getInputStyle() { return &m_styleInput; }
    lv_style_t* getTitleStyle() { return &m_styleTitle; }

private:
    ThemeManager();
    ~ThemeManager() = default;

    void updateColors(AppTheme theme);
    void refreshStyles();

    lv_color_t m_colorBg;
    lv_color_t m_colorSurface;
    lv_color_t m_colorCard;
    lv_color_t m_colorAccent;
    lv_color_t m_colorAccentHover;
    lv_color_t m_colorText;
    lv_color_t m_colorTextMuted;
    lv_color_t m_colorBorder;
    lv_color_t m_colorBtnNum;
    lv_color_t m_colorBtnOp;

    lv_style_t m_styleCard;
    lv_style_t m_styleBtnNum;
    lv_style_t m_styleBtnOp;
    lv_style_t m_styleBtnAccent;
    lv_style_t m_styleSidebarBtn;
    lv_style_t m_styleSidebarBtnActive;
    lv_style_t m_styleInput;
    lv_style_t m_styleTitle;

    bool m_initialized = false;
};
