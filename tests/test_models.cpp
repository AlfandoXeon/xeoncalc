#include <iostream>
#include <cassert>
#include <cmath>
#include "../src/models/SettingsModel.hpp"
#include "../src/models/StandardCalcModel.hpp"
#include "../src/models/ScientificModel.hpp"
#include "../src/models/ChemistryModel.hpp"
#include "../src/models/PhysicsModel.hpp"
#include "../src/models/GeographyModel.hpp"
#include "../src/models/CurrencyModel.hpp"

int main() {
    std::cout << "========================================\n";
    std::cout << "  Running XeonCalc Comprehensive Tests  \n";
    std::cout << "========================================\n" << std::flush;

    // 1. Standard
    std::cout << "[1/6] Testing Standard Calculator..." << std::flush;
    StandardCalcModel calc;
    calc.inputDigit('5');
    calc.inputOperator("+");
    calc.inputDigit('3');
    calc.inputEquals();
    if (calc.getDisplayValue() != "8") {
        std::cerr << " FAIL: expected 8, got " << calc.getDisplayValue() << "\n";
        return 1;
    }
    std::cout << " PASSED\n" << std::flush;

    // 2. Scientific
    std::cout << "[2/6] Testing Scientific Engine..." << std::flush;
    SettingsModel::getInstance().setAngleUnit(AngleUnit::Degrees);
    double sin30 = ScientificModel::calcSin(30.0);
    if (std::abs(sin30 - 0.5) > 1e-6) {
        std::cerr << " FAIL: sin(30) != 0.5, got " << sin30 << "\n";
        return 1;
    }
    double fact5 = ScientificModel::calcFactorial(5.0);
    if (fact5 != 120.0) {
        std::cerr << " FAIL: 5! != 120, got " << fact5 << "\n";
        return 1;
    }
    std::cout << " PASSED\n" << std::flush;

    // 3. Chemistry
    std::cout << "[3/6] Testing Chemistry Engine..." << std::flush;
    FormulaAnalysisResult h2so4 = ChemistryModel::analyzeFormula("H2SO4");
    if (!h2so4.valid || std::abs(h2so4.molarMass - 98.079) > 0.5) {
        std::cerr << " FAIL: H2SO4 Mr = " << h2so4.molarMass << ", err = " << h2so4.errorMessage << "\n";
        return 1;
    }
    std::cout << " PASSED (H2SO4 Mr=" << h2so4.molarMass << ")\n" << std::flush;

    // 4. Physics
    std::cout << "[4/6] Testing Physics Engine..." << std::flush;
    double f = PhysicsModel::calcForce(10, 2);
    if (f != 20.0) {
        std::cerr << " FAIL: F = " << f << "\n";
        return 1;
    }
    std::cout << " PASSED\n" << std::flush;

    // 5. Geography
    std::cout << "[5/6] Testing Geography Engine..." << std::flush;
    GeoCoordinate jkt{-6.2088, 106.8456};
    GeoCoordinate sby{-7.2575, 112.7521};
    HaversineResult dist = GeographyModel::calcDistance(jkt, sby);
    if (dist.distanceKm < 650.0 || dist.distanceKm > 700.0) {
        std::cerr << " FAIL: Haversine distance = " << dist.distanceKm << "\n";
        return 1;
    }
    std::cout << " PASSED (Jkt-Sby = " << dist.distanceKm << " km)\n" << std::flush;

    // 6. Currency
    std::cout << "[6/6] Testing Currency Engine..." << std::flush;
    double idr = CurrencyModel::getInstance().convert(100.0, "USD", "IDR");
    if (idr < 1000000.0) {
        std::cerr << " FAIL: 100 USD = " << idr << " IDR\n";
        return 1;
    }
    std::cout << " PASSED (100 USD = " << idr << " IDR)\n" << std::flush;

    std::cout << "\n========================================\n";
    std::cout << "  ALL 6 DOMAIN ENGINES PASSED 100%!     \n";
    std::cout << "========================================\n";
    return 0;
}
