#pragma once

#include "../../lvgl/lvgl.h"
#include "../models/PhysicsModel.hpp"

class PhysicsView {
public:
    PhysicsView();
    ~PhysicsView() = default;

    lv_obj_t* create(lv_obj_t* parent);

private:
    void buildMechanicsTab(lv_obj_t* parent);
    void buildThermoFluidTab(lv_obj_t* parent);
    void buildElectricityTab(lv_obj_t* parent);

    static void mechEventHandler(lv_event_t* e);
    static void thermoEventHandler(lv_event_t* e);
    static void elecEventHandler(lv_event_t* e);

    lv_obj_t* m_container = nullptr;
    lv_obj_t* m_tabview = nullptr;

    // Mechanics
    lv_obj_t* m_dropdownMechMode = nullptr;
    lv_obj_t* m_taMechVal1 = nullptr;
    lv_obj_t* m_taMechVal2 = nullptr;
    lv_obj_t* m_taMechVal3 = nullptr;
    lv_obj_t* m_lblMechVal1 = nullptr;
    lv_obj_t* m_lblMechVal2 = nullptr;
    lv_obj_t* m_lblMechVal3 = nullptr;
    lv_obj_t* m_labelMechResult = nullptr;

    // Thermo
    lv_obj_t* m_dropdownThermoMode = nullptr;
    lv_obj_t* m_taThermoVal1 = nullptr;
    lv_obj_t* m_taThermoVal2 = nullptr;
    lv_obj_t* m_taThermoVal3 = nullptr;
    lv_obj_t* m_lblThermoVal1 = nullptr;
    lv_obj_t* m_lblThermoVal2 = nullptr;
    lv_obj_t* m_lblThermoVal3 = nullptr;
    lv_obj_t* m_labelThermoResult = nullptr;

    // Electricity
    lv_obj_t* m_dropdownElecMode = nullptr;
    lv_obj_t* m_taElecVal1 = nullptr;
    lv_obj_t* m_taElecVal2 = nullptr;
    lv_obj_t* m_lblElecVal1 = nullptr;
    lv_obj_t* m_lblElecVal2 = nullptr;
    lv_obj_t* m_labelElecResult = nullptr;
};
