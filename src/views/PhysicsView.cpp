#include "PhysicsView.hpp"
#include "ThemeManager.hpp"
#include "../models/SettingsModel.hpp"
#include <sstream>
#include <iomanip>

PhysicsView::PhysicsView() {}

void PhysicsView::mechEventHandler(lv_event_t* e) {
    PhysicsView* self = static_cast<PhysicsView*>(lv_event_get_user_data(e));
    if (!self) return;

    auto parse = [](lv_obj_t* ta) -> double {
        if (!ta) return 0.0;
        const char* t = lv_textarea_get_text(ta);
        try { return (t && *t) ? std::stod(t) : 0.0; } catch (...) { return 0.0; }
    };

    int mode = self->m_dropdownMechMode ? lv_dropdown_get_selected(self->m_dropdownMechMode) : 0;
    double v1 = parse(self->m_taMechVal1);
    double v2 = parse(self->m_taMechVal2);
    double v3 = parse(self->m_taMechVal3);

    std::ostringstream ss;
    if (mode == 0) { // Gaya F = m*a
        double f = PhysicsModel::calcForce(v1, v2);
        ss << "Gaya (F) = " << SettingsModel::getInstance().formatNumber(f) << " N (Newton)\n"
           << "Rumus: F = m x a = " << v1 << " kg x " << v2 << " m/s^2";
    } else if (mode == 1) { // Usaha W = F*s*cos(theta)
        double w = PhysicsModel::calcWork(v1, v2, v3);
        ss << "Usaha (W) = " << SettingsModel::getInstance().formatNumber(w) << " Joule\n"
           << "Rumus: W = F x s x cos(" << v3 << "°) = " << v1 << " N x " << v2 << " m x cos(" << v3 << "°)";
    } else if (mode == 2) { // Energi Kinetik & Potensial
        double ek = PhysicsModel::calcKineticEnergy(v1, v2);
        double ep = PhysicsModel::calcPotentialEnergy(v1, v3);
        ss << "Energi Kinetik (Ek) = " << SettingsModel::getInstance().formatNumber(ek) << " Joule\n"
           << "Energi Potensial (Ep) = " << SettingsModel::getInstance().formatNumber(ep) << " Joule (h=" << v3 << "m)\n"
           << "Energi Mekanik (Em) = " << SettingsModel::getInstance().formatNumber(ek + ep) << " Joule";
    } else if (mode == 3) { // Gerak Parabola
        ParabolaResult p = PhysicsModel::calcParabola(v1, v2);
        ss << "Gerak Parabola (v0 = " << v1 << " m/s, theta = " << v2 << "°):\n"
           << "- Jarak Terjauh (Xmax) = " << SettingsModel::getInstance().formatNumber(p.xMax) << " meter\n"
           << "- Tinggi Maksimum (Hmax) = " << SettingsModel::getInstance().formatNumber(p.hMax) << " meter\n"
           << "- Waktu ke Puncak = " << SettingsModel::getInstance().formatNumber(p.tPeak) << " detik\n"
           << "- Waktu Total Melayang = " << SettingsModel::getInstance().formatNumber(p.tFlight) << " detik";
    }

    if (self->m_labelMechResult) {
        lv_label_set_text(self->m_labelMechResult, ss.str().c_str());
    }
}

void PhysicsView::thermoEventHandler(lv_event_t* e) {
    PhysicsView* self = static_cast<PhysicsView*>(lv_event_get_user_data(e));
    if (!self) return;

    auto parse = [](lv_obj_t* ta) -> double {
        if (!ta) return 0.0;
        const char* t = lv_textarea_get_text(ta);
        try { return (t && *t) ? std::stod(t) : 0.0; } catch (...) { return 0.0; }
    };

    int mode = self->m_dropdownThermoMode ? lv_dropdown_get_selected(self->m_dropdownThermoMode) : 0;
    double v1 = parse(self->m_taThermoVal1);
    double v2 = parse(self->m_taThermoVal2);
    double v3 = parse(self->m_taThermoVal3);

    std::ostringstream ss;
    if (mode == 0) { // Kalor Q = m*c*dT
        double q = PhysicsModel::calcHeat(v1, v2, v3);
        ss << "Kalor (Q) = " << SettingsModel::getInstance().formatNumber(q) << " Joule ("
           << SettingsModel::getInstance().formatNumber(q / 4184.0) << " kkal)\n"
           << "Rumus: Q = m x c x dT = " << v1 << " kg x " << v2 << " J/kg°C x " << v3 << "°C";
    } else if (mode == 1) { // Tekanan Hidrostatis Ph = rho*g*h
        double ph = PhysicsModel::calcHydrostaticPressure(v1, v2);
        ss << "Tekanan Hidrostatis (Ph) = " << SettingsModel::getInstance().formatNumber(ph) << " Pascal (N/m^2)\n"
           << "= " << SettingsModel::getInstance().formatNumber(ph / 101325.0) << " atm\n"
           << "Massa Jenis rho = " << v1 << " kg/m^3, Kedalaman h = " << v2 << " m";
    } else if (mode == 2) { // Hukum Pascal F2 = F1 * (A2/A1)
        double f2 = PhysicsModel::calcPascalForce(v1, v2, v3);
        ss << "Gaya Output (F2) = " << SettingsModel::getInstance().formatNumber(f2) << " Newton\n"
           << "Rumus Pascal: F2 = F1 x (A2 / A1) = " << v1 << " N x (" << v3 << " / " << v2 << ")";
    }

    if (self->m_labelThermoResult) {
        lv_label_set_text(self->m_labelThermoResult, ss.str().c_str());
    }
}

