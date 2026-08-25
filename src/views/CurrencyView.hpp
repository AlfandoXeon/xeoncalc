#pragma once

#include "../../lvgl/lvgl.h"
#include "../models/CurrencyModel.hpp"

class CurrencyView {
public:
    CurrencyView();
    ~CurrencyView() = default;

    lv_obj_t* create(lv_obj_t* parent);
    void updateConversion();

private:
    static void convertEventHandler(lv_event_t* e);
    static void swapEventHandler(lv_event_t* e);
    static void refreshRatesEventHandler(lv_event_t* e);

    lv_obj_t* m_container = nullptr;
    lv_obj_t* m_taAmount = nullptr;
    lv_obj_t* m_dropdownFrom = nullptr;
    lv_obj_t* m_dropdownTo = nullptr;
    lv_obj_t* m_labelResult = nullptr;
    lv_obj_t* m_labelRateInfo = nullptr;
    lv_obj_t* m_labelStatus = nullptr;
};
