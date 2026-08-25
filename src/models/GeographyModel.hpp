#pragma once

#include <string>
#include <vector>

struct GeoCoordinate {
    double latitude = 0.0;
    double longitude = 0.0;
};

struct DMSCoordinate {
    int degrees = 0;
    int minutes = 0;
    double seconds = 0.0;
    char direction = 'N'; // N, S, E, W
};

struct HaversineResult {
    double distanceKm = 0.0;
    double distanceMiles = 0.0;
    double distanceNauticalMiles = 0.0;
    double distanceMeters = 0.0;
    double initialBearingDeg = 0.0;
    std::string compassDirection;
};

struct MapScaleResult {
    double mapDistanceCm = 0.0;
    double realDistanceKm = 0.0;
    double realDistanceMeters = 0.0;
    long long scaleRatio = 0;
    std::string message;
};

struct PolygonAreaResult {
    double areaKm2 = 0.0;
    double areaHectares = 0.0;
    double areaM2 = 0.0;
    std::string message;
};

class GeographyModel {
public:
    GeographyModel();

    // Haversine Great-Circle Distance
    static HaversineResult calcDistance(const GeoCoordinate& p1, const GeoCoordinate& p2);

    // Map Scale calculations
    static MapScaleResult calcRealDistance(double mapDistCm, long long scaleRatio);
    static MapScaleResult calcMapDistance(double realDistKm, long long scaleRatio);
    static MapScaleResult calcScaleRatio(double mapDistCm, double realDistKm);

    // Polygon Area on Earth's surface
    static PolygonAreaResult calcPolygonArea(const std::vector<GeoCoordinate>& vertices);

    // Coordinate conversions
    static DMSCoordinate ddToDms(double dd, bool isLatitude);
    static double dmsToDd(const DMSCoordinate& dms);
    static std::string formatDMS(const DMSCoordinate& dms);

    // Solar Time & Timezone offset by longitude
    static double calcSolarTimeOffsetHours(double longitude);
    static std::string getEstimatedTimezoneOffset(double longitude);
};