void PhysicsView::elecEventHandler(lv_event_t* e) {
    PhysicsView* self = static_cast<PhysicsView*>(lv_event_get_user_data(e));
    if (!self) return;

    auto parse = [](lv_obj_t* ta) -> double {
        if (!ta) return 0.0;
        const char* t = lv_textarea_get_text(ta);
        try { return (t && *t) ? std::stod(t) : 0.0; } catch (...) { return 0.0; }
    };

    int mode = self->m_dropdownElecMode ? lv_dropdown_get_selected(self->m_dropdownElecMode) : 0;
    double v1 = parse(self->m_taElecVal1);
    double v2 = parse(self->m_taElecVal2);

    std::ostringstream ss;
    if (mode == 0) { // Hukum Ohm V = I*R
        double v = PhysicsModel::calcOhmVoltage(v1, v2);
        double p = PhysicsModel::calcElectricPower(v, v1);
        ss << "Tegangan (V) = " << SettingsModel::getInstance().formatNumber(v) << " Volt\n"
           << "Daya Listrik (P) = " << SettingsModel::getInstance().formatNumber(p) << " Watt\n"
           << "Arus I = " << v1 << " A, Hambatan R = " << v2 << " Ohm";
    } else if (mode == 1) { // Hambatan Seri vs Paralel (R1 & R2)
        double rs = v1 + v2;
        double rp = (v1 * v2) / (v1 + v2 > 0 ? v1 + v2 : 1.0);
        ss << "Hambatan Seri (Rs) = " << SettingsModel::getInstance().formatNumber(rs) << " Ohm\n"
           << "Hambatan Paralel (Rp) = " << SettingsModel::getInstance().formatNumber(rp) << " Ohm\n"
           << "R1 = " << v1 << " Ohm, R2 = " << v2 << " Ohm";
    } else if (mode == 2) { // Gaya Coulomb F = k*q1*q2/r^2
        double f = PhysicsModel::calcCoulombForce(v1, v2, 0.1); // default 0.1 m or v2
        ss << "Gaya Coulomb (F) = " << SettingsModel::getInstance().formatNumber(f) << " Newton\n"
           << "Muatan q1 = " << v1 << " C, q2 = " << v2 << " C (pada jarak 0.1 m)";
    }

    if (self->m_labelElecResult) {
        lv_label_set_text(self->m_labelElecResult, ss.str().c_str());
    }
}

lv_obj_t* PhysicsView::create(lv_obj_t* parent) {
    m_container = lv_obj_create(parent);
    lv_obj_remove_style_all(m_container);
    lv_obj_set_size(m_container, lv_pct(100), lv_pct(100));

    m_tabview = lv_tabview_create(m_container);
    lv_tabview_set_tab_bar_position(m_tabview, LV_DIR_TOP);
    lv_tabview_set_tab_bar_size(m_tabview, 40);

    lv_obj_t* tab1 = lv_tabview_add_tab(m_tabview, "Mekanika");
    lv_obj_t* tab2 = lv_tabview_add_tab(m_tabview, "Termo & Fluida");
    lv_obj_t* tab3 = lv_tabview_add_tab(m_tabview, "Kelistrikan");

    buildMechanicsTab(tab1);
    buildThermoFluidTab(tab2);
    buildElectricityTab(tab3);

    return m_container;
}

