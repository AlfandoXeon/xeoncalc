#pragma once

#include "../../lvgl/lvgl.h"
#include "StandardView.hpp"
#include "ScientificView.hpp"
#include "ChemistryView.hpp"
#include "PhysicsView.hpp"
#include "GeographyView.hpp"
#include "CurrencyView.hpp"
#include "SettingsView.hpp"
#include <functional>
#include <vector>

enum class CalcMode {
    Standard,
    Scientific,
    Chemistry,
    Physics,
    Geography,
    Currency,
    Settings
};

class MainView {
public:
    MainView();
    ~MainView() = default;

    void init();
    void switchMode(CalcMode mode);

    StandardView& getStandardView() { return m_standardView; }
    ScientificView& getScientificView() { return m_scientificView; }
    ChemistryView& getChemistryView() { return m_chemistryView; }
    PhysicsView& getPhysicsView() { return m_physicsView; }
    GeographyView& getGeographyView() { return m_geographyView; }
    CurrencyView& getCurrencyView() { return m_currencyView; }
    SettingsView& getSettingsView() { return m_settingsView; }

    void setOnModeChanged(std::function<void(CalcMode)> cb) { m_onModeChanged = cb; }
    void setOnHistoryRestore(std::function<void(const std::string&)> cb) { m_onHistoryRestore = cb; }

    void toggleSidebar();
    void showHistoryModal();
    void hideHistoryModal();

private:
    void createHeader();
    void createSidebar();
    void createContentArea();
    void createHistoryModalOverlay();

    static void menuToggleEventHandler(lv_event_t* e);
    static void sidebarNavEventHandler(lv_event_t* e);
    static void historyToggleEventHandler(lv_event_t* e);
    static void historyCloseEventHandler(lv_event_t* e);
    static void historyClearEventHandler(lv_event_t* e);
    static void historyItemClickEventHandler(lv_event_t* e);

    lv_obj_t* m_root = nullptr;
    lv_obj_t* m_header = nullptr;
    lv_obj_t* m_labelTitle = nullptr;
    lv_obj_t* m_labelMode = nullptr;
    lv_obj_t* m_body = nullptr;
    lv_obj_t* m_sidebar = nullptr;
    lv_obj_t* m_contentArea = nullptr;

    // Dedicated History Modal
    lv_obj_t* m_historyOverlay = nullptr;
    lv_obj_t* m_historyListContainer = nullptr;

    bool m_sidebarOpen = false;
    CalcMode m_currentMode = CalcMode::Standard;

    std::vector<lv_obj_t*> m_sidebarButtons;

    // Subviews
    StandardView m_standardView;
    ScientificView m_scientificView;
    ChemistryView m_chemistryView;
    PhysicsView m_physicsView;
    GeographyView m_geographyView;
    CurrencyView m_currencyView;
    SettingsView m_settingsView;

    lv_obj_t* m_viewObjects[7] = {nullptr};

    std::function<void(CalcMode)> m_onModeChanged;
    std::function<void(const std::string&)> m_onHistoryRestore;
};
