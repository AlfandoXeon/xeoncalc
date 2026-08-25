#include "GeographyView.hpp"
#include "ThemeManager.hpp"
#include "../models/SettingsModel.hpp"
#include <sstream>
#include <iomanip>

GeographyView::GeographyView() {}

void GeographyView::haversineEventHandler(lv_event_t* e) {
    GeographyView* self = static_cast<GeographyView*>(lv_event_get_user_data(e));
    if (!self) return;

    auto parse = [](lv_obj_t* ta) -> double {
        if (!ta) return 0.0;
        const char* t = lv_textarea_get_text(ta);
        try { return (t && *t) ? std::stod(t) : 0.0; } catch (...) { return 0.0; }
    };

    GeoCoordinate p1{parse(self->m_taLat1), parse(self->m_taLon1)};
    GeoCoordinate p2{parse(self->m_taLat2), parse(self->m_taLon2)};

    HaversineResult res = GeographyModel::calcDistance(p1, p2);
    std::ostringstream ss;
    ss << "Jarak Haversine (Great-Circle Distance):\n";
    ss << "- Jarak: " << SettingsModel::getInstance().formatNumber(res.distanceKm, 3) << " km ("
       << SettingsModel::getInstance().formatNumber(res.distanceMiles, 3) << " mil / "
       << SettingsModel::getInstance().formatNumber(res.distanceNauticalMiles, 3) << " NM)\n";
    ss << "- Azimuth Awal: " << SettingsModel::getInstance().formatNumber(res.initialBearingDeg, 2) << "°\n";
    ss << "- Arah Mata Angin: " << res.compassDirection;

    if (self->m_labelHaversineResult) {
        lv_label_set_text(self->m_labelHaversineResult, ss.str().c_str());
    }
}

void GeographyView::scaleEventHandler(lv_event_t* e) {
    GeographyView* self = static_cast<GeographyView*>(lv_event_get_user_data(e));
    if (!self) return;

    auto parse = [](lv_obj_t* ta) -> double {
        if (!ta) return 0.0;
        const char* t = lv_textarea_get_text(ta);
        try { return (t && *t) ? std::stod(t) : 0.0; } catch (...) { return 0.0; }
    };

    int mode = self->m_dropdownScaleMode ? lv_dropdown_get_selected(self->m_dropdownScaleMode) : 0;
    double mapCm = parse(self->m_taMapDist);
    long long scaleRatio = static_cast<long long>(parse(self->m_taScaleVal));
    double realKm = parse(self->m_taRealDist);

    std::ostringstream ss;
    if (mode == 0) { // Cari JS
        MapScaleResult res = GeographyModel::calcRealDistance(mapCm, scaleRatio);
        ss << "Jarak Sebenarnya (JS):\n";
        ss << "- " << SettingsModel::getInstance().formatNumber(res.realDistanceKm, 4) << " km\n";
        ss << "- " << SettingsModel::getInstance().formatNumber(res.realDistanceMeters, 2) << " meter\n";
        ss << "Rumus: JS = JP x S = " << mapCm << " cm x " << scaleRatio;
    } else if (mode == 1) { // Cari JP
        MapScaleResult res = GeographyModel::calcMapDistance(realKm, scaleRatio);
        ss << "Jarak Pada Peta (JP):\n";
        ss << "- " << SettingsModel::getInstance().formatNumber(res.mapDistanceCm, 3) << " cm\n";
        ss << "Rumus: JP = JS / S = " << realKm << " km / " << scaleRatio;
    } else if (mode == 2) { // Cari Skala
        MapScaleResult res = GeographyModel::calcScaleRatio(mapCm, realKm);
        ss << "Rasio Skala Peta:\n";
        ss << "1 : " << res.scaleRatio << "\n";
        ss << "Rumus: S = JS / JP";
    }

    if (self->m_labelScaleResult) {
        lv_label_set_text(self->m_labelScaleResult, ss.str().c_str());
    }
}

void GeographyView::coordEventHandler(lv_event_t* e) {
    GeographyView* self = static_cast<GeographyView*>(lv_event_get_user_data(e));
    if (!self) return;

    auto parse = [](lv_obj_t* ta) -> double {
        if (!ta) return 0.0;
        const char* t = lv_textarea_get_text(ta);
        try { return (t && *t) ? std::stod(t) : 0.0; } catch (...) { return 0.0; }
    };

    double dd = parse(self->m_taDDInput);
    bool isLat = (self->m_dropdownCoordType && lv_dropdown_get_selected(self->m_dropdownCoordType) == 0);
    double lon = parse(self->m_taLonForTime);

    DMSCoordinate dms = GeographyModel::ddToDms(dd, isLat);
    double solarHours = GeographyModel::calcSolarTimeOffsetHours(lon);
    std::string tzEst = GeographyModel::getEstimatedTimezoneOffset(lon);

    std::ostringstream ss;
    ss << "Konversi Koordinat:\n";
    ss << "Desimal: " << dd << "° -> DMS: " << GeographyModel::formatDMS(dms) << "\n\n";
    ss << "Waktu Berdasarkan Bujur (" << lon << "° E/W):\n";
    ss << "- Offset Waktu Matahari: " << SettingsModel::getInstance().formatNumber(solarHours, 2) << " jam dari Greenwich\n";
    ss << "- Estimasi Zona Waktu: " << tzEst;

    if (self->m_labelCoordResult) {
        lv_label_set_text(self->m_labelCoordResult, ss.str().c_str());
    }
}

