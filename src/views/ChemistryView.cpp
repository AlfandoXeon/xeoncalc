#include "ChemistryView.hpp"
#include "ThemeManager.hpp"
#include "../models/SettingsModel.hpp"
#include <sstream>
#include <iomanip>

ChemistryView::ChemistryView() {}

void ChemistryView::formulaEventHandler(lv_event_t* e) {
    ChemistryView* self = static_cast<ChemistryView*>(lv_event_get_user_data(e));
    if (!self || !self->m_taFormula) return;

    const char* txt = lv_textarea_get_text(self->m_taFormula);
    if (!txt || !*txt) return;

    FormulaAnalysisResult res = ChemistryModel::analyzeFormula(std::string(txt));
    std::ostringstream ss;
    if (res.valid) {
        ss << "Formula: " << res.formula << "\n";
        ss << "Massa Molar (Mr): " << SettingsModel::getInstance().formatNumber(res.molarMass, 4) << " g/mol\n\n";
        ss << "Komposisi Unsur:\n";
        for (const auto& el : res.elements) {
            ss << "- " << el.symbol << " (" << el.name << "): " << el.count << " atom | "
               << SettingsModel::getInstance().formatNumber(el.percentage, 2) << "% massa\n";
        }
    } else {
        ss << "Error: " << res.errorMessage;
    }

    if (self->m_labelFormulaResult) {
        lv_label_set_text(self->m_labelFormulaResult, ss.str().c_str());
    }
}

void ChemistryView::stoikEventHandler(lv_event_t* e) {
    ChemistryView* self = static_cast<ChemistryView*>(lv_event_get_user_data(e));
    if (!self) return;

    auto parse = [](lv_obj_t* ta) -> double {
        if (!ta) return 0.0;
        const char* t = lv_textarea_get_text(ta);
        try { return (t && *t) ? std::stod(t) : 0.0; } catch (...) { return 0.0; }
    };

    double mass = parse(self->m_taMass);
    double mm = parse(self->m_taMm);
    double vol = parse(self->m_taVol);

    if (mm <= 0) {
        if (self->m_labelStoikResult) lv_label_set_text(self->m_labelStoikResult, "Massa molar (Mr) harus > 0");
        return;
    }

    double mol = ChemistryModel::calcMolesFromMass(mass, mm);
    double particles = ChemistryModel::calcParticles(mol);
    double molarity = (vol > 0) ? ChemistryModel::calcMolarity(mol, vol) : 0.0;

    std::ostringstream ss;
    ss << "Jumlah Mol (n): " << SettingsModel::getInstance().formatNumber(mol, 6) << " mol\n";
    ss << "Jumlah Partikel: " << SettingsModel::getInstance().formatNumber(particles, 4) << " molekul\n";
    if (vol > 0) {
        ss << "Molaritas Larutan (M): " << SettingsModel::getInstance().formatNumber(molarity, 4) << " M (mol/L)\n";
    }
    if (self->m_labelStoikResult) {
        lv_label_set_text(self->m_labelStoikResult, ss.str().c_str());
    }
}

void ChemistryView::gasEventHandler(lv_event_t* e) {
    ChemistryView* self = static_cast<ChemistryView*>(lv_event_get_user_data(e));
    if (!self) return;

    auto parse = [](lv_obj_t* ta) -> double {
        if (!ta) return -1.0;
        const char* t = lv_textarea_get_text(ta);
        if (!t || !*t || std::string(t) == "?") return -1.0;
        try { return std::stod(t); } catch (...) { return -1.0; }
    };

    double p = parse(self->m_taGasP);
    double v = parse(self->m_taGasV);
    double n = parse(self->m_taGasN);
    double t = parse(self->m_taGasT);

    bool isCelsius = (self->m_dropdownTempUnit && lv_dropdown_get_selected(self->m_dropdownTempUnit) == 0);
    double tKelvin = (t < 0) ? -1.0 : (isCelsius ? t + 273.15 : t);

    IdealGasResult res = ChemistryModel::solveIdealGas(p, v, n, tKelvin);
    std::ostringstream ss;
    if (res.valid) {
        ss << "Hasil Perhitungan Gas Ideal (" << res.solvedVariable << "):\n";
        ss << "- Tekanan (P): " << SettingsModel::getInstance().formatNumber(res.pressure, 4) << " atm\n";
        ss << "- Volume (V): " << SettingsModel::getInstance().formatNumber(res.volume, 4) << " L\n";
        ss << "- Jumlah Mol (n): " << SettingsModel::getInstance().formatNumber(res.moles, 4) << " mol\n";
        ss << "- Suhu (T): " << SettingsModel::getInstance().formatNumber(res.temperature, 2) << " K ("
           << SettingsModel::getInstance().formatNumber(res.temperature - 273.15, 2) << " °C)";
    } else {
        ss << "Error: " << res.message << "\n(Tulis '?' atau kosongkan 1 kolom yang ingin dicari)";
    }

    if (self->m_labelGasResult) {
        lv_label_set_text(self->m_labelGasResult, ss.str().c_str());
    }
}

