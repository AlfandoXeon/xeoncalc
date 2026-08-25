#pragma once

#include <string>
#include <vector>

struct ParabolaResult {
    double xMax = 0.0;     // Jarak maksimum (m)
    double hMax = 0.0;     // Ketinggian maksimum (m)
    double tFlight = 0.0;  // Waktu total melayang (s)
    double tPeak = 0.0;    // Waktu mencapai puncak (s)
};

struct AsasBlackResult {
    double finalTemp = 0.0; // Suhu akhir campuran (deg C)
    double qExchange = 0.0; // Kalor yang berpindah (J)
    std::string message;
};

class PhysicsModel {
public:
    PhysicsModel();

    // Mechanics & Kinematics
    static double calcGLB(double v, double t);
    static double calcGLBBSpeed(double v0, double a, double t);
    static double calcGLBBDistance(double v0, double a, double t);
    static double calcForce(double mass, double accel);
    static double calcWork(double force, double distance, double angleDeg = 0.0);
    static double calcKineticEnergy(double mass, double velocity);
    static double calcPotentialEnergy(double mass, double height, double g = 9.80665);
    static double calcPower(double work, double time);
    static double calcMomentum(double mass, double velocity);
    static double calcImpulse(double force, double deltaTime);
    static ParabolaResult calcParabola(double v0, double angleDeg, double g = 9.80665);

    // Thermodynamics & Fluids
    static double calcHeat(double mass, double specificHeat, double deltaT);
    static double calcLatentHeat(double mass, double latentHeatConst);
    static AsasBlackResult calcAsasBlack(double m1, double c1, double t1,
                                         double m2, double c2, double t2);
    static double calcHydrostaticPressure(double density, double depth, double g = 9.80665);
    static double calcPascalForce(double f1, double a1, double a2);
    static double calcBuoyancy(double fluidDensity, double submergedVolume, double g = 9.80665);

    // Electricity & Waves
    static double calcOhmVoltage(double current, double resistance);
    static double calcOhmCurrent(double voltage, double resistance);
    static double calcOhmResistance(double voltage, double current);
    static double calcElectricPower(double voltage, double current);
    static double calcElectricEnergy(double powerWatts, double timeSeconds);
    static double calcSeriesResistance(const std::vector<double>& resistors);
    static double calcParallelResistance(const std::vector<double>& resistors);
    static double calcCoulombForce(double q1, double q2, double distanceMeters);
    static double calcWaveSpeed(double wavelength, double frequency);
};
