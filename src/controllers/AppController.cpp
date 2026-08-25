#include "AppController.hpp"
#include <cmath>
#include <iostream>

AppController::AppController() {}

void AppController::init() {
    m_mainView.init();

    // Bind standard view button clicks
    m_mainView.getStandardView().setOnButtonClicked([this](const std::string& key) {
        this->handleStandardButtonClick(key);
    });

    // Bind scientific view button clicks
    m_mainView.getScientificView().setOnSciKeyClicked([this](const std::string& key) {
        this->handleSciButtonClick(key);
    });

    // Bind mode changed
    m_mainView.setOnModeChanged([this](CalcMode mode) {
        this->m_activeMode = mode;
    });

    // Bind history item restore
    m_mainView.setOnHistoryRestore([this](const std::string& res) {
        if (this->m_activeMode == CalcMode::Standard) {
            for (char c : res) {
                if (std::isdigit(c)) this->m_standardModel.inputDigit(c);
                else if (c == '.') this->m_standardModel.inputDot();
            }
            this->updateStandardDisplay();
        } else if (this->m_activeMode == CalcMode::Scientific) {
            this->m_sciDisplayVal = res;
            this->m_sciNewInput = true;
            this->updateSciDisplay();
        }
    });

    updateStandardDisplay();
    updateSciDisplay();
}

void AppController::handleStandardButtonClick(const std::string& key) {
    if (key.length() == 1 && std::isdigit(key[0])) {
        m_standardModel.inputDigit(key[0]);
    } else if (key == "." || key == ",") {
        m_standardModel.inputDot();
    } else if (key == "+" || key == "-" || key == "*" || key == "/" || key == "%") {
        m_standardModel.inputOperator(key);
    } else if (key == "=") {
        m_standardModel.inputEquals();
    } else if (key == "C") {
        m_standardModel.inputClear();
    } else if (key == "CE") {
        m_standardModel.inputClearEntry();
    } else if (key == "DEL" || key == "Backspace") {
        m_standardModel.inputBackspace();
    } else if (key == "+/-") {
        m_standardModel.inputNegate();
    } else if (key == "%") {
        m_standardModel.inputPercent();
    } else if (key == "x^2") {
        m_standardModel.inputSquare();
    } else if (key == "sqrt") {
        m_standardModel.inputSquareRoot();
    } else if (key == "1/x") {
        m_standardModel.inputReciprocal();
    } else if (key == "MC") {
        m_standardModel.memoryClear();
    } else if (key == "MR") {
        m_standardModel.memoryRecall();
    } else if (key == "M+") {
        m_standardModel.memoryAdd();
    } else if (key == "M-") {
        m_standardModel.memorySubtract();
    } else if (key == "MS") {
        m_standardModel.memoryStore();
    }

    updateStandardDisplay();
}

void AppController::updateStandardDisplay() {
    m_mainView.getStandardView().updateDisplay(
        m_standardModel.getExpression(),
        m_standardModel.getDisplayValue(),
        m_standardModel.hasMemory()
    );
}

