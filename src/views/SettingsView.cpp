#include "SettingsView.hpp"
#include "ThemeManager.hpp"
#include <windows.h>
#include <shellapi.h>

SettingsView::SettingsView() {}

void SettingsView::themeEventHandler(lv_event_t* e) {
    SettingsView* self = static_cast<SettingsView*>(lv_event_get_user_data(e));
    if (!self || !self->m_dropdownTheme) return;

    uint32_t sel = lv_dropdown_get_selected(self->m_dropdownTheme);
    AppTheme theme = static_cast<AppTheme>(sel);
    SettingsModel::getInstance().setTheme(theme);
    ThemeManager::getInstance().applyTheme(theme);

    if (self->m_onThemeChanged) {
        self->m_onThemeChanged(theme);
    }
}

void SettingsView::angleUnitEventHandler(lv_event_t* e) {
    SettingsView* self = static_cast<SettingsView*>(lv_event_get_user_data(e));
    if (!self || !self->m_dropdownAngle) return;

    uint32_t sel = lv_dropdown_get_selected(self->m_dropdownAngle);
    SettingsModel::getInstance().setAngleUnit(static_cast<AngleUnit>(sel));
}

void SettingsView::precisionEventHandler(lv_event_t* e) {
    SettingsView* self = static_cast<SettingsView*>(lv_event_get_user_data(e));
    if (!self || !self->m_dropdownPrecision) return;

    uint32_t sel = lv_dropdown_get_selected(self->m_dropdownPrecision);
    int prec = (sel + 1) * 2; // 2, 4, 6, 8, 10
    SettingsModel::getInstance().setPrecision(prec);
}

void SettingsView::clearHistoryEventHandler(lv_event_t* e) {
    SettingsView* self = static_cast<SettingsView*>(lv_event_get_user_data(e));
    SettingsModel::getInstance().clearHistory();
    if (self && self->m_labelHistoryStatus) {
        lv_label_set_text(self->m_labelHistoryStatus, "Seluruh riwayat perhitungan telah dibersihkan.");
    }
}

void SettingsView::openDeveloperUrlEventHandler(lv_event_t* e) {
    ShellExecuteA(NULL, "open", "https://alfandoxeon.github.io", NULL, NULL, SW_SHOWNORMAL);
}