lv_obj_t* GeographyView::create(lv_obj_t* parent) {
    m_container = lv_obj_create(parent);
    lv_obj_remove_style_all(m_container);
    lv_obj_set_size(m_container, lv_pct(100), lv_pct(100));

    m_tabview = lv_tabview_create(m_container);
    lv_tabview_set_tab_bar_position(m_tabview, LV_DIR_TOP);
    lv_tabview_set_tab_bar_size(m_tabview, 40);

    lv_obj_t* tab1 = lv_tabview_add_tab(m_tabview, "Jarak Haversine");
    lv_obj_t* tab2 = lv_tabview_add_tab(m_tabview, "Skala Peta");
    lv_obj_t* tab3 = lv_tabview_add_tab(m_tabview, "Koordinat & Waktu");

    buildHaversineTab(tab1);
    buildScaleTab(tab2);
    buildCoordTab(tab3);

    return m_container;
}

void GeographyView::buildHaversineTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 8, 0);

    lv_obj_t* card = lv_obj_create(parent);
    lv_obj_add_style(card, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 6, 0);

    lv_obj_t* lbl = lv_label_create(card);
    lv_label_set_text(lbl, "Hitung Jarak Dua Titik Koordinat GPS");
    lv_obj_set_style_text_color(lbl, ThemeManager::getInstance().getColorAccentHover(), 0);

    // Point 1
    lv_obj_t* r1 = lv_obj_create(card); lv_obj_remove_style_all(r1); lv_obj_set_size(r1, lv_pct(100), 28); lv_obj_set_flex_flow(r1, LV_FLEX_FLOW_ROW);
    lv_obj_t* l1 = lv_label_create(r1); lv_label_set_text(l1, "Titik 1 (Lat, Lon): "); lv_obj_set_width(l1, 130);
    m_taLat1 = lv_textarea_create(r1); lv_obj_add_style(m_taLat1, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taLat1, lv_pct(26), 26); lv_textarea_set_text(m_taLat1, "-6.2088");
    m_taLon1 = lv_textarea_create(r1); lv_obj_add_style(m_taLon1, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taLon1, lv_pct(26), 26); lv_textarea_set_text(m_taLon1, "106.8456");

    // Point 2
    lv_obj_t* r2 = lv_obj_create(card); lv_obj_remove_style_all(r2); lv_obj_set_size(r2, lv_pct(100), 28); lv_obj_set_flex_flow(r2, LV_FLEX_FLOW_ROW);
    lv_obj_t* l2 = lv_label_create(r2); lv_label_set_text(l2, "Titik 2 (Lat, Lon): "); lv_obj_set_width(l2, 130);
    m_taLat2 = lv_textarea_create(r2); lv_obj_add_style(m_taLat2, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taLat2, lv_pct(26), 26); lv_textarea_set_text(m_taLat2, "-7.2575");
    m_taLon2 = lv_textarea_create(r2); lv_obj_add_style(m_taLon2, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taLon2, lv_pct(26), 26); lv_textarea_set_text(m_taLon2, "112.7521");

    lv_obj_t* btn = lv_button_create(card);
    lv_obj_add_style(btn, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btn, lv_pct(100), 32);
    lv_obj_add_event_cb(btn, haversineEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lBtn = lv_label_create(btn); lv_label_set_text(lBtn, "Hitung Jarak & Azimuth"); lv_obj_center(lBtn);

    lv_obj_t* resCard = lv_obj_create(parent);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), 110);
    m_labelHaversineResult = lv_label_create(resCard);
    lv_label_set_text(m_labelHaversineResult, "Hasil perhitungan jarak Haversine akan tampil di sini.");
}

