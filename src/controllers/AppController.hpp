#pragma once

#include "../models/StandardCalcModel.hpp"
#include "../models/ScientificModel.hpp"
#include "../models/ChemistryModel.hpp"
#include "../models/PhysicsModel.hpp"
#include "../models/GeographyModel.hpp"
#include "../models/CurrencyModel.hpp"
#include "../models/SettingsModel.hpp"
#include "../views/MainView.hpp"

class AppController {
public:
    static AppController& getInstance() {
        static AppController instance;
        return instance;
    }

    void init();
    void handleStandardButtonClick(const std::string& key);
    void handleSciButtonClick(const std::string& key);
    void handleKeyPress(uint32_t key, bool isCtrl = false, bool isShift = false);

private:
    AppController();
    ~AppController() = default;
    AppController(const AppController&) = delete;
    AppController& operator=(const AppController&) = delete;

    void updateStandardDisplay();
    void updateSciDisplay();

    StandardCalcModel m_standardModel;
    MainView m_mainView;

    // Scientific Calculator input buffer
    std::string m_sciExpression;
    std::string m_sciDisplayVal = "0";
    bool m_sciNewInput = true;
    CalcMode m_activeMode = CalcMode::Standard;
};
