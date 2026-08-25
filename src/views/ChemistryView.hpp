#pragma once

#include "../../lvgl/lvgl.h"
#include "../models/ChemistryModel.hpp"

class ChemistryView {
public:
    ChemistryView();
    ~ChemistryView() = default;

    lv_obj_t* create(lv_obj_t* parent);

private:
    void buildFormulaTab(lv_obj_t* parent);
    void buildStoikTab(lv_obj_t* parent);
    void buildGasTab(lv_obj_t* parent);
    void buildPHTab(lv_obj_t* parent);

    static void formulaEventHandler(lv_event_t* e);
    static void stoikEventHandler(lv_event_t* e);
    static void gasEventHandler(lv_event_t* e);
    static void phEventHandler(lv_event_t* e);

    lv_obj_t* m_container = nullptr;
    lv_obj_t* m_tabview = nullptr;

    // Formula Tab
    lv_obj_t* m_taFormula = nullptr;
    lv_obj_t* m_labelFormulaResult = nullptr;

    // Stoik Tab
    lv_obj_t* m_taMass = nullptr;
    lv_obj_t* m_taMm = nullptr;
    lv_obj_t* m_taVol = nullptr;
    lv_obj_t* m_labelStoikResult = nullptr;

    // Gas Tab
    lv_obj_t* m_taGasP = nullptr;
    lv_obj_t* m_taGasV = nullptr;
    lv_obj_t* m_taGasN = nullptr;
    lv_obj_t* m_taGasT = nullptr;
    lv_obj_t* m_dropdownTempUnit = nullptr;
    lv_obj_t* m_labelGasResult = nullptr;

    // pH Tab
    lv_obj_t* m_dropdownAcidType = nullptr;
    lv_obj_t* m_taConcentration = nullptr;
    lv_obj_t* m_taValenceOrK = nullptr;
    lv_obj_t* m_labelPHResult = nullptr;
};
