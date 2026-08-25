#include "PhysicsModel.hpp"
#include "SettingsModel.hpp"
#include <cmath>
#include <numeric>

PhysicsModel::PhysicsModel() {}

double PhysicsModel::calcGLB(double v, double t) {
    return v * t;
}

double PhysicsModel::calcGLBBSpeed(double v0, double a, double t) {
    return v0 + a * t;
}

double PhysicsModel::calcGLBBDistance(double v0, double a, double t) {
    return v0 * t + 0.5 * a * t * t;
}

double PhysicsModel::calcForce(double mass, double accel) {
    return mass * accel;
}

double PhysicsModel::calcWork(double force, double distance, double angleDeg) {
    constexpr double PI = 3.14159265358979323846;
    double rad = angleDeg * (PI / 180.0);
    return force * distance * std::cos(rad);
}

double PhysicsModel::calcKineticEnergy(double mass, double velocity) {
    return 0.5 * mass * velocity * velocity;
}

double PhysicsModel::calcPotentialEnergy(double mass, double height, double g) {
    return mass * g * height;
}

double PhysicsModel::calcPower(double work, double time) {
    if (time <= 0.0) return 0.0;
    return work / time;
}

double PhysicsModel::calcMomentum(double mass, double velocity) {
    return mass * velocity;
}

double PhysicsModel::calcImpulse(double force, double deltaTime) {
    return force * deltaTime;
}

ParabolaResult PhysicsModel::calcParabola(double v0, double angleDeg, double g) {
    ParabolaResult res;
    if (g <= 0.0) return res;
    constexpr double PI = 3.14159265358979323846;
    double rad = angleDeg * (PI / 180.0);

    res.tPeak = (v0 * std::sin(rad)) / g;
    res.tFlight = 2.0 * res.tPeak;
    res.hMax = (v0 * v0 * std::sin(rad) * std::sin(rad)) / (2.0 * g);
    res.xMax = (v0 * v0 * std::sin(2.0 * rad)) / g;
    return res;
}

double PhysicsModel::calcHeat(double mass, double specificHeat, double deltaT) {
    return mass * specificHeat * deltaT;
}

double PhysicsModel::calcLatentHeat(double mass, double latentHeatConst) {
    return mass * latentHeatConst;
}

AsasBlackResult PhysicsModel::calcAsasBlack(double m1, double c1, double t1,
                                             double m2, double c2, double t2) {
    AsasBlackResult res;
    double denom = m1 * c1 + m2 * c2;
    if (denom <= 0.0) {
        res.message = "Massa dan kalor jenis harus bernilai positif";
        return res;
    }
    res.finalTemp = (m1 * c1 * t1 + m2 * c2 * t2) / denom;
    res.qExchange = std::abs(m1 * c1 * (t1 - res.finalTemp));
    res.message = "Perhitungan Kesetimbangan Termal Selesai";
    return res;
}

double PhysicsModel::calcHydrostaticPressure(double density, double depth, double g) {
    return density * g * depth;
}

double PhysicsModel::calcPascalForce(double f1, double a1, double a2) {
    if (a1 <= 0.0) return 0.0;
    return f1 * (a2 / a1);
}

double PhysicsModel::calcBuoyancy(double fluidDensity, double submergedVolume, double g) {
    return fluidDensity * g * submergedVolume;
}

double PhysicsModel::calcOhmVoltage(double current, double resistance) {
    return current * resistance;
}

double PhysicsModel::calcOhmCurrent(double voltage, double resistance) {
    if (resistance <= 0.0) return 0.0;
    return voltage / resistance;
}

double PhysicsModel::calcOhmResistance(double voltage, double current) {
    if (current <= 0.0) return 0.0;
    return voltage / current;
}

double PhysicsModel::calcElectricPower(double voltage, double current) {
    return voltage * current;
}

double PhysicsModel::calcElectricEnergy(double powerWatts, double timeSeconds) {
    return powerWatts * timeSeconds;
}

double PhysicsModel::calcSeriesResistance(const std::vector<double>& resistors) {
    double total = 0.0;
    for (double r : resistors) total += r;
    return total;
}

double PhysicsModel::calcParallelResistance(const std::vector<double>& resistors) {
    double invSum = 0.0;
    for (double r : resistors) {
        if (r > 0.0) invSum += (1.0 / r);
    }
    if (invSum <= 0.0) return 0.0;
    return 1.0 / invSum;
}

double PhysicsModel::calcCoulombForce(double q1, double q2, double distanceMeters) {
    if (distanceMeters <= 0.0) return 0.0;
    constexpr double K = 8.9875517923e9; // N*m^2/C^2
    return K * std::abs(q1 * q2) / (distanceMeters * distanceMeters);
}

double PhysicsModel::calcWaveSpeed(double wavelength, double frequency) {
    return wavelength * frequency;
}