lv_obj_t* SettingsView::create(lv_obj_t* parent) {
    m_container = lv_obj_create(parent);
    lv_obj_remove_style_all(m_container);
    lv_obj_set_size(m_container, lv_pct(100), lv_pct(100));
    lv_obj_set_flex_flow(m_container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(m_container, 10, 0);
    lv_obj_set_style_pad_row(m_container, 10, 0);
    lv_obj_set_scroll_dir(m_container, LV_DIR_VER);

    // 1. Theme Card
    lv_obj_t* cardTheme = lv_obj_create(m_container);
    lv_obj_add_style(cardTheme, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(cardTheme, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(cardTheme, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(cardTheme, 6, 0);

    lv_obj_t* lblT = lv_label_create(cardTheme);
    lv_label_set_text(lblT, "Tema & Tampilan Visual");
    lv_obj_set_style_text_color(lblT, ThemeManager::getInstance().getColorAccentHover(), 0);

    m_dropdownTheme = lv_dropdown_create(cardTheme);
    lv_dropdown_set_options(m_dropdownTheme, "Dark Red (Crimson Neon)\nDark Obsidian (Pitch Black)\nDark Wine (Burgundy)\nLight Red (Modern)");
    lv_dropdown_set_selected(m_dropdownTheme, static_cast<int>(SettingsModel::getInstance().getTheme()));
    lv_obj_set_size(m_dropdownTheme, lv_pct(100), 32);
    lv_obj_add_event_cb(m_dropdownTheme, themeEventHandler, LV_EVENT_VALUE_CHANGED, this);

    // 2. Calculation Preferences Card
    lv_obj_t* cardCalc = lv_obj_create(m_container);
    lv_obj_add_style(cardCalc, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(cardCalc, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(cardCalc, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(cardCalc, 6, 0);

    lv_obj_t* lblC = lv_label_create(cardCalc);
    lv_label_set_text(lblC, "Preferensi Matematika");
    lv_obj_set_style_text_color(lblC, ThemeManager::getInstance().getColorAccentHover(), 0);

    // Angle Unit
    lv_obj_t* rAngle = lv_obj_create(cardCalc); lv_obj_remove_style_all(rAngle); lv_obj_set_size(rAngle, lv_pct(100), 30); lv_obj_set_flex_flow(rAngle, LV_FLEX_FLOW_ROW);
    lv_obj_t* lA = lv_label_create(rAngle); lv_label_set_text(lA, "Unit Sudut: "); lv_obj_set_width(lA, 130);
    m_dropdownAngle = lv_dropdown_create(rAngle); lv_dropdown_set_options(m_dropdownAngle, "Degrees (Derajat)\nRadians (Radian)\nGradians (Gradian)");
    lv_dropdown_set_selected(m_dropdownAngle, static_cast<int>(SettingsModel::getInstance().getAngleUnit()));
    lv_obj_set_size(m_dropdownAngle, lv_pct(55), 28);
    lv_obj_add_event_cb(m_dropdownAngle, angleUnitEventHandler, LV_EVENT_VALUE_CHANGED, this);

    // Precision
    lv_obj_t* rPrec = lv_obj_create(cardCalc); lv_obj_remove_style_all(rPrec); lv_obj_set_size(rPrec, lv_pct(100), 30); lv_obj_set_flex_flow(rPrec, LV_FLEX_FLOW_ROW);
    lv_obj_t* lP = lv_label_create(rPrec); lv_label_set_text(lP, "Presisi Desimal: "); lv_obj_set_width(lP, 130);
    m_dropdownPrecision = lv_dropdown_create(rPrec); lv_dropdown_set_options(m_dropdownPrecision, "2 Digit\n4 Digit\n6 Digit\n8 Digit\n10 Digit");
    lv_dropdown_set_selected(m_dropdownPrecision, (SettingsModel::getInstance().getPrecision() / 2) - 1);
    lv_obj_set_size(m_dropdownPrecision, lv_pct(55), 28);
    lv_obj_add_event_cb(m_dropdownPrecision, precisionEventHandler, LV_EVENT_VALUE_CHANGED, this);

    // 3. About Developer Card (from https://alfandoxeon.github.io)
    lv_obj_t* cardDev = lv_obj_create(m_container);
    lv_obj_add_style(cardDev, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(cardDev, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(cardDev, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(cardDev, 6, 0);

    lv_obj_t* lblDevTitle = lv_label_create(cardDev);
    lv_label_set_text(lblDevTitle, "Profil Pengembang (About Developer)");
    lv_obj_set_style_text_color(lblDevTitle, ThemeManager::getInstance().getColorAccentHover(), 0);

    lv_obj_t* lblDevInfo = lv_label_create(cardDev);
    lv_label_set_text(lblDevInfo,
        "Nama: Grateo Alfando Atmojo (Tyo)\n"
        "Alias: AlfandoXeon\n"
        "Jurusan: Teknik Informatika (IT Network)\n"
        "Keahlian: C / C++, Python, JavaScript (Node.js), PHP, HTML & CSS\n"
        "Kontak: WA: 085764175824 | IG: @grteo_alfndd21"
    );
    lv_obj_set_style_text_font(lblDevInfo, &lv_font_montserrat_12, 0);

    lv_obj_t* btnDevUrl = lv_button_create(cardDev);
    lv_obj_add_style(btnDevUrl, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btnDevUrl, lv_pct(100), 32);
    lv_obj_add_event_cb(btnDevUrl, openDeveloperUrlEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lblBDev = lv_label_create(btnDevUrl);
    lv_label_set_text(lblBDev, "Kunjungi Portofolio Resmi (alfandoxeon.github.io)");
    lv_obj_set_style_text_font(lblBDev, &lv_font_montserrat_12, 0);
    lv_obj_center(lblBDev);

    // 4. About App Card
    lv_obj_t* cardAbout = lv_obj_create(m_container);
    lv_obj_add_style(cardAbout, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(cardAbout, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(cardAbout, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(cardAbout, 4, 0);

    lv_obj_t* lblAboutTitle = lv_label_create(cardAbout);
    lv_label_set_text(lblAboutTitle, "Tentang XeonCalc");
    lv_obj_set_style_text_color(lblAboutTitle, ThemeManager::getInstance().getColorAccentHover(), 0);

    lv_obj_t* lblDesc = lv_label_create(cardAbout);
    lv_label_set_text(lblDesc,
        "XeonCalc Pro Desktop v1.0.0\n"
        "Arsitektur: C++ OOP & MVC Engine\n"
        "GUI Framework: LVGL v9 Native Windows Driver\n"
        "Hak Cipta (C) 2026 AlfandoXeon. All rights reserved."
    );
    lv_obj_set_style_text_font(lblDesc, &lv_font_montserrat_12, 0);

    return m_container;
}
