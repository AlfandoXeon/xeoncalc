#include "MainView.hpp"
#include "ThemeManager.hpp"
#include "../models/SettingsModel.hpp"
#include <iostream>

MainView::MainView() {}

void MainView::menuToggleEventHandler(lv_event_t* e) {
    MainView* self = static_cast<MainView*>(lv_event_get_user_data(e));
    if (self) self->toggleSidebar();
}

void MainView::sidebarNavEventHandler(lv_event_t* e) {
    lv_obj_t* btn = lv_event_get_target_obj(e);
    MainView* self = static_cast<MainView*>(lv_event_get_user_data(e));
    if (!self || !btn) return;

    intptr_t modeIdx = reinterpret_cast<intptr_t>(lv_obj_get_user_data(btn));
    self->switchMode(static_cast<CalcMode>(modeIdx));

    // Auto-close sidebar on compact width
    if (self->m_sidebarOpen) {
        self->toggleSidebar();
    }
}

void MainView::historyToggleEventHandler(lv_event_t* e) {
    MainView* self = static_cast<MainView*>(lv_event_get_user_data(e));
    if (self) self->showHistoryModal();
}

void MainView::historyCloseEventHandler(lv_event_t* e) {
    MainView* self = static_cast<MainView*>(lv_event_get_user_data(e));
    if (self) self->hideHistoryModal();
}

void MainView::historyClearEventHandler(lv_event_t* e) {
    MainView* self = static_cast<MainView*>(lv_event_get_user_data(e));
    SettingsModel::getInstance().clearHistory();
    if (self) {
        self->showHistoryModal(); // Refresh modal content
    }
}

void MainView::historyItemClickEventHandler(lv_event_t* e) {
    lv_obj_t* btn = lv_event_get_target_obj(e);
    MainView* self = static_cast<MainView*>(lv_event_get_user_data(e));
    if (!self || !btn) return;

    const char* resStr = (const char*)lv_obj_get_user_data(btn);
    if (resStr && self->m_onHistoryRestore) {
        self->m_onHistoryRestore(std::string(resStr));
        self->hideHistoryModal();
    }
}

