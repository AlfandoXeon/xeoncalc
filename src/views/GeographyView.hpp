#pragma once

#include "../../lvgl/lvgl.h"
#include "../models/GeographyModel.hpp"

class GeographyView {
public:
    GeographyView();
    ~GeographyView() = default;

    lv_obj_t* create(lv_obj_t* parent);

private:
    void buildHaversineTab(lv_obj_t* parent);
    void buildScaleTab(lv_obj_t* parent);
    void buildCoordTab(lv_obj_t* parent);

    static void haversineEventHandler(lv_event_t* e);
    static void scaleEventHandler(lv_event_t* e);
    static void coordEventHandler(lv_event_t* e);

    lv_obj_t* m_container = nullptr;
    lv_obj_t* m_tabview = nullptr;

    // Haversine
    lv_obj_t* m_taLat1 = nullptr;
    lv_obj_t* m_taLon1 = nullptr;
    lv_obj_t* m_taLat2 = nullptr;
    lv_obj_t* m_taLon2 = nullptr;
    lv_obj_t* m_labelHaversineResult = nullptr;

    // Scale
    lv_obj_t* m_dropdownScaleMode = nullptr;
    lv_obj_t* m_taMapDist = nullptr;
    lv_obj_t* m_taScaleVal = nullptr;
    lv_obj_t* m_taRealDist = nullptr;
    lv_obj_t* m_labelScaleResult = nullptr;

    // Coord
    lv_obj_t* m_taDDInput = nullptr;
    lv_obj_t* m_dropdownCoordType = nullptr;
    lv_obj_t* m_taLonForTime = nullptr;
    lv_obj_t* m_labelCoordResult = nullptr;
};