void ChemistryView::phEventHandler(lv_event_t* e) {
    ChemistryView* self = static_cast<ChemistryView*>(lv_event_get_user_data(e));
    if (!self) return;

    auto parse = [](lv_obj_t* ta) -> double {
        if (!ta) return 0.0;
        const char* t = lv_textarea_get_text(ta);
        try { return (t && *t) ? std::stod(t) : 0.0; } catch (...) { return 0.0; }
    };

    int typeIdx = self->m_dropdownAcidType ? lv_dropdown_get_selected(self->m_dropdownAcidType) : 0;
    double conc = parse(self->m_taConcentration);
    double valOrK = parse(self->m_taValenceOrK);

    PHResult res;
    if (typeIdx == 0) { // Asam Kuat
        res = ChemistryModel::calcStrongAcidPH(conc, (valOrK > 0 ? static_cast<int>(valOrK) : 1));
    } else if (typeIdx == 1) { // Basa Kuat
        res = ChemistryModel::calcStrongBasePH(conc, (valOrK > 0 ? static_cast<int>(valOrK) : 1));
    } else if (typeIdx == 2) { // Asam Lemah (Ka)
        res = ChemistryModel::calcWeakAcidPH(conc, valOrK);
    } else if (typeIdx == 3) { // Basa Lemah (Kb)
        res = ChemistryModel::calcWeakBasePH(conc, valOrK);
    }

    std::ostringstream ss;
    if (res.valid) {
        ss << "Klasifikasi: " << res.classification << "\n";
        ss << "pH = " << SettingsModel::getInstance().formatNumber(res.ph, 3) << "\n";
        ss << "pOH = " << SettingsModel::getInstance().formatNumber(res.poh, 3) << "\n";
        ss << "[H+] = " << SettingsModel::getInstance().formatNumber(res.h_conc, 4) << " M\n";
        ss << "[OH-] = " << SettingsModel::getInstance().formatNumber(res.oh_conc, 4) << " M";
    } else {
        ss << "Error: " << res.message;
    }

    if (self->m_labelPHResult) {
        lv_label_set_text(self->m_labelPHResult, ss.str().c_str());
    }
}

lv_obj_t* ChemistryView::create(lv_obj_t* parent) {
    m_container = lv_obj_create(parent);
    lv_obj_remove_style_all(m_container);
    lv_obj_set_size(m_container, lv_pct(100), lv_pct(100));

    m_tabview = lv_tabview_create(m_container);
    lv_tabview_set_tab_bar_position(m_tabview, LV_DIR_TOP);
    lv_tabview_set_tab_bar_size(m_tabview, 40);

    lv_obj_t* tab1 = lv_tabview_add_tab(m_tabview, "Formula & Mr");
    lv_obj_t* tab2 = lv_tabview_add_tab(m_tabview, "Stoikiometri");
    lv_obj_t* tab3 = lv_tabview_add_tab(m_tabview, "Gas Ideal");
    lv_obj_t* tab4 = lv_tabview_add_tab(m_tabview, "pH / Asam-Basa");

    buildFormulaTab(tab1);
    buildStoikTab(tab2);
    buildGasTab(tab3);
    buildPHTab(tab4);

    return m_container;
}

void ChemistryView::buildFormulaTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 10, 0);

    // Input Card
    lv_obj_t* card = lv_obj_create(parent);
    lv_obj_add_style(card, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 8, 0);

    lv_obj_t* lbl = lv_label_create(card);
    lv_label_set_text(lbl, "Masukkan Rumus Kimia (contoh: H2SO4, Ca(OH)2, CuSO4.5H2O)");
    lv_obj_set_style_text_color(lbl, ThemeManager::getInstance().getColorAccentHover(), 0);

    m_taFormula = lv_textarea_create(card);
    lv_obj_add_style(m_taFormula, ThemeManager::getInstance().getInputStyle(), 0);
    lv_obj_set_size(m_taFormula, lv_pct(100), 36);
    lv_textarea_set_placeholder_text(m_taFormula, "Ketik formula senyawa...");
    lv_textarea_set_text(m_taFormula, "H2SO4");

    lv_obj_t* btn = lv_button_create(card);
    lv_obj_add_style(btn, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btn, lv_pct(100), 34);
    lv_obj_add_event_cb(btn, formulaEventHandler, LV_EVENT_CLICKED, this);

    lv_obj_t* lBtn = lv_label_create(btn);
    lv_label_set_text(lBtn, "Analisis & Hitung Massa Molar");
    lv_obj_center(lBtn);

    // Result Card
    lv_obj_t* resCard = lv_obj_create(parent);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), lv_pct(60));

    m_labelFormulaResult = lv_label_create(resCard);
    lv_label_set_text(m_labelFormulaResult, "Hasil analisis formula akan tampil di sini.");
    lv_obj_set_style_text_font(m_labelFormulaResult, &lv_font_montserrat_14, 0);
}