void PhysicsView::buildMechanicsTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 8, 0);

    lv_obj_t* card = lv_obj_create(parent);
    lv_obj_add_style(card, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 6, 0);

    lv_obj_t* lbl = lv_label_create(card);
    lv_label_set_text(lbl, "Pilih Modul Perhitungan Mekanika");
    lv_obj_set_style_text_color(lbl, ThemeManager::getInstance().getColorAccentHover(), 0);

    m_dropdownMechMode = lv_dropdown_create(card);
    lv_dropdown_set_options(m_dropdownMechMode, "Gaya (F = m * a)\nUsaha (W = F * s * cos theta)\nEnergi (Ek & Ep)\nGerak Parabola (v0 & theta)");
    lv_obj_set_size(m_dropdownMechMode, lv_pct(100), 32);

    lv_obj_t* r1 = lv_obj_create(card); lv_obj_remove_style_all(r1); lv_obj_set_size(r1, lv_pct(100), 28); lv_obj_set_flex_flow(r1, LV_FLEX_FLOW_ROW);
    m_lblMechVal1 = lv_label_create(r1); lv_label_set_text(m_lblMechVal1, "Nilai 1 (m / F / v0): "); lv_obj_set_width(m_lblMechVal1, 140);
    m_taMechVal1 = lv_textarea_create(r1); lv_obj_add_style(m_taMechVal1, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taMechVal1, lv_pct(50), 26); lv_textarea_set_text(m_taMechVal1, "10");

    lv_obj_t* r2 = lv_obj_create(card); lv_obj_remove_style_all(r2); lv_obj_set_size(r2, lv_pct(100), 28); lv_obj_set_flex_flow(r2, LV_FLEX_FLOW_ROW);
    m_lblMechVal2 = lv_label_create(r2); lv_label_set_text(m_lblMechVal2, "Nilai 2 (a / s / v / ang): "); lv_obj_set_width(m_lblMechVal2, 140);
    m_taMechVal2 = lv_textarea_create(r2); lv_obj_add_style(m_taMechVal2, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taMechVal2, lv_pct(50), 26); lv_textarea_set_text(m_taMechVal2, "5");

    lv_obj_t* r3 = lv_obj_create(card); lv_obj_remove_style_all(r3); lv_obj_set_size(r3, lv_pct(100), 28); lv_obj_set_flex_flow(r3, LV_FLEX_FLOW_ROW);
    m_lblMechVal3 = lv_label_create(r3); lv_label_set_text(m_lblMechVal3, "Nilai 3 (Sudut / h): "); lv_obj_set_width(m_lblMechVal3, 140);
    m_taMechVal3 = lv_textarea_create(r3); lv_obj_add_style(m_taMechVal3, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taMechVal3, lv_pct(50), 26); lv_textarea_set_text(m_taMechVal3, "0");

    lv_obj_t* btn = lv_button_create(card);
    lv_obj_add_style(btn, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btn, lv_pct(100), 32);
    lv_obj_add_event_cb(btn, mechEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lBtn = lv_label_create(btn); lv_label_set_text(lBtn, "Hitung Mekanika"); lv_obj_center(lBtn);

    lv_obj_t* resCard = lv_obj_create(parent);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), 110);
    m_labelMechResult = lv_label_create(resCard);
    lv_label_set_text(m_labelMechResult, "Hasil kalkulasi mekanika akan tampil di sini.");
}

