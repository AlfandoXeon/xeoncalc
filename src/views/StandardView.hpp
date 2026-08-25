#pragma once

#include "../../lvgl/lvgl.h"
#include "../models/StandardCalcModel.hpp"
#include <functional>
#include <string>

class StandardView {
public:
    StandardView();
    ~StandardView() = default;

    lv_obj_t* create(lv_obj_t* parent);
    void updateDisplay(const std::string& expression, const std::string& displayVal, bool hasMemory);

    // Callbacks setter
    void setOnButtonClicked(std::function<void(const std::string&)> callback) {
        m_onButtonClicked = callback;
    }

private:
    static void buttonEventHandler(lv_event_t* e);

    lv_obj_t* m_container = nullptr;
    lv_obj_t* m_labelExpression = nullptr;
    lv_obj_t* m_labelDisplay = nullptr;
    lv_obj_t* m_btnMC = nullptr;
    lv_obj_t* m_btnMR = nullptr;

    std::function<void(const std::string&)> m_onButtonClicked;
};
