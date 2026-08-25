#pragma once

#include "../../lvgl/lvgl.h"
#include "../models/ScientificModel.hpp"
#include <functional>
#include <string>

class ScientificView {
public:
    ScientificView();
    ~ScientificView() = default;

    lv_obj_t* create(lv_obj_t* parent);

    void updateSciDisplay(const std::string& expr, const std::string& val);

    // Callbacks
    void setOnSciKeyClicked(std::function<void(const std::string&)> cb) { m_onSciKeyClicked = cb; }

private:
    void buildMathTab(lv_obj_t* parent);
    void buildMatrixTab(lv_obj_t* parent);
    void buildVectorTab(lv_obj_t* parent);
    void buildEquationTab(lv_obj_t* parent);

    static void sciButtonEventHandler(lv_event_t* e);
    static void matrixCalcEventHandler(lv_event_t* e);
    static void vectorCalcEventHandler(lv_event_t* e);
    static void equationCalcEventHandler(lv_event_t* e);

    lv_obj_t* m_container = nullptr;
    lv_obj_t* m_tabview = nullptr;

    // Sci Display
    lv_obj_t* m_labelSciExpr = nullptr;
    lv_obj_t* m_labelSciDisplay = nullptr;

    // Matrix widgets
    lv_obj_t* m_matrixAInputs[3][3];
    lv_obj_t* m_matrixBInputs[3][3];
    lv_obj_t* m_labelMatrixResult = nullptr;
    lv_obj_t* m_dropdownMatrixDim = nullptr;

    // Vector widgets
    lv_obj_t* m_taUx = nullptr;
    lv_obj_t* m_taUy = nullptr;
    lv_obj_t* m_taUz = nullptr;
    lv_obj_t* m_taVx = nullptr;
    lv_obj_t* m_taVy = nullptr;
    lv_obj_t* m_taVz = nullptr;
    lv_obj_t* m_labelVectorResult = nullptr;

    // Equation widgets
    lv_obj_t* m_taQuadA = nullptr;
    lv_obj_t* m_taQuadB = nullptr;
    lv_obj_t* m_taQuadC = nullptr;
    lv_obj_t* m_labelQuadResult = nullptr;

    lv_obj_t* m_taLin2_a1 = nullptr;
    lv_obj_t* m_taLin2_b1 = nullptr;
    lv_obj_t* m_taLin2_c1 = nullptr;
    lv_obj_t* m_taLin2_a2 = nullptr;
    lv_obj_t* m_taLin2_b2 = nullptr;
    lv_obj_t* m_taLin2_c2 = nullptr;
    lv_obj_t* m_labelLin2Result = nullptr;

    std::function<void(const std::string&)> m_onSciKeyClicked;
};