void ChemistryView::buildStoikTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 10, 0);

    lv_obj_t* card = lv_obj_create(parent);
    lv_obj_add_style(card, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 6, 0);

    lv_obj_t* lbl = lv_label_create(card);
    lv_label_set_text(lbl, "Kalkulator Massa, Mol, dan Molaritas");
    lv_obj_set_style_text_color(lbl, ThemeManager::getInstance().getColorAccentHover(), 0);

    lv_obj_t* r1 = lv_obj_create(card); lv_obj_remove_style_all(r1); lv_obj_set_size(r1, lv_pct(100), 30); lv_obj_set_flex_flow(r1, LV_FLEX_FLOW_ROW);
    lv_obj_t* l1 = lv_label_create(r1); lv_label_set_text(l1, "Massa (gram): "); lv_obj_set_width(l1, 120);
    m_taMass = lv_textarea_create(r1); lv_obj_add_style(m_taMass, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taMass, lv_pct(55), 28); lv_textarea_set_text(m_taMass, "9.8");

    lv_obj_t* r2 = lv_obj_create(card); lv_obj_remove_style_all(r2); lv_obj_set_size(r2, lv_pct(100), 30); lv_obj_set_flex_flow(r2, LV_FLEX_FLOW_ROW);
    lv_obj_t* l2 = lv_label_create(r2); lv_label_set_text(l2, "Massa Molar (Mr): "); lv_obj_set_width(l2, 120);
    m_taMm = lv_textarea_create(r2); lv_obj_add_style(m_taMm, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taMm, lv_pct(55), 28); lv_textarea_set_text(m_taMm, "98.08");

    lv_obj_t* r3 = lv_obj_create(card); lv_obj_remove_style_all(r3); lv_obj_set_size(r3, lv_pct(100), 30); lv_obj_set_flex_flow(r3, LV_FLEX_FLOW_ROW);
    lv_obj_t* l3 = lv_label_create(r3); lv_label_set_text(l3, "Volume (Liter): "); lv_obj_set_width(l3, 120);
    m_taVol = lv_textarea_create(r3); lv_obj_add_style(m_taVol, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taVol, lv_pct(55), 28); lv_textarea_set_text(m_taVol, "0.5");

    lv_obj_t* btn = lv_button_create(card);
    lv_obj_add_style(btn, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btn, lv_pct(100), 32);
    lv_obj_add_event_cb(btn, stoikEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lBtn = lv_label_create(btn); lv_label_set_text(lBtn, "Hitung Mol & Molaritas"); lv_obj_center(lBtn);

    lv_obj_t* resCard = lv_obj_create(parent);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), 90);
    m_labelStoikResult = lv_label_create(resCard);
    lv_label_set_text(m_labelStoikResult, "Hasil kalkulasi stoikiometri akan tampil di sini.");
}

