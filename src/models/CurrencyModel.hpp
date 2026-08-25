#pragma once

#include <string>
#include <vector>
#include <map>

struct CurrencyInfo {
    std::string code;
    std::string name;
    std::string symbol;
    double rateToUSD = 1.0; // 1 USD = rateToUSD unit
};

class CurrencyModel {
public:
    static CurrencyModel& getInstance() {
        static CurrencyModel instance;
        return instance;
    }

    const std::vector<CurrencyInfo>& getSupportedCurrencies() const { return m_currencies; }
    const std::vector<std::string>& getCurrencyCodes() const { return m_currencyCodes; }

    bool getCurrency(const std::string& code, CurrencyInfo& outInfo) const;
    double convert(double amount, const std::string& fromCode, const std::string& toCode) const;

    // Online rate update
    bool fetchLiveRates(std::string& outMessage);
    bool isOnline() const { return m_isOnline; }
    std::string getLastUpdatedTime() const { return m_lastUpdated; }

private:
    CurrencyModel();
    ~CurrencyModel() = default;
    CurrencyModel(const CurrencyModel&) = delete;
    CurrencyModel& operator=(const CurrencyModel&) = delete;

    void initializeDefaultRates();
    bool parseRatesJson(const std::string& json);

    std::vector<CurrencyInfo> m_currencies;
    std::vector<std::string> m_currencyCodes;
    std::map<std::string, double> m_ratesMap;
    bool m_isOnline = false;
    std::string m_lastUpdated = "Default Cache";
};
