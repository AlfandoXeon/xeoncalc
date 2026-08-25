#include "GeographyModel.hpp"
#include "SettingsModel.hpp"
#include <cmath>
#include <sstream>
#include <iomanip>

GeographyModel::GeographyModel() {}

static const char* COMPASS_POINTS[] = {
    "U (Utara)", "UTL (Utara Timur Laut)", "TL (Timur Laut)", "TTL (Timur Timur Laut)",
    "T (Timur)", "TTG (Timur Tenggara)", "TG (Tenggara)", "STG (Selatan Tenggara)",
    "S (Selatan)", "SBD (Selatan Barat Daya)", "BD (Barat Daya)", "BBD (Barat Barat Daya)",
    "B (Barat)", "BBL (Barat Barat Laut)", "BL (Barat Laut)", "UBL (Utara Barat Laut)"
};

HaversineResult GeographyModel::calcDistance(const GeoCoordinate& p1, const GeoCoordinate& p2) {
    HaversineResult res;
    constexpr double EARTH_RADIUS_KM = 6371.0088;
    constexpr double PI = 3.14159265358979323846;

    double lat1Rad = p1.latitude * (PI / 180.0);
    double lat2Rad = p2.latitude * (PI / 180.0);
    double dLat = (p2.latitude - p1.latitude) * (PI / 180.0);
    double dLon = (p2.longitude - p1.longitude) * (PI / 180.0);

    double a = std::sin(dLat / 2.0) * std::sin(dLat / 2.0) +
               std::cos(lat1Rad) * std::cos(lat2Rad) *
               std::sin(dLon / 2.0) * std::sin(dLon / 2.0);

    if (a > 1.0) a = 1.0;
    double c = 2.0 * std::atan2(std::sqrt(a), std::sqrt(1.0 - a));

    res.distanceKm = EARTH_RADIUS_KM * c;
    res.distanceMeters = res.distanceKm * 1000.0;
    res.distanceMiles = res.distanceKm * 0.621371;
    res.distanceNauticalMiles = res.distanceKm * 0.539957;

    // Initial Bearing
    double y = std::sin(dLon) * std::cos(lat2Rad);
    double x = std::cos(lat1Rad) * std::sin(lat2Rad) -
               std::sin(lat1Rad) * std::cos(lat2Rad) * std::cos(dLon);
    double bearingRad = std::atan2(y, x);
    double bearingDeg = bearingRad * (180.0 / PI);
    if (bearingDeg < 0.0) bearingDeg += 360.0;

    res.initialBearingDeg = bearingDeg;
    int compassIdx = static_cast<int>(std::round(bearingDeg / 22.5)) % 16;
    res.compassDirection = COMPASS_POINTS[compassIdx];

    return res;
}

MapScaleResult GeographyModel::calcRealDistance(double mapDistCm, long long scaleRatio) {
    MapScaleResult res;
    res.mapDistanceCm = mapDistCm;
    res.scaleRatio = scaleRatio;

    double realDistCm = mapDistCm * static_cast<double>(scaleRatio);
    res.realDistanceMeters = realDistCm / 100.0;
    res.realDistanceKm = realDistCm / 100000.0;
    res.message = "Perhitungan Jarak Sebenarnya Selesai";
    return res;
}

MapScaleResult GeographyModel::calcMapDistance(double realDistKm, long long scaleRatio) {
    MapScaleResult res;
    res.realDistanceKm = realDistKm;
    res.scaleRatio = scaleRatio;

    if (scaleRatio <= 0) {
        res.message = "Skala harus lebih besar dari 0";
        return res;
    }
    double realDistCm = realDistKm * 100000.0;
    res.mapDistanceCm = realDistCm / static_cast<double>(scaleRatio);
    res.realDistanceMeters = realDistKm * 1000.0;
    res.message = "Perhitungan Jarak Peta Selesai";
    return res;
}

MapScaleResult GeographyModel::calcScaleRatio(double mapDistCm, double realDistKm) {
    MapScaleResult res;
    res.mapDistanceCm = mapDistCm;
    res.realDistanceKm = realDistKm;

    if (mapDistCm <= 0.0) {
        res.message = "Jarak pada peta harus > 0";
        return res;
    }
    double realDistCm = realDistKm * 100000.0;
    res.scaleRatio = static_cast<long long>(std::round(realDistCm / mapDistCm));
    res.realDistanceMeters = realDistKm * 1000.0;
    res.message = "Skala adalah 1 : " + std::to_string(res.scaleRatio);
    return res;
}

PolygonAreaResult GeographyModel::calcPolygonArea(const std::vector<GeoCoordinate>& vertices) {
    PolygonAreaResult res;
    if (vertices.size() < 3) {
        res.message = "Dibutuhkan minimal 3 titik koordinat untuk membentuk poligon";
        return res;
    }

    constexpr double EARTH_RADIUS = 6371.0088; // km
    constexpr double PI = 3.14159265358979323846;

    // Spherical polygon area using Girard's formula / Trapezoidal projection
    double total = 0.0;
    size_t n = vertices.size();
    for (size_t i = 0; i < n; ++i) {
        size_t j = (i + 1) % n;
        double lat1 = vertices[i].latitude * (PI / 180.0);
        double lat2 = vertices[j].latitude * (PI / 180.0);
        double lon1 = vertices[i].longitude * (PI / 180.0);
        double lon2 = vertices[j].longitude * (PI / 180.0);
        total += (lon2 - lon1) * (2.0 + std::sin(lat1) + std::sin(lat2));
    }
    total = std::abs(total * (EARTH_RADIUS * EARTH_RADIUS) / 2.0);

    res.areaKm2 = total;
    res.areaHectares = total * 100.0;
    res.areaM2 = total * 1000000.0;
    res.message = "Perhitungan Luas Wilayah Selesai";
    return res;
}

DMSCoordinate GeographyModel::ddToDms(double dd, bool isLatitude) {
    DMSCoordinate dms;
    if (isLatitude) {
        dms.direction = (dd >= 0) ? 'N' : 'S';
    } else {
        dms.direction = (dd >= 0) ? 'E' : 'W';
    }

    double absDd = std::abs(dd);
    dms.degrees = static_cast<int>(std::floor(absDd));
    double remainderMinutes = (absDd - dms.degrees) * 60.0;
    dms.minutes = static_cast<int>(std::floor(remainderMinutes));
    dms.seconds = (remainderMinutes - dms.minutes) * 60.0;

    return dms;
}

double GeographyModel::dmsToDd(const DMSCoordinate& dms) {
    double dd = dms.degrees + (dms.minutes / 60.0) + (dms.seconds / 3600.0);
    if (dms.direction == 'S' || dms.direction == 'W') {
        dd = -dd;
    }
    return dd;
}

std::string GeographyModel::formatDMS(const DMSCoordinate& dms) {
    std::ostringstream ss;
    ss << dms.degrees << "° " << dms.minutes << "' "
       << std::fixed << std::setprecision(2) << dms.seconds << "\" " << dms.direction;
    return ss.str();
}

double GeographyModel::calcSolarTimeOffsetHours(double longitude) {
    return longitude / 15.0;
}

std::string GeographyModel::getEstimatedTimezoneOffset(double longitude) {
    double offset = calcSolarTimeOffsetHours(longitude);
    int roundedHours = static_cast<int>(std::round(offset));
    std::ostringstream ss;
    ss << "UTC" << (roundedHours >= 0 ? "+" : "") << roundedHours;
    return ss.str();
}