void GeographyView::buildScaleTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 8, 0);

    lv_obj_t* card = lv_obj_create(parent);
    lv_obj_add_style(card, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 6, 0);

    lv_obj_t* lbl = lv_label_create(card);
    lv_label_set_text(lbl, "Kalkulator Skala Peta (JS, JP, S)");
    lv_obj_set_style_text_color(lbl, ThemeManager::getInstance().getColorAccentHover(), 0);

    m_dropdownScaleMode = lv_dropdown_create(card);
    lv_dropdown_set_options(m_dropdownScaleMode, "Cari Jarak Sebenarnya (JS)\nCari Jarak Peta (JP)\nCari Rasio Skala (S)");
    lv_obj_set_size(m_dropdownScaleMode, lv_pct(100), 32);

    lv_obj_t* r1 = lv_obj_create(card); lv_obj_remove_style_all(r1); lv_obj_set_size(r1, lv_pct(100), 28); lv_obj_set_flex_flow(r1, LV_FLEX_FLOW_ROW);
    lv_obj_t* l1 = lv_label_create(r1); lv_label_set_text(l1, "Jarak Peta (cm): "); lv_obj_set_width(l1, 140);
    m_taMapDist = lv_textarea_create(r1); lv_obj_add_style(m_taMapDist, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taMapDist, lv_pct(50), 26); lv_textarea_set_text(m_taMapDist, "5");

    lv_obj_t* r2 = lv_obj_create(card); lv_obj_remove_style_all(r2); lv_obj_set_size(r2, lv_pct(100), 28); lv_obj_set_flex_flow(r2, LV_FLEX_FLOW_ROW);
    lv_obj_t* l2 = lv_label_create(r2); lv_label_set_text(l2, "Skala (1 : x): "); lv_obj_set_width(l2, 140);
    m_taScaleVal = lv_textarea_create(r2); lv_obj_add_style(m_taScaleVal, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taScaleVal, lv_pct(50), 26); lv_textarea_set_text(m_taScaleVal, "500000");

    lv_obj_t* r3 = lv_obj_create(card); lv_obj_remove_style_all(r3); lv_obj_set_size(r3, lv_pct(100), 28); lv_obj_set_flex_flow(r3, LV_FLEX_FLOW_ROW);
    lv_obj_t* l3 = lv_label_create(r3); lv_label_set_text(l3, "Jarak Asli (km): "); lv_obj_set_width(l3, 140);
    m_taRealDist = lv_textarea_create(r3); lv_obj_add_style(m_taRealDist, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taRealDist, lv_pct(50), 26); lv_textarea_set_text(m_taRealDist, "25");

    lv_obj_t* btn = lv_button_create(card);
    lv_obj_add_style(btn, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btn, lv_pct(100), 32);
    lv_obj_add_event_cb(btn, scaleEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lBtn = lv_label_create(btn); lv_label_set_text(lBtn, "Hitung Skala Peta"); lv_obj_center(lBtn);

    lv_obj_t* resCard = lv_obj_create(parent);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), 100);
    m_labelScaleResult = lv_label_create(resCard);
    lv_label_set_text(m_labelScaleResult, "Hasil kalkulasi skala akan tampil di sini.");
}

void GeographyView::buildCoordTab(lv_obj_t* parent) {
    lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(parent, 10, 0);
    lv_obj_set_style_pad_row(parent, 8, 0);

    lv_obj_t* card = lv_obj_create(parent);
    lv_obj_add_style(card, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(card, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 6, 0);

    lv_obj_t* lbl = lv_label_create(card);
    lv_label_set_text(lbl, "Konversi Format Koordinat & Waktu Garis Bujur");
    lv_obj_set_style_text_color(lbl, ThemeManager::getInstance().getColorAccentHover(), 0);

    lv_obj_t* r1 = lv_obj_create(card); lv_obj_remove_style_all(r1); lv_obj_set_size(r1, lv_pct(100), 28); lv_obj_set_flex_flow(r1, LV_FLEX_FLOW_ROW);
    lv_obj_t* l1 = lv_label_create(r1); lv_label_set_text(l1, "Derajat Desimal: "); lv_obj_set_width(l1, 130);
    m_taDDInput = lv_textarea_create(r1); lv_obj_add_style(m_taDDInput, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taDDInput, lv_pct(32), 26); lv_textarea_set_text(m_taDDInput, "-6.2088");
    m_dropdownCoordType = lv_dropdown_create(r1); lv_dropdown_set_options(m_dropdownCoordType, "Lintang (Lat)\nBujur (Lon)"); lv_obj_set_size(m_dropdownCoordType, lv_pct(26), 26);

    lv_obj_t* r2 = lv_obj_create(card); lv_obj_remove_style_all(r2); lv_obj_set_size(r2, lv_pct(100), 28); lv_obj_set_flex_flow(r2, LV_FLEX_FLOW_ROW);
    lv_obj_t* l2 = lv_label_create(r2); lv_label_set_text(l2, "Garis Bujur (°): "); lv_obj_set_width(l2, 130);
    m_taLonForTime = lv_textarea_create(r2); lv_obj_add_style(m_taLonForTime, ThemeManager::getInstance().getInputStyle(), 0); lv_obj_set_size(m_taLonForTime, lv_pct(58), 26); lv_textarea_set_text(m_taLonForTime, "106.8456");

    lv_obj_t* btn = lv_button_create(card);
    lv_obj_add_style(btn, ThemeManager::getInstance().getBtnAccentStyle(), 0);
    lv_obj_set_size(btn, lv_pct(100), 32);
    lv_obj_add_event_cb(btn, coordEventHandler, LV_EVENT_CLICKED, this);
    lv_obj_t* lBtn = lv_label_create(btn); lv_label_set_text(lBtn, "Konversi & Hitung Waktu Bujur"); lv_obj_center(lBtn);

    lv_obj_t* resCard = lv_obj_create(parent);
    lv_obj_add_style(resCard, ThemeManager::getInstance().getCardStyle(), 0);
    lv_obj_set_size(resCard, lv_pct(100), 110);
    m_labelCoordResult = lv_label_create(resCard);
    lv_label_set_text(m_labelCoordResult, "Hasil konversi koordinat akan tampil di sini.");
}