void AppController::handleSciButtonClick(const std::string& key) {
    auto parseCur = [this]() -> double {
        try { return std::stod(m_sciDisplayVal); } catch (...) { return 0.0; }
    };

    if (key.length() == 1 && std::isdigit(key[0])) {
        if (m_sciNewInput || m_sciDisplayVal == "0") {
            m_sciDisplayVal = key;
            m_sciNewInput = false;
        } else {
            m_sciDisplayVal += key;
        }
    } else if (key == "." || key == ",") {
        if (m_sciNewInput) {
            m_sciDisplayVal = "0.";
            m_sciNewInput = false;
        } else if (m_sciDisplayVal.find('.') == std::string::npos) {
            m_sciDisplayVal += ".";
        }
    } else if (key == "pi") {
        m_sciDisplayVal = "3.141592653589793";
        m_sciNewInput = true;
    } else if (key == "e") {
        m_sciDisplayVal = "2.718281828459045";
        m_sciNewInput = true;
    } else if (key == "C") {
        m_sciDisplayVal = "0";
        m_sciExpression.clear();
        m_sciNewInput = true;
    } else if (key == "DEL" || key == "Backspace") {
        if (m_sciDisplayVal.length() > 1) {
            m_sciDisplayVal.pop_back();
        } else {
            m_sciDisplayVal = "0";
            m_sciNewInput = true;
        }
    } else if (key == "+/-") {
        if (m_sciDisplayVal.front() == '-') m_sciDisplayVal.erase(0, 1);
        else if (m_sciDisplayVal != "0") m_sciDisplayVal = "-" + m_sciDisplayVal;
    } else if (key == "sin") {
        double v = parseCur();
        m_sciExpression = "sin(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcSin(v));
        m_sciNewInput = true;
    } else if (key == "cos") {
        double v = parseCur();
        m_sciExpression = "cos(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcCos(v));
        m_sciNewInput = true;
    } else if (key == "tan") {
        double v = parseCur();
        m_sciExpression = "tan(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcTan(v));
        m_sciNewInput = true;
    } else if (key == "asin") {
        double v = parseCur();
        m_sciExpression = "asin(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcAsin(v));
        m_sciNewInput = true;
    } else if (key == "acos") {
        double v = parseCur();
        m_sciExpression = "acos(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcAcos(v));
        m_sciNewInput = true;
    } else if (key == "atan") {
        double v = parseCur();
        m_sciExpression = "atan(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcAtan(v));
        m_sciNewInput = true;
    } else if (key == "sinh") {
        double v = parseCur();
        m_sciExpression = "sinh(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcSinh(v));
        m_sciNewInput = true;
    } else if (key == "cosh") {
        double v = parseCur();
        m_sciExpression = "cosh(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcCosh(v));
        m_sciNewInput = true;
    } else if (key == "tanh") {
        double v = parseCur();
        m_sciExpression = "tanh(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcTanh(v));
        m_sciNewInput = true;
    } else if (key == "ln") {
        double v = parseCur();
        m_sciExpression = "ln(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcLn(v));
        m_sciNewInput = true;
    } else if (key == "log") {
        double v = parseCur();
        m_sciExpression = "log(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcLog10(v));
        m_sciNewInput = true;
    } else if (key == "e^x") {
        double v = parseCur();
        m_sciExpression = "e^(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcExp(v));
        m_sciNewInput = true;
    } else if (key == "10^x") {
        double v = parseCur();
        m_sciExpression = "10^(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcPower10(v));
        m_sciNewInput = true;
    } else if (key == "n!") {
        double v = parseCur();
        m_sciExpression = "fact(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcFactorial(v));
        m_sciNewInput = true;
    } else if (key == "sqrt") {
        double v = parseCur();
        m_sciExpression = "sqrt(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcSqrt(v));
        m_sciNewInput = true;
    } else if (key == "cbrt") {
        double v = parseCur();
        m_sciExpression = "cbrt(" + m_sciDisplayVal + ")";
        m_sciDisplayVal = SettingsModel::getInstance().formatNumber(ScientificModel::calcCbrt(v));
        m_sciNewInput = true;
    } else if (key == "+" || key == "-" || key == "*" || key == "/" || key == "x^y" || key == "GCD" || key == "LCM") {
        std::string op = (key == "x^y") ? "^" : key;
        m_sciExpression = m_sciDisplayVal + " " + op;
        m_sciNewInput = true;
    } else if (key == "=") {
        if (!m_sciExpression.empty()) {
            std::string full = m_sciExpression + " " + m_sciDisplayVal;
            double res = 0.0;
            std::string err;
            if (StandardCalcModel::evaluateExpression(full, res, err)) {
                SettingsModel::getInstance().addHistoryItem(full, SettingsModel::getInstance().formatNumber(res), "Ilmiah");
                m_sciExpression = full + " =";
                m_sciDisplayVal = SettingsModel::getInstance().formatNumber(res);
            } else {
                m_sciDisplayVal = "Error: " + err;
            }
            m_sciNewInput = true;
        }
    }

    updateSciDisplay();
}

void AppController::updateSciDisplay() {
    m_mainView.getScientificView().updateSciDisplay(m_sciExpression, m_sciDisplayVal);
}

void AppController::handleKeyPress(uint32_t key, bool isCtrl, bool isShift) {
    if (isCtrl) {
        if (key == 'h' || key == 'H') {
            m_mainView.showHistoryModal();
            return;
        }
        if (key == 'm' || key == 'M') {
            m_mainView.toggleSidebar();
            return;
        }
        if (key >= '1' && key <= '7') {
            int modeIdx = key - '1';
            m_mainView.switchMode(static_cast<CalcMode>(modeIdx));
            return;
        }
    }

    // Direct numerical and operator typing
    if (m_activeMode == CalcMode::Standard) {
        if (key >= '0' && key <= '9') {
            handleStandardButtonClick(std::string(1, static_cast<char>(key)));
        } else if (key == '+' || key == '-' || key == '*' || key == '/' || key == '%') {
            handleStandardButtonClick(std::string(1, static_cast<char>(key)));
        } else if (key == '.' || key == ',') {
            handleStandardButtonClick(".");
        } else if (key == '=' || key == '\r' || key == '\n' || key == 13) {
            handleStandardButtonClick("=");
        } else if (key == 8 || key == 127) { // Backspace
            handleStandardButtonClick("DEL");
        } else if (key == 27 || key == 'c' || key == 'C') { // Escape / Clear
            handleStandardButtonClick("C");
        }
    } else if (m_activeMode == CalcMode::Scientific) {
        if (key >= '0' && key <= '9') {
            handleSciButtonClick(std::string(1, static_cast<char>(key)));
        } else if (key == '+' || key == '-' || key == '*' || key == '/' || key == '^' || key == '%') {
            handleSciButtonClick(std::string(1, static_cast<char>(key)));
        } else if (key == '.' || key == ',') {
            handleSciButtonClick(".");
        } else if (key == '=' || key == '\r' || key == '\n' || key == 13) {
            handleSciButtonClick("=");
        } else if (key == 8 || key == 127) {
            handleSciButtonClick("DEL");
        } else if (key == 27 || key == 'c' || key == 'C') {
            handleSciButtonClick("C");
        }
    }
}
