#include "SettingsModel.hpp"
#include <ctime>

SettingsModel::SettingsModel() {
    m_angleUnit = AngleUnit::Degrees;
    m_theme = AppTheme::DarkRed;
    m_precision = 6;
    m_useThousandsSeparator = false;
}

void SettingsModel::addHistoryItem(const std::string& expr, const std::string& res, const std::string& category) {
    CalculationHistoryItem item;
    item.expression = expr;
    item.result = res;
    item.category = category;

    std::time_t now = std::time(nullptr);
    char buf[64];
    std::strftime(buf, sizeof(buf), "%H:%M:%S", std::localtime(&now));
    item.timestamp = buf;

    m_history.insert(m_history.begin(), item);
    if (m_history.size() > m_maxHistoryItems) {
        m_history.pop_back();
    }
}

std::string SettingsModel::formatNumber(double val, int precision) const {
    if (std::isnan(val)) return "Error: NaN";
    if (std::isinf(val)) return val > 0 ? "Infinity" : "-Infinity";

    int prec = (precision >= 0) ? precision : m_precision;
    
    // Check if integer
    if (std::abs(val - std::round(val)) < 1e-12 && std::abs(val) < 1e12) {
        return std::to_string(static_cast<long long>(std::round(val)));
    }

    std::ostringstream ss;
    if (std::abs(val) > 1e12 || (std::abs(val) < 1e-6 && val != 0.0)) {
        ss << std::scientific << std::setprecision(prec) << val;
    } else {
        ss << std::fixed << std::setprecision(prec) << val;
        std::string s = ss.str();
        // Trim trailing zeroes after decimal point
        if (s.find('.') != std::string::npos) {
            s.erase(s.find_last_not_of('0') + 1, std::string::npos);
            if (s.back() == '.') s.pop_back();
        }
        return s;
    }
    return ss.str();
}

double SettingsModel::toRadians(double val) const {
    constexpr double PI = 3.14159265358979323846;
    switch (m_angleUnit) {
        case AngleUnit::Degrees:
            return val * (PI / 180.0);
        case AngleUnit::Radians:
            return val;
        case AngleUnit::Gradians:
            return val * (PI / 200.0);
    }
    return val;
}

double SettingsModel::fromRadians(double rad) const {
    constexpr double PI = 3.14159265358979323846;
    switch (m_angleUnit) {
        case AngleUnit::Degrees:
            return rad * (180.0 / PI);
        case AngleUnit::Radians:
            return rad;
        case AngleUnit::Gradians:
            return rad * (200.0 / PI);
    }
    return rad;
}
