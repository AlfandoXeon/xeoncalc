#include "CurrencyView.hpp"
#include "ThemeManager.hpp"
#include "../models/SettingsModel.hpp"
#include <sstream>
#include <iomanip>

CurrencyView::CurrencyView() {}

void CurrencyView::convertEventHandler(lv_event_t* e) {
    CurrencyView* self = static_cast<CurrencyView*>(lv_event_get_user_data(e));
    if (self) self->updateConversion();
}

void CurrencyView::swapEventHandler(lv_event_t* e) {
    CurrencyView* self = static_cast<CurrencyView*>(lv_event_get_user_data(e));
    if (!self || !self->m_dropdownFrom || !self->m_dropdownTo) return;

    uint32_t fromIdx = lv_dropdown_get_selected(self->m_dropdownFrom);
    uint32_t toIdx = lv_dropdown_get_selected(self->m_dropdownTo);

    lv_dropdown_set_selected(self->m_dropdownFrom, toIdx);
    lv_dropdown_set_selected(self->m_dropdownTo, fromIdx);
    self->updateConversion();
}

void CurrencyView::refreshRatesEventHandler(lv_event_t* e) {
    CurrencyView* self = static_cast<CurrencyView*>(lv_event_get_user_data(e));
    if (!self) return;

    std::string msg;
    bool success = CurrencyModel::getInstance().fetchLiveRates(msg);

    if (self->m_labelStatus) {
        lv_label_set_text(self->m_labelStatus, msg.c_str());
        lv_obj_set_style_text_color(self->m_labelStatus,
            success ? ThemeManager::getInstance().getColorAccentHover() : lv_color_hex(0xFFA000), 0);
    }
    self->updateConversion();
}