void MainView::init() {
    ThemeManager::getInstance().init();

    m_root = lv_screen_active();
    lv_obj_remove_style_all(m_root);
    lv_obj_set_size(m_root, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(m_root, ThemeManager::getInstance().getColorBg(), 0);
    lv_obj_set_style_bg_opa(m_root, LV_OPA_COVER, 0);
    lv_obj_set_flex_flow(m_root, LV_FLEX_FLOW_COLUMN);

    createHeader();

    // Body container: Holds sidebar + content area
    m_body = lv_obj_create(m_root);
    lv_obj_remove_style_all(m_body);
    lv_obj_set_size(m_body, lv_pct(100), lv_pct(100));
    lv_obj_set_flex_grow(m_body, 1);
    lv_obj_set_flex_flow(m_body, LV_FLEX_FLOW_ROW);

    createSidebar();
    createContentArea();
    createHistoryModalOverlay();

    switchMode(CalcMode::Standard);
}

void MainView::createHeader() {
    m_header = lv_obj_create(m_root);
    lv_obj_remove_style_all(m_header);
    lv_obj_set_size(m_header, lv_pct(100), 44);
    lv_obj_set_style_bg_color(m_header, ThemeManager::getInstance().getColorSurface(), 0);
    lv_obj_set_style_bg_opa(m_header, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(m_header, ThemeManager::getInstance().getColorBorder(), 0);
    lv_obj_set_style_border_width(m_header, 1, 0);
    lv_obj_set_style_pad_hor(m_header, 8, 0);
    lv_obj_set_flex_flow(m_header, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(m_header, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    // Left container: Menu Toggle + Title + Mode Subtitle
    lv_obj_t* leftBox = lv_obj_create(m_header);
    lv_obj_remove_style_all(leftBox);
    lv_obj_set_size(leftBox, LV_SIZE_CONTENT, lv_pct(100));
    lv_obj_set_flex_flow(leftBox, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(leftBox, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(leftBox, 8, 0);

    // Hamburger button
    lv_obj_t* btnMenu = lv_button_create(leftBox);
    lv_obj_remove_style_all(btnMenu);
    lv_obj_set_size(btnMenu, 32, 32);
    lv_obj_set_style_radius(btnMenu, 4, 0);
    lv_obj_add_event_cb(btnMenu, menuToggleEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lblMenu = lv_label_create(btnMenu);
    lv_label_set_text(lblMenu, LV_SYMBOL_LIST);
    lv_obj_set_style_text_color(lblMenu, ThemeManager::getInstance().getColorAccentHover(), 0);
    lv_obj_center(lblMenu);

    // App Brand Title
    m_labelTitle = lv_label_create(leftBox);
    lv_label_set_text(m_labelTitle, "XeonCalc");
    lv_obj_set_style_text_font(m_labelTitle, &lv_font_montserrat_18, 0);
    lv_obj_set_style_text_color(m_labelTitle, ThemeManager::getInstance().getColorAccentHover(), 0);

    lv_obj_t* lblSep = lv_label_create(leftBox);
    lv_label_set_text(lblSep, "|");
    lv_obj_set_style_text_color(lblSep, ThemeManager::getInstance().getColorBorder(), 0);

    m_labelMode = lv_label_create(leftBox);
    lv_label_set_text(m_labelMode, "Standar");
    lv_obj_set_style_text_font(m_labelMode, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(m_labelMode, ThemeManager::getInstance().getColorText(), 0);

    // Right container: History Button
    lv_obj_t* rightBox = lv_obj_create(m_header);
    lv_obj_remove_style_all(rightBox);
    lv_obj_set_size(rightBox, LV_SIZE_CONTENT, lv_pct(100));
    lv_obj_set_flex_flow(rightBox, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(rightBox, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(rightBox, 4, 0);

    // History button
    lv_obj_t* btnHist = lv_button_create(rightBox);
    lv_obj_remove_style_all(btnHist);
    lv_obj_set_size(btnHist, 32, 32);
    lv_obj_set_style_radius(btnHist, 4, 0);
    lv_obj_add_event_cb(btnHist, historyToggleEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lblH = lv_label_create(btnHist);
    lv_label_set_text(lblH, LV_SYMBOL_REFRESH);
    lv_obj_set_style_text_color(lblH, ThemeManager::getInstance().getColorAccentHover(), 0);
    lv_obj_center(lblH);
}

void MainView::createSidebar() {
    m_sidebar = lv_obj_create(m_body);
    lv_obj_remove_style_all(m_sidebar);
    lv_obj_set_size(m_sidebar, 175, lv_pct(100));
    lv_obj_set_style_bg_color(m_sidebar, ThemeManager::getInstance().getColorSurface(), 0);
    lv_obj_set_style_bg_opa(m_sidebar, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(m_sidebar, ThemeManager::getInstance().getColorBorder(), 0);
    lv_obj_set_style_border_width(m_sidebar, 1, 0);
    lv_obj_set_style_pad_all(m_sidebar, 6, 0);
    lv_obj_set_style_pad_row(m_sidebar, 4, 0);
    lv_obj_set_flex_flow(m_sidebar, LV_FLEX_FLOW_COLUMN);

    // Hidden by default in compact mode
    lv_obj_add_flag(m_sidebar, LV_OBJ_FLAG_HIDDEN);

    struct NavItem {
        const char* icon;
        const char* label;
        CalcMode mode;
    };

    const std::vector<NavItem> navItems = {
        {LV_SYMBOL_KEYBOARD, "  1. Standar", CalcMode::Standard},
        {LV_SYMBOL_IMAGE,    "  2. Ilmiah", CalcMode::Scientific},
        {LV_SYMBOL_CHARGE,   "  3. Kimia", CalcMode::Chemistry},
        {LV_SYMBOL_SETTINGS, "  4. Fisika", CalcMode::Physics},
        {LV_SYMBOL_GPS,      "  5. Geografi", CalcMode::Geography},
        {LV_SYMBOL_CALL,     "  6. Mata Uang", CalcMode::Currency},
        {LV_SYMBOL_SETTINGS, "  7. Pengaturan", CalcMode::Settings}
    };

    m_sidebarButtons.clear();
    for (const auto& item : navItems) {
        lv_obj_t* btn = lv_button_create(m_sidebar);
        lv_obj_add_style(btn, ThemeManager::getInstance().getSidebarBtnStyle(), 0);
        lv_obj_set_size(btn, lv_pct(100), 36);
        lv_obj_set_user_data(btn, reinterpret_cast<void*>(static_cast<intptr_t>(item.mode)));
        lv_obj_add_event_cb(btn, sidebarNavEventHandler, LV_EVENT_CLICKED, this);

        lv_obj_t* l = lv_label_create(btn);
        std::string fullText = std::string(item.icon) + item.label;
        lv_label_set_text(l, fullText.c_str());
        lv_obj_center(l);

        m_sidebarButtons.push_back(btn);
    }
}

void MainView::createContentArea() {
    m_contentArea = lv_obj_create(m_body);
    lv_obj_remove_style_all(m_contentArea);
    lv_obj_set_size(m_contentArea, lv_pct(100), lv_pct(100));
    lv_obj_set_flex_grow(m_contentArea, 1);

    m_viewObjects[0] = m_standardView.create(m_contentArea);
    m_viewObjects[1] = m_scientificView.create(m_contentArea);
    m_viewObjects[2] = m_chemistryView.create(m_contentArea);
    m_viewObjects[3] = m_physicsView.create(m_contentArea);
    m_viewObjects[4] = m_geographyView.create(m_contentArea);
    m_viewObjects[5] = m_currencyView.create(m_contentArea);
    m_viewObjects[6] = m_settingsView.create(m_contentArea);
}

void MainView::createHistoryModalOverlay() {
    // 1. Full Screen Backdrop Overlay
    m_historyOverlay = lv_obj_create(m_root);
    lv_obj_remove_style_all(m_historyOverlay);
    lv_obj_set_size(m_historyOverlay, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(m_historyOverlay, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(m_historyOverlay, LV_OPA_70, 0);
    lv_obj_set_flex_flow(m_historyOverlay, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(m_historyOverlay, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_add_flag(m_historyOverlay, LV_OBJ_FLAG_HIDDEN);

    // 2. Centered Modal Card
    lv_obj_t* dialog = lv_obj_create(m_historyOverlay);
    lv_obj_add_style(dialog, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(dialog, lv_pct(88), lv_pct(80));
    lv_obj_set_style_max_width(dialog, 420, 0);
    lv_obj_set_style_max_height(dialog, 520, 0);
    lv_obj_set_flex_flow(dialog, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(dialog, 10, 0);
    lv_obj_set_style_pad_row(dialog, 8, 0);
    lv_obj_set_style_border_color(dialog, ThemeManager::getInstance().getColorAccentHover(), 0);
    lv_obj_set_style_border_width(dialog, 2, 0);

    // Dialog Header
    lv_obj_t* dHeader = lv_obj_create(dialog);
    lv_obj_remove_style_all(dHeader);
    lv_obj_set_size(dHeader, lv_pct(100), 32);
    lv_obj_set_flex_flow(dHeader, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(dHeader, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t* dTitle = lv_label_create(dHeader);
    lv_label_set_text(dTitle, "Riwayat Perhitungan");
    lv_obj_set_style_text_color(dTitle, ThemeManager::getInstance().getColorAccentHover(), 0);
    lv_obj_set_style_text_font(dTitle, &lv_font_montserrat_16, 0);

    lv_obj_t* btnClose = lv_button_create(dHeader);
    lv_obj_remove_style_all(btnClose);
    lv_obj_set_size(btnClose, 28, 28);
    lv_obj_set_style_radius(btnClose, 4, 0);
    lv_obj_add_event_cb(btnClose, historyCloseEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lblC = lv_label_create(btnClose);
    lv_label_set_text(lblC, LV_SYMBOL_CLOSE);
    lv_obj_set_style_text_color(lblC, lv_color_hex(0xFF4D6D), 0);
    lv_obj_center(lblC);

    // Scrollable List Container
    m_historyListContainer = lv_obj_create(dialog);
    lv_obj_remove_style_all(m_historyListContainer);
    lv_obj_set_size(m_historyListContainer, lv_pct(100), lv_pct(100));
    lv_obj_set_flex_grow(m_historyListContainer, 1);
    lv_obj_set_flex_flow(m_historyListContainer, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(m_historyListContainer, 6, 0);
    lv_obj_set_scroll_dir(m_historyListContainer, LV_DIR_VER);

    // Footer Buttons
    lv_obj_t* dFooter = lv_obj_create(dialog);
    lv_obj_remove_style_all(dFooter);
    lv_obj_set_size(dFooter, lv_pct(100), 34);
    lv_obj_set_flex_flow(dFooter, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(dFooter, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t* btnClear = lv_button_create(dFooter);
    lv_obj_add_style(btnClear, ThemeManager::getInstance().getBtnOpStyle(), 0);
    lv_obj_set_size(btnClear, lv_pct(48), 32);
    lv_obj_add_event_cb(btnClear, historyClearEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lblBC = lv_label_create(btnClear);
    lv_label_set_text(lblBC, "Bersihkan");
    lv_obj_center(lblBC);

    lv_obj_t* btnDone = lv_button_create(dFooter);
    lv_obj_add_style(btnDone, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btnDone, lv_pct(48), 32);
    lv_obj_add_event_cb(btnDone, historyCloseEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lblBD = lv_label_create(btnDone);
    lv_label_set_text(lblBD, "Tutup");
    lv_obj_center(lblBD);
}

void MainView::toggleSidebar() {
    m_sidebarOpen = !m_sidebarOpen;
    if (m_sidebarOpen) {
        lv_obj_remove_flag(m_sidebar, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_add_flag(m_sidebar, LV_OBJ_FLAG_HIDDEN);
    }
}

void MainView::switchMode(CalcMode mode) {
    m_currentMode = mode;
    int idx = static_cast<int>(mode);

    for (int i = 0; i < 7; ++i) {
        if (m_viewObjects[i]) {
            if (i == idx) {
                lv_obj_remove_flag(m_viewObjects[i], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_add_flag(m_viewObjects[i], LV_OBJ_FLAG_HIDDEN);
            }
        }
        if (i < static_cast<int>(m_sidebarButtons.size())) {
            if (i == idx) {
                lv_obj_remove_style(m_sidebarButtons[i], ThemeManager::getInstance().getSidebarBtnStyle(), 0);
                lv_obj_add_style(m_sidebarButtons[i], ThemeManager::getInstance().getSidebarBtnActiveStyle(), 0);
            } else {
                lv_obj_remove_style(m_sidebarButtons[i], ThemeManager::getInstance().getSidebarBtnActiveStyle(), 0);
                lv_obj_add_style(m_sidebarButtons[i], ThemeManager::getInstance().getSidebarBtnStyle(), 0);
            }
        }
    }

    const char* modeNames[] = {
        "Kalkulator Standar",
        "Kalkulator Ilmiah & Matriks",
        "Kalkulator Kimia",
        "Kalkulator Fisika",
        "Kalkulator Geografi",
        "Konversi Mata Uang",
        "Pengaturan Aplikasi"
    };

    if (m_labelMode && idx >= 0 && idx < 7) {
        lv_label_set_text(m_labelMode, modeNames[idx]);
    }

    if (m_onModeChanged) {
        m_onModeChanged(mode);
    }
}

void MainView::showHistoryModal() {
    if (!m_historyOverlay || !m_historyListContainer) return;

    lv_obj_clean(m_historyListContainer);
    const auto& history = SettingsModel::getInstance().getHistory();

    if (history.empty()) {
        lv_obj_t* lEmpty = lv_label_create(m_historyListContainer);
        lv_label_set_text(lEmpty, "Belum ada riwayat kalkulasi tersimpan.\nLakukan perhitungan untuk mulai mencatat riwayat.");
        lv_obj_set_style_text_color(lEmpty, ThemeManager::getInstance().getColorTextMuted(), 0);
        lv_obj_set_style_text_font(lEmpty, &lv_font_montserrat_12, 0);
        lv_obj_set_style_text_align(lEmpty, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_width(lEmpty, lv_pct(100));
        lv_obj_set_style_pad_top(lEmpty, 40, 0);
    } else {
        for (const auto& item : history) {
            lv_obj_t* itemCard = lv_obj_create(m_historyListContainer);
            lv_obj_add_style(itemCard, ThemeManager::getInstance().getCardStyle(), 0);
            lv_obj_set_size(itemCard, lv_pct(100), LV_SIZE_CONTENT);
            lv_obj_set_flex_flow(itemCard, LV_FLEX_FLOW_COLUMN);
            lv_obj_set_style_pad_all(itemCard, 6, 0);

            // Expression & Meta
            lv_obj_t* lExpr = lv_label_create(itemCard);
            std::string metaStr = item.expression + " (" + item.timestamp + " • " + item.category + ")";
            lv_label_set_text(lExpr, metaStr.c_str());
            lv_obj_set_style_text_color(lExpr, ThemeManager::getInstance().getColorTextMuted(), 0);
            lv_obj_set_style_text_font(lExpr, &lv_font_montserrat_12, 0);

            // Result + Action
            lv_obj_t* rRes = lv_obj_create(itemCard);
            lv_obj_remove_style_all(rRes);
            lv_obj_set_size(rRes, lv_pct(100), 28);
            lv_obj_set_flex_flow(rRes, LV_FLEX_FLOW_ROW);
            lv_obj_set_flex_align(rRes, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

            lv_obj_t* lRes = lv_label_create(rRes);
            std::string resStr = "= " + item.result;
            lv_label_set_text(lRes, resStr.c_str());
            lv_obj_set_style_text_color(lRes, ThemeManager::getInstance().getColorAccentHover(), 0);
            lv_obj_set_style_text_font(lRes, &lv_font_montserrat_16, 0);

            lv_obj_t* btnUse = lv_button_create(rRes);
            lv_obj_add_style(btnUse, ThemeManager::getInstance().getBtnOpStyle(), 0);
            lv_obj_set_size(btnUse, 68, 24);
            lv_obj_set_user_data(btnUse, (void*)item.result.c_str());
            lv_obj_add_event_cb(btnUse, historyItemClickEventHandler, LV_EVENT_CLICKED, this);
            lv_obj_t* lblU = lv_label_create(btnUse);
            lv_label_set_text(lblU, "Gunakan");
            lv_obj_set_style_text_font(lblU, &lv_font_montserrat_10, 0);
            lv_obj_center(lblU);
        }
    }

    lv_obj_remove_flag(m_historyOverlay, LV_OBJ_FLAG_HIDDEN);
}

void MainView::hideHistoryModal() {
    if (m_historyOverlay) {
        lv_obj_add_flag(m_historyOverlay, LV_OBJ_FLAG_HIDDEN);
    }
}
