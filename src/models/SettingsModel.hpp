#pragma once

#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cmath>

enum class AngleUnit {
    Degrees,
    Radians,
    Gradians
};

enum class AppTheme {
    DarkRed,       // Signature Crimson Neon on Charcoal
    DarkObsidian,  // Pitch Black with Ruby Red
    DarkWine,      // Deep Burgundy & Rose Red
    LightRed       // Modern Light with Crimson Accents
};

struct CalculationHistoryItem {
    std::string expression;
    std::string result;
    std::string timestamp;
    std::string category;
};

class SettingsModel {
public:
    static SettingsModel& getInstance() {
        static SettingsModel instance;
        return instance;
    }

    // Getters
    AngleUnit getAngleUnit() const { return m_angleUnit; }
    AppTheme getTheme() const { return m_theme; }
    int getPrecision() const { return m_precision; }
    bool isThousandsSeparatorEnabled() const { return m_useThousandsSeparator; }
    const std::vector<CalculationHistoryItem>& getHistory() const { return m_history; }

    // Setters
    void setAngleUnit(AngleUnit unit) { m_angleUnit = unit; }
    void setTheme(AppTheme theme) { m_theme = theme; }
    void setPrecision(int precision) { m_precision = precision < 0 ? 0 : (precision > 12 ? 12 : precision); }
    void setThousandsSeparator(bool enabled) { m_useThousandsSeparator = enabled; }

    // History management
    void addHistoryItem(const std::string& expr, const std::string& res, const std::string& category = "Standar");
    void clearHistory() { m_history.clear(); }

    // Number formatting helper
    std::string formatNumber(double val, int precision = -1) const;

    // Angle conversion helpers
    double toRadians(double val) const;
    double fromRadians(double rad) const;

private:
    SettingsModel();
    ~SettingsModel() = default;
    SettingsModel(const SettingsModel&) = delete;
    SettingsModel& operator=(const SettingsModel&) = delete;

    AngleUnit m_angleUnit = AngleUnit::Degrees;
    AppTheme m_theme = AppTheme::DarkRed;
    int m_precision = 6;
    bool m_useThousandsSeparator = true;
    size_t m_maxHistoryItems = 50;
    std::vector<CalculationHistoryItem> m_history;
};
