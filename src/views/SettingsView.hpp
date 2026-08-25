#pragma once

#include "../../lvgl/lvgl.h"
#include "../models/SettingsModel.hpp"
#include <functional>

class SettingsView {
public:
    SettingsView();
    ~SettingsView() = default;

    lv_obj_t* create(lv_obj_t* parent);

    void setOnThemeChanged(std::function<void(AppTheme)> cb) { m_onThemeChanged = cb; }

private:
    static void themeEventHandler(lv_event_t* e);
    static void angleUnitEventHandler(lv_event_t* e);
    static void precisionEventHandler(lv_event_t* e);
    static void clearHistoryEventHandler(lv_event_t* e);
    static void openDeveloperUrlEventHandler(lv_event_t* e);

    lv_obj_t* m_container = nullptr;
    lv_obj_t* m_dropdownTheme = nullptr;
    lv_obj_t* m_dropdownAngle = nullptr;
    lv_obj_t* m_dropdownPrecision = nullptr;
    lv_obj_t* m_labelHistoryStatus = nullptr;

    std::function<void(AppTheme)> m_onThemeChanged;
};
