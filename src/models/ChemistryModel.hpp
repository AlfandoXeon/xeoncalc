#pragma once

#include <string>
#include <vector>
#include <map>

struct ElementComposition {
    std::string symbol;
    std::string name;
    int count = 0;
    double atomicWeight = 0.0;
    double totalMass = 0.0;
    double percentage = 0.0;
};

struct FormulaAnalysisResult {
    bool valid = false;
    std::string formula;
    double molarMass = 0.0;
    std::vector<ElementComposition> elements;
    std::string errorMessage;
};

struct DilutionResult {
    bool valid = false;
    double m1 = 0.0;
    double v1 = 0.0;
    double m2 = 0.0;
    double v2 = 0.0;
    std::string solvedVariable;
    std::string message;
};

struct IdealGasResult {
    bool valid = false;
    double pressure = 0.0;    // atm
    double volume = 0.0;      // Liters
    double moles = 0.0;       // mol
    double temperature = 0.0; // Kelvin
    std::string solvedVariable;
    std::string message;
};

struct PHResult {
    bool valid = false;
    double ph = 0.0;
    double poh = 0.0;
    double h_conc = 0.0;
    double oh_conc = 0.0;
    std::string classification; // Asam Kuat / Basa / Netral
    std::string message;
};

class ChemistryModel {
public:
    ChemistryModel();

    // Molar Mass & Formula Analysis
    static FormulaAnalysisResult analyzeFormula(const std::string& formula);

    // Periodic Table Lookup
    static bool getElementInfo(const std::string& symbol, std::string& outName, double& outWeight);

    // Stoichiometry
    static double calcMolesFromMass(double massGrams, double molarMass);
    static double calcMassFromMoles(double moles, double molarMass);
    static double calcParticles(double moles);
    static double calcMolesFromParticles(double particles);
    static double calcMolarity(double moles, double volumeLiters);
    static double calcMolesFromMolarity(double molarity, double volumeLiters);

    // Solution Dilution (M1*V1 = M2*V2)
    // Pass -1 for the target variable to solve for
    static DilutionResult solveDilution(double m1, double v1, double m2, double v2);

    // Ideal Gas (PV = nRT, R = 0.0820574 L*atm/(mol*K))
    // Pass -1 for the target variable to solve for
    static IdealGasResult solveIdealGas(double p, double v, double n, double t_kelvin);

    // pH and pOH calculations
    static PHResult calcStrongAcidPH(double concentration, int valence = 1);
    static PHResult calcStrongBasePH(double concentration, int valence = 1);
    static PHResult calcWeakAcidPH(double concentration, double ka);
    static PHResult calcWeakBasePH(double concentration, double kb);
    static PHResult calcPHFromHConc(double hConc);
};