lv_obj_t* CurrencyView::create(lv_obj_t* parent) {
    m_container = lv_obj_create(parent);
    lv_obj_remove_style_all(m_container);
    lv_obj_set_size(m_container, lv_pct(100), lv_pct(100));
    lv_obj_set_flex_flow(m_container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(m_container, 12, 0);
    lv_obj_set_style_pad_row(m_container, 10, 0);

    // 1. Converter Input Card
    lv_obj_t* inputCard = lv_obj_create(m_container);
    lv_obj_add_style(inputCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(inputCard, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(inputCard, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(inputCard, 8, 0);

    lv_obj_t* lblTitle = lv_label_create(inputCard);
    lv_label_set_text(lblTitle, "Konversi Nilai Tukar Mata Uang");
    lv_obj_set_style_text_color(lblTitle, ThemeManager::getInstance().getColorAccentHover(), 0);

    // Amount input
    lv_obj_t* rAmount = lv_obj_create(inputCard);
    lv_obj_remove_style_all(rAmount);
    lv_obj_set_size(rAmount, lv_pct(100), 32);
    lv_obj_set_flex_flow(rAmount, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(rAmount, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t* lblAmt = lv_label_create(rAmount);
    lv_label_set_text(lblAmt, "Jumlah Nominal: ");
    lv_obj_set_width(lblAmt, 130);

    m_taAmount = lv_textarea_create(rAmount);
    lv_obj_add_style(m_taAmount, ThemeManager::getInstance().getInputStyle(), 0);
    lv_obj_set_size(m_taAmount, lv_pct(55), 30);
    lv_textarea_set_text(m_taAmount, "100");
    lv_obj_add_event_cb(m_taAmount, convertEventHandler, LV_EVENT_VALUE_CHANGED, this);

    // Currency selector row
    std::string optionsStr;
    const auto& codes = CurrencyModel::getInstance().getCurrencyCodes();
    for (size_t i = 0; i < codes.size(); ++i) {
        optionsStr += codes[i];
        if (i + 1 < codes.size()) optionsStr += "\n";
    }

    lv_obj_t* rCurr = lv_obj_create(inputCard);
    lv_obj_remove_style_all(rCurr);
    lv_obj_set_size(rCurr, lv_pct(100), 36);
    lv_obj_set_flex_flow(rCurr, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(rCurr, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    m_dropdownFrom = lv_dropdown_create(rCurr);
    lv_dropdown_set_options(m_dropdownFrom, optionsStr.c_str());
    lv_dropdown_set_selected(m_dropdownFrom, 1); // USD
    lv_obj_set_size(m_dropdownFrom, lv_pct(38), 34);
    lv_obj_add_event_cb(m_dropdownFrom, convertEventHandler, LV_EVENT_VALUE_CHANGED, this);

    lv_obj_t* btnSwap = lv_button_create(rCurr);
    lv_obj_add_style(btnSwap, ThemeManager::getInstance().getBtnOpStyle(), 0);
    lv_obj_set_size(btnSwap, lv_pct(18), 34);
    lv_obj_add_event_cb(btnSwap, swapEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lblSwap = lv_label_create(btnSwap);
    lv_label_set_text(lblSwap, "<->");
    lv_obj_center(lblSwap);

    m_dropdownTo = lv_dropdown_create(rCurr);
    lv_dropdown_set_options(m_dropdownTo, optionsStr.c_str());
    lv_dropdown_set_selected(m_dropdownTo, 0); // IDR
    lv_obj_set_size(m_dropdownTo, lv_pct(38), 34);
    lv_obj_add_event_cb(m_dropdownTo, convertEventHandler, LV_EVENT_VALUE_CHANGED, this);

    // 2. Conversion Result Card
    lv_obj_t* resCard = lv_obj_create(m_container);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), 130);
    lv_obj_set_flex_flow(resCard, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(resCard, 6, 0);

    m_labelResult = lv_label_create(resCard);
    lv_label_set_text(m_labelResult, "100 USD = Rp 1,625,000");
    lv_obj_set_style_text_color(m_labelResult, ThemeManager::getInstance().getColorAccentHover(), 0);
    lv_obj_set_style_text_font(m_labelResult, &lv_font_montserrat_22, 0);

    m_labelRateInfo = lv_label_create(resCard);
    lv_label_set_text(m_labelRateInfo, "1 USD = 16,250.00 IDR");
    lv_obj_set_style_text_color(m_labelRateInfo, ThemeManager::getInstance().getColorTextMuted(), 0);
    lv_obj_set_style_text_font(m_labelRateInfo, &lv_font_montserrat_14, 0);

    m_labelStatus = lv_label_create(resCard);
    lv_label_set_text(m_labelStatus, "Status: Cache Lokal (Klik perbarui untuk sinkronisasi kurs online)");
    lv_obj_set_style_text_font(m_labelStatus, &lv_font_montserrat_12, 0);

    // 3. Online Refresh Button
    lv_obj_t* btnRefresh = lv_button_create(m_container);
    lv_obj_add_style(btnRefresh, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btnRefresh, lv_pct(100), 38);
    lv_obj_add_event_cb(btnRefresh, refreshRatesEventHandler, LV_EVENT_CLICKED, this);

    lv_obj_t* lblRef = lv_label_create(btnRefresh);
    lv_label_set_text(lblRef, "Perbarui Kurs Online (API)");
    lv_obj_center(lblRef);

    updateConversion();
    return m_container;
}

void CurrencyView::updateConversion() {
    if (!m_taAmount || !m_dropdownFrom || !m_dropdownTo) return;

    const char* txt = lv_textarea_get_text(m_taAmount);
    double amount = 0.0;
    try { amount = (txt && *txt) ? std::stod(txt) : 0.0; } catch (...) { amount = 0.0; }

    const auto& codes = CurrencyModel::getInstance().getCurrencyCodes();
    uint32_t fromIdx = lv_dropdown_get_selected(m_dropdownFrom);
    uint32_t toIdx = lv_dropdown_get_selected(m_dropdownTo);

    if (fromIdx >= codes.size() || toIdx >= codes.size()) return;

    std::string fromCode = codes[fromIdx];
    std::string toCode = codes[toIdx];

    double converted = CurrencyModel::getInstance().convert(amount, fromCode, toCode);
    double unitRate = CurrencyModel::getInstance().convert(1.0, fromCode, toCode);

    CurrencyInfo cFrom, cTo;
    CurrencyModel::getInstance().getCurrency(fromCode, cFrom);
    CurrencyModel::getInstance().getCurrency(toCode, cTo);

    std::ostringstream ssRes;
    ssRes << SettingsModel::getInstance().formatNumber(amount) << " " << fromCode << " = "
          << cTo.symbol << " " << SettingsModel::getInstance().formatNumber(converted, 2) << " " << toCode;

    std::ostringstream ssRate;
    ssRate << "1 " << fromCode << " = " << SettingsModel::getInstance().formatNumber(unitRate, 4) << " " << toCode;

    if (m_labelResult) lv_label_set_text(m_labelResult, ssRes.str().c_str());
    if (m_labelRateInfo) lv_label_set_text(m_labelRateInfo, ssRate.str().c_str());
}
