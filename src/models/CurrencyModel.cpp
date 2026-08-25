#include "CurrencyModel.hpp"
#include "SettingsModel.hpp"
#include <windows.h>
#include <wininet.h>
#include <ctime>
#include <sstream>
#include <iostream>
#include <algorithm>

CurrencyModel::CurrencyModel() {
    initializeDefaultRates();
}

void CurrencyModel::initializeDefaultRates() {
    m_currencies = {
        {"IDR", "Rupiah Indonesia", "Rp", 16250.0},
        {"USD", "Dolar Amerika Serikat", "$", 1.0},
        {"EUR", "Euro Uni Eropa", "€", 0.925},
        {"GBP", "Pound Inggris", "£", 0.790},
        {"JPY", "Yen Jepang", "¥", 155.20},
        {"SGD", "Dolar Singapura", "S$", 1.345},
        {"AUD", "Dolar Australia", "A$", 1.520},
        {"MYR", "Ringgit Malaysia", "RM", 4.710},
        {"CNY", "Yuan Tiongkok", "¥", 7.240},
        {"SAR", "Riyal Arab Saudi", "﷼", 3.750},
        {"CAD", "Dolar Kanada", "C$", 1.370},
        {"CHF", "Franc Swiss", "CHF", 0.910},
        {"HKD", "Dolar Hong Kong", "HK$", 7.820},
        {"KRW", "Won Korea Selatan", "₩", 1375.0},
        {"THB", "Baht Thailand", "฿", 36.80},
        {"INR", "Rupee India", "₹", 83.45},
        {"AED", "Dirham Uni Emirat Arab", "د.إ", 3.673}
    };

    m_currencyCodes.clear();
    m_ratesMap.clear();
    for (const auto& c : m_currencies) {
        m_currencyCodes.push_back(c.code);
        m_ratesMap[c.code] = c.rateToUSD;
    }
}

bool CurrencyModel::getCurrency(const std::string& code, CurrencyInfo& outInfo) const {
    for (const auto& c : m_currencies) {
        if (c.code == code) {
            outInfo = c;
            return true;
        }
    }
    return false;
}

double CurrencyModel::convert(double amount, const std::string& fromCode, const std::string& toCode) const {
    auto itFrom = m_ratesMap.find(fromCode);
    auto itTo = m_ratesMap.find(toCode);

    if (itFrom == m_ratesMap.end() || itTo == m_ratesMap.end()) {
        return 0.0;
    }

    double rateFrom = itFrom->second;
    double rateTo = itTo->second;

    if (rateFrom <= 0.0) return 0.0;

    // Convert to USD base first, then to target currency
    double usdAmount = amount / rateFrom;
    return usdAmount * rateTo;
}

bool CurrencyModel::parseRatesJson(const std::string& json) {
    bool foundAny = false;
    for (auto& c : m_currencies) {
        std::string searchKey = "\"" + c.code + "\":";
        size_t pos = json.find(searchKey);
        if (pos != std::string::npos) {
            size_t start = pos + searchKey.length();
            while (start < json.length() && (json[start] == ' ' || json[start] == ':')) start++;
            size_t end = start;
            while (end < json.length() && (std::isdigit(json[end]) || json[end] == '.' || json[end] == 'e' || json[end] == 'E' || json[end] == '-')) end++;
            std::string numStr = json.substr(start, end - start);
            try {
                double rate = std::stod(numStr);
                if (rate > 0.0) {
                    c.rateToUSD = rate;
                    m_ratesMap[c.code] = rate;
                    foundAny = true;
                }
            } catch (...) {}
        }
    }
    return foundAny;
}

bool CurrencyModel::fetchLiveRates(std::string& outMessage) {
    HINTERNET hInternet = InternetOpenA("XeonCalcApp/1.0", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
    if (!hInternet) {
        outMessage = "Gagal menginisialisasi koneksi internet";
        m_isOnline = false;
        return false;
    }

    DWORD timeout = 4000; // 4 seconds
    InternetSetOptionA(hInternet, INTERNET_OPTION_CONNECT_TIMEOUT, &timeout, sizeof(timeout));
    InternetSetOptionA(hInternet, INTERNET_OPTION_RECEIVE_TIMEOUT, &timeout, sizeof(timeout));

    const char* apiUrl = "https://open.er-api.com/v6/latest/USD";
    HINTERNET hUrl = InternetOpenUrlA(hInternet, apiUrl, NULL, 0, INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE, 0);
    if (!hUrl) {
        InternetCloseHandle(hInternet);
        outMessage = "Tidak dapat terhubung ke server kurs (Mode Offline)";
        m_isOnline = false;
        return false;
    }

    std::string responseData;
    char buffer[4096];
    DWORD bytesRead = 0;
    while (InternetReadFile(hUrl, buffer, sizeof(buffer) - 1, &bytesRead) && bytesRead > 0) {
        buffer[bytesRead] = '\0';
        responseData.append(buffer, bytesRead);
    }

    InternetCloseHandle(hUrl);
    InternetCloseHandle(hInternet);

    if (responseData.empty() || !parseRatesJson(responseData)) {
        outMessage = "Gagal memproses data kurs dari server";
        m_isOnline = false;
        return false;
    }

    std::time_t now = std::time(nullptr);
    char timeBuf[64];
    std::strftime(timeBuf, sizeof(timeBuf), "%d/%m/%Y %H:%M:%S", std::localtime(&now));
    m_lastUpdated = timeBuf;
    m_isOnline = true;
    outMessage = "Kurs Berhasil Diperbarui Secara Live (" + m_lastUpdated + ")";
    return true;
}