void ChemistryView::buildGasTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 10, 0);

    lv_obj_t* card = lv_obj_create(parent);
    lv_obj_add_style(card, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 6, 0);

    lv_obj_t* lbl = lv_label_create(card);
    lv_label_set_text(lbl, "Hukum Gas Ideal (PV = nRT)");
    lv_obj_set_style_text_color(lbl, ThemeManager::getInstance().getColorAccentHover(), 0);

    lv_obj_t* r1 = lv_obj_create(card); lv_obj_remove_style_all(r1); lv_obj_set_size(r1, lv_pct(100), 28); lv_obj_set_flex_flow(r1, LV_FLEX_FLOW_ROW);
    lv_obj_t* l1 = lv_label_create(r1); lv_label_set_text(l1, "P (atm): "); lv_obj_set_width(l1, 100);
    m_taGasP = lv_textarea_create(r1); lv_obj_add_style(m_taGasP, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taGasP, lv_pct(60), 26); lv_textarea_set_text(m_taGasP, "1.0");

    lv_obj_t* r2 = lv_obj_create(card); lv_obj_remove_style_all(r2); lv_obj_set_size(r2, lv_pct(100), 28); lv_obj_set_flex_flow(r2, LV_FLEX_FLOW_ROW);
    lv_obj_t* l2 = lv_label_create(r2); lv_label_set_text(l2, "V (Liter): "); lv_obj_set_width(l2, 100);
    m_taGasV = lv_textarea_create(r2); lv_obj_add_style(m_taGasV, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taGasV, lv_pct(60), 26); lv_textarea_set_text(m_taGasV, "?");

    lv_obj_t* r3 = lv_obj_create(card); lv_obj_remove_style_all(r3); lv_obj_set_size(r3, lv_pct(100), 28); lv_obj_set_flex_flow(r3, LV_FLEX_FLOW_ROW);
    lv_obj_t* l3 = lv_label_create(r3); lv_label_set_text(l3, "n (mol): "); lv_obj_set_width(l3, 100);
    m_taGasN = lv_textarea_create(r3); lv_obj_add_style(m_taGasN, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taGasN, lv_pct(60), 26); lv_textarea_set_text(m_taGasN, "2.0");

    lv_obj_t* r4 = lv_obj_create(card); lv_obj_remove_style_all(r4); lv_obj_set_size(r4, lv_pct(100), 28); lv_obj_set_flex_flow(r4, LV_FLEX_FLOW_ROW);
    lv_obj_t* l4 = lv_label_create(r4); lv_label_set_text(l4, "Suhu: "); lv_obj_set_width(l4, 100);
    m_taGasT = lv_textarea_create(r4); lv_obj_add_style(m_taGasT, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taGasT, lv_pct(35), 26); lv_textarea_set_text(m_taGasT, "25");
    m_dropdownTempUnit = lv_dropdown_create(r4); lv_dropdown_set_options(m_dropdownTempUnit, "°C\nK"); lv_obj_set_size(m_dropdownTempUnit, lv_pct(23), 26);

    lv_obj_t* btn = lv_button_create(card);
    lv_obj_add_style(btn, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btn, lv_pct(100), 32);
    lv_obj_add_event_cb(btn, gasEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lBtn = lv_label_create(btn); lv_label_set_text(lBtn, "Hitung Variabel Gas"); lv_obj_center(lBtn);

    lv_obj_t* resCard = lv_obj_create(parent);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), 100);
    m_labelGasResult = lv_label_create(resCard);
    lv_label_set_text(m_labelGasResult, "Hasil kalkulasi gas ideal akan tampil di sini.");
}

void ChemistryView::buildPHTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 10, 0);

    lv_obj_t* card = lv_obj_create(parent);
    lv_obj_add_style(card, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 6, 0);

    lv_obj_t* lbl = lv_label_create(card);
    lv_label_set_text(lbl, "Kalkulator Derajat Keasaman (pH & pOH)");
    lv_obj_set_style_text_color(lbl, ThemeManager::getInstance().getColorAccentHover(), 0);

    m_dropdownAcidType = lv_dropdown_create(card);
    lv_dropdown_set_options(m_dropdownAcidType, "Asam Kuat\nBasa Kuat\nAsam Lemah (Ka)\nBasa Lemah (Kb)");
    lv_obj_set_size(m_dropdownAcidType, lv_pct(100), 32);

    lv_obj_t* r1 = lv_obj_create(card); lv_obj_remove_style_all(r1); lv_obj_set_size(r1, lv_pct(100), 28); lv_obj_set_flex_flow(r1, LV_FLEX_FLOW_ROW);
    lv_obj_t* l1 = lv_label_create(r1); lv_label_set_text(l1, "Konsentrasi (M): "); lv_obj_set_width(l1, 130);
    m_taConcentration = lv_textarea_create(r1); lv_obj_add_style(m_taConcentration, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taConcentration, lv_pct(55), 26); lv_textarea_set_text(m_taConcentration, "0.01");

    lv_obj_t* r2 = lv_obj_create(card); lv_obj_remove_style_all(r2); lv_obj_set_size(r2, lv_pct(100), 28); lv_obj_set_flex_flow(r2, LV_FLEX_FLOW_ROW);
    lv_obj_t* l2 = lv_label_create(r2); lv_label_set_text(l2, "Valensi / Ka / Kb: "); lv_obj_set_width(l2, 130);
    m_taValenceOrK = lv_textarea_create(r2); lv_obj_add_style(m_taValenceOrK, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taValenceOrK, lv_pct(55), 26); lv_textarea_set_text(m_taValenceOrK, "1");

    lv_obj_t* btn = lv_button_create(card);
    lv_obj_add_style(btn, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btn, lv_pct(100), 32);
    lv_obj_add_event_cb(btn, phEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lBtn = lv_label_create(btn); lv_label_set_text(lBtn, "Hitung pH & pOH"); lv_obj_center(lBtn);

    lv_obj_t* resCard = lv_obj_create(parent);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), 100);
    m_labelPHResult = lv_label_create(resCard);
    lv_label_set_text(m_labelPHResult, "Hasil perhitungan pH akan tampil di sini.");
}