void PhysicsView::buildThermoFluidTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 8, 0);

    lv_obj_t* card = lv_obj_create(parent);
    lv_obj_add_style(card, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 6, 0);

    lv_obj_t* lbl = lv_label_create(card);
    lv_label_set_text(lbl, "Pilih Modul Termodinamika & Fluida");
    lv_obj_set_style_text_color(lbl, ThemeManager::getInstance().getColorAccentHover(), 0);

    m_dropdownThermoMode = lv_dropdown_create(card);
    lv_dropdown_set_options(m_dropdownThermoMode, "Kalor (Q = m * c * dT)\nTekanan Hidrostatis (Ph = rho * g * h)\nHukum Pascal (F2 = F1 * A2 / A1)");
    lv_obj_set_size(m_dropdownThermoMode, lv_pct(100), 32);

    lv_obj_t* r1 = lv_obj_create(card); lv_obj_remove_style_all(r1); lv_obj_set_size(r1, lv_pct(100), 28); lv_obj_set_flex_flow(r1, LV_FLEX_FLOW_ROW);
    m_lblThermoVal1 = lv_label_create(r1); lv_label_set_text(m_lblThermoVal1, "Nilai 1 (m / rho / F1): "); lv_obj_set_width(m_lblThermoVal1, 140);
    m_taThermoVal1 = lv_textarea_create(r1); lv_obj_add_style(m_taThermoVal1, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taThermoVal1, lv_pct(50), 26); lv_textarea_set_text(m_taThermoVal1, "2");

    lv_obj_t* r2 = lv_obj_create(card); lv_obj_remove_style_all(r2); lv_obj_set_size(r2, lv_pct(100), 28); lv_obj_set_flex_flow(r2, LV_FLEX_FLOW_ROW);
    m_lblThermoVal2 = lv_label_create(r2); lv_label_set_text(m_lblThermoVal2, "Nilai 2 (c / h / A1): "); lv_obj_set_width(m_lblThermoVal2, 140);
    m_taThermoVal2 = lv_textarea_create(r2); lv_obj_add_style(m_taThermoVal2, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taThermoVal2, lv_pct(50), 26); lv_textarea_set_text(m_taThermoVal2, "4186");

    lv_obj_t* r3 = lv_obj_create(card); lv_obj_remove_style_all(r3); lv_obj_set_size(r3, lv_pct(100), 28); lv_obj_set_flex_flow(r3, LV_FLEX_FLOW_ROW);
    m_lblThermoVal3 = lv_label_create(r3); lv_label_set_text(m_lblThermoVal3, "Nilai 3 (dT / A2): "); lv_obj_set_width(m_lblThermoVal3, 140);
    m_taThermoVal3 = lv_textarea_create(r3); lv_obj_add_style(m_taThermoVal3, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taThermoVal3, lv_pct(50), 26); lv_textarea_set_text(m_taThermoVal3, "50");

    lv_obj_t* btn = lv_button_create(card);
    lv_obj_add_style(btn, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btn, lv_pct(100), 32);
    lv_obj_add_event_cb(btn, thermoEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lBtn = lv_label_create(btn); lv_label_set_text(lBtn, "Hitung Termo & Fluida"); lv_obj_center(lBtn);

    lv_obj_t* resCard = lv_obj_create(parent);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), 100);
    m_labelThermoResult = lv_label_create(resCard);
    lv_label_set_text(m_labelThermoResult, "Hasil kalkulasi termo/fluida akan tampil di sini.");
}

void PhysicsView::buildElectricityTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 8, 0);

    lv_obj_t* card = lv_obj_create(parent);
    lv_obj_add_style(card, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 6, 0);

    lv_obj_t* lbl = lv_label_create(card);
    lv_label_set_text(lbl, "Pilih Modul Kelistrikan");
    lv_obj_set_style_text_color(lbl, ThemeManager::getInstance().getColorAccentHover(), 0);

    m_dropdownElecMode = lv_dropdown_create(card);
    lv_dropdown_set_options(m_dropdownElecMode, "Hukum Ohm (V = I * R)\nHambatan Seri & Paralel (R1, R2)\nHukum Coulomb (q1, q2)");
    lv_obj_set_size(m_dropdownElecMode, lv_pct(100), 32);

    lv_obj_t* r1 = lv_obj_create(card); lv_obj_remove_style_all(r1); lv_obj_set_size(r1, lv_pct(100), 28); lv_obj_set_flex_flow(r1, LV_FLEX_FLOW_ROW);
    m_lblElecVal1 = lv_label_create(r1); lv_label_set_text(m_lblElecVal1, "Nilai 1 (I / R1 / q1): "); lv_obj_set_width(m_lblElecVal1, 140);
    m_taElecVal1 = lv_textarea_create(r1); lv_obj_add_style(m_taElecVal1, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taElecVal1, lv_pct(50), 26); lv_textarea_set_text(m_taElecVal1, "2.5");

    lv_obj_t* r2 = lv_obj_create(card); lv_obj_remove_style_all(r2); lv_obj_set_size(r2, lv_pct(100), 28); lv_obj_set_flex_flow(r2, LV_FLEX_FLOW_ROW);
    m_lblElecVal2 = lv_label_create(r2); lv_label_set_text(m_lblElecVal2, "Nilai 2 (R / R2 / q2): "); lv_obj_set_width(m_lblElecVal2, 140);
    m_taElecVal2 = lv_textarea_create(r2); lv_obj_add_style(m_taElecVal2, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taElecVal2, lv_pct(50), 26); lv_textarea_set_text(m_taElecVal2, "100");

    lv_obj_t* btn = lv_button_create(card);
    lv_obj_add_style(btn, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btn, lv_pct(100), 32);
    lv_obj_add_event_cb(btn, elecEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lBtn = lv_label_create(btn); lv_label_set_text(lBtn, "Hitung Kelistrikan"); lv_obj_center(lBtn);

    lv_obj_t* resCard = lv_obj_create(parent);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), 100);
    m_labelElecResult = lv_label_create(resCard);
    lv_label_set_text(m_labelElecResult, "Hasil kalkulasi kelistrikan akan tampil di sini.");
}
