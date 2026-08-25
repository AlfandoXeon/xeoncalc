#include "ChemistryModel.hpp"
#include "SettingsModel.hpp"
#include <cmath>
#include <cctype>
#include <sstream>
#include <algorithm>
#include <stack>

struct ElementDef {
    const char* symbol;
    const char* name;
    double weight;
};

static const ElementDef PERIODIC_TABLE[] = {
    {"H", "Hydrogen", 1.008},
    {"He", "Helium", 4.0026},
    {"Li", "Lithium", 6.94},
    {"Be", "Beryllium", 9.0122},
    {"B", "Boron", 10.81},
    {"C", "Carbon", 12.011},
    {"N", "Nitrogen", 14.007},
    {"O", "Oxygen", 15.999},
    {"F", "Fluorine", 18.998},
    {"Ne", "Neon", 20.180},
    {"Na", "Sodium", 22.990},
    {"Mg", "Magnesium", 24.305},
    {"Al", "Aluminium", 26.982},
    {"Si", "Silicon", 28.085},
    {"P", "Phosphorus", 30.974},
    {"S", "Sulfur", 32.06},
    {"Cl", "Chlorine", 35.45},
    {"Ar", "Argon", 39.95},
    {"K", "Potassium", 39.098},
    {"Ca", "Calcium", 40.078},
    {"Sc", "Scandium", 44.956},
    {"Ti", "Titanium", 47.867},
    {"V", "Vanadium", 50.942},
    {"Cr", "Chromium", 51.996},
    {"Mn", "Manganese", 54.938},
    {"Fe", "Iron", 55.845},
    {"Co", "Cobalt", 58.933},
    {"Ni", "Nickel", 58.693},
    {"Cu", "Copper", 63.546},
    {"Zn", "Zinc", 65.38},
    {"Ga", "Gallium", 69.723},
    {"Ge", "Germanium", 72.630},
    {"As", "Arsenic", 74.922},
    {"Se", "Selenium", 78.971},
    {"Br", "Bromine", 79.904},
    {"Kr", "Krypton", 83.798},
    {"Rb", "Rubidium", 85.468},
    {"Sr", "Strontium", 87.62},
    {"Y", "Yttrium", 88.906},
    {"Zr", "Zirconium", 91.224},
    {"Nb", "Niobium", 92.906},
    {"Mo", "Molybdenum", 95.95},
    {"Tc", "Technetium", 98.0},
    {"Ru", "Ruthenium", 101.07},
    {"Rh", "Rhodium", 102.91},
    {"Pd", "Palladium", 106.42},
    {"Ag", "Silver", 107.87},
    {"Cd", "Cadmium", 112.41},
    {"In", "Indium", 114.82},
    {"Sn", "Tin", 118.71},
    {"Sb", "Antimony", 121.76},
    {"Te", "Tellurium", 127.60},
    {"I", "Iodine", 126.90},
    {"Xe", "Xenon", 131.29},
    {"Cs", "Caesium", 132.91},
    {"Ba", "Barium", 137.33},
    {"La", "Lanthanum", 138.91},
    {"Ce", "Cerium", 140.12},
    {"Pr", "Praseodymium", 140.91},
    {"Nd", "Neodymium", 144.24},
    {"Pm", "Promethium", 145.0},
    {"Sm", "Samarium", 150.36},
    {"Eu", "Europium", 151.96},
    {"Gd", "Gadolinium", 157.25},
    {"Tb", "Terbium", 158.93},
    {"Dy", "Dysprosium", 162.50},
    {"Ho", "Holmium", 164.93},
    {"Er", "Erbium", 167.26},
    {"Tm", "Thulium", 168.93},
    {"Yb", "Ytterbium", 173.05},
    {"Lu", "Lutetium", 174.97},
    {"Hf", "Hafnium", 178.49},
    {"Ta", "Tantalum", 180.95},
    {"W", "Tungsten", 183.84},
    {"Re", "Rhenium", 186.21},
    {"Os", "Osmium", 190.23},
    {"Ir", "Iridium", 192.22},
    {"Pt", "Platinum", 195.08},
    {"Au", "Gold", 196.97},
    {"Hg", "Mercury", 200.59},
    {"Tl", "Thallium", 204.38},
    {"Pb", "Lead", 207.2},
    {"Bi", "Bismuth", 208.98},
    {"Po", "Polonium", 209.0},
    {"At", "Astatine", 210.0},
    {"Rn", "Radon", 222.0},
    {"Fr", "Francium", 223.0},
    {"Ra", "Radium", 226.0},
    {"Ac", "Actinium", 227.0},
    {"Th", "Thorium", 232.04},
    {"Pa", "Protactinium", 231.04},
    {"U", "Uranium", 238.03},
    {nullptr, nullptr, 0.0}
};

ChemistryModel::ChemistryModel() {}

bool ChemistryModel::getElementInfo(const std::string& symbol, std::string& outName, double& outWeight) {
    for (int i = 0; PERIODIC_TABLE[i].symbol != nullptr; ++i) {
        if (symbol == PERIODIC_TABLE[i].symbol) {
            outName = PERIODIC_TABLE[i].name;
            outWeight = PERIODIC_TABLE[i].weight;
            return true;
        }
    }
    return false;
}

// Parse chemical sub-formula map
static bool parseFormulaPart(const std::string& str, size_t& idx, std::map<std::string, int>& outCounts, std::string& err) {
    std::stack<std::map<std::string, int>> stack;
    stack.push(std::map<std::string, int>());

    while (idx < str.length()) {
        char c = str[idx];
        if (c == '(' || c == '[' || c == '{') {
            idx++;
            stack.push(std::map<std::string, int>());
        } else if (c == ')' || c == ']' || c == '}') {
            idx++;
            if (stack.size() <= 1) {
                err = "Tanda kurung tutup tidak cocok";
                return false;
            }
            // Read multiplier number
            int mult = 0;
            while (idx < str.length() && std::isdigit(str[idx])) {
                mult = mult * 10 + (str[idx] - '0');
                idx++;
            }
            if (mult == 0) mult = 1;

            auto topMap = stack.top();
            stack.pop();
            for (const auto& kv : topMap) {
                stack.top()[kv.first] += kv.second * mult;
            }
        } else if (std::isupper(c)) {
            std::string sym(1, c);
            idx++;
            if (idx < str.length() && std::islower(str[idx])) {
                sym += str[idx];
                idx++;
            }
            std::string name;
            double w;
            if (!ChemistryModel::getElementInfo(sym, name, w)) {
                err = "Unsur tidak dikenal: " + sym;
                return false;
            }
            int count = 0;
            while (idx < str.length() && std::isdigit(str[idx])) {
                count = count * 10 + (str[idx] - '0');
                idx++;
            }
            if (count == 0) count = 1;
            stack.top()[sym] += count;
        } else if (c == '*' || c == '.') {
            // Hydrate separator (e.g. CuSO4.5H2O)
            idx++;
            int hydMult = 0;
            while (idx < str.length() && std::isdigit(str[idx])) {
                hydMult = hydMult * 10 + (str[idx] - '0');
                idx++;
            }
            if (hydMult == 0) hydMult = 1;

            std::map<std::string, int> hydCounts;
            size_t hydIdx = idx;
            if (!parseFormulaPart(str, hydIdx, hydCounts, err)) {
                return false;
            }
            idx = hydIdx;
            for (const auto& kv : hydCounts) {
                stack.top()[kv.first] += kv.second * hydMult;
            }
        } else if (std::isspace(c)) {
            idx++;
        } else {
            err = "Karakter tidak valid dalam formula: ";
            err += c;
            return false;
        }
    }

    if (stack.size() != 1) {
        err = "Tanda kurung buka tidak ditutup";
        return false;
    }

    outCounts = stack.top();
    return true;
}

FormulaAnalysisResult ChemistryModel::analyzeFormula(const std::string& formula) {
    FormulaAnalysisResult res;
    res.formula = formula;
    if (formula.empty()) {
        res.errorMessage = "Formula tidak boleh kosong";
        return res;
    }

    std::map<std::string, int> counts;
    size_t idx = 0;
    std::string err;
    if (!parseFormulaPart(formula, idx, counts, err) || counts.empty()) {
        res.errorMessage = err.empty() ? "Formula tidak valid" : err;
        return res;
    }

    res.valid = true;
    double totalMass = 0.0;

    for (const auto& kv : counts) {
        ElementComposition ec;
        ec.symbol = kv.first;
        ec.count = kv.second;
        getElementInfo(ec.symbol, ec.name, ec.atomicWeight);
        ec.totalMass = ec.count * ec.atomicWeight;
        totalMass += ec.totalMass;
        res.elements.push_back(ec);
    }

    res.molarMass = totalMass;
    for (auto& ec : res.elements) {
        ec.percentage = (ec.totalMass / totalMass) * 100.0;
    }

    return res;
}

double ChemistryModel::calcMolesFromMass(double massGrams, double molarMass) {
    if (molarMass <= 0.0) return 0.0;
    return massGrams / molarMass;
}

double ChemistryModel::calcMassFromMoles(double moles, double molarMass) {
    return moles * molarMass;
}

double ChemistryModel::calcParticles(double moles) {
    constexpr double AVOGADRO = 6.02214076e23;
    return moles * AVOGADRO;
}

double ChemistryModel::calcMolesFromParticles(double particles) {
    constexpr double AVOGADRO = 6.02214076e23;
    return particles / AVOGADRO;
}

double ChemistryModel::calcMolarity(double moles, double volumeLiters) {
    if (volumeLiters <= 0.0) return 0.0;
    return moles / volumeLiters;
}

double ChemistryModel::calcMolesFromMolarity(double molarity, double volumeLiters) {
    return molarity * volumeLiters;
}

DilutionResult ChemistryModel::solveDilution(double m1, double v1, double m2, double v2) {
    DilutionResult res;
    res.m1 = m1; res.v1 = v1; res.m2 = m2; res.v2 = v2;

    int unknownCount = (m1 < 0 ? 1 : 0) + (v1 < 0 ? 1 : 0) + (m2 < 0 ? 1 : 0) + (v2 < 0 ? 1 : 0);
    if (unknownCount != 1) {
        res.message = "Tentukan tepat satu variabel untuk dicari (-1)";
        return res;
    }

    if (m1 < 0) {
        if (v1 <= 0) { res.message = "V1 harus lebih besar dari 0"; return res; }
        res.m1 = (m2 * v2) / v1;
        res.solvedVariable = "M1";
    } else if (v1 < 0) {
        if (m1 <= 0) { res.message = "M1 harus lebih besar dari 0"; return res; }
        res.v1 = (m2 * v2) / m1;
        res.solvedVariable = "V1";
    } else if (m2 < 0) {
        if (v2 <= 0) { res.message = "V2 harus lebih besar dari 0"; return res; }
        res.m2 = (m1 * v1) / v2;
        res.solvedVariable = "M2";
    } else if (v2 < 0) {
        if (m2 <= 0) { res.message = "M2 harus lebih besar dari 0"; return res; }
        res.v2 = (m1 * v1) / m2;
        res.solvedVariable = "V2";
    }

    res.valid = true;
    res.message = "Perhitungan Pengenceran Berhasil";
    return res;
}

IdealGasResult ChemistryModel::solveIdealGas(double p, double v, double n, double t_kelvin) {
    IdealGasResult res;
    res.pressure = p; res.volume = v; res.moles = n; res.temperature = t_kelvin;
    constexpr double R = 0.082057366; // L*atm/(mol*K)

    int unknownCount = (p < 0 ? 1 : 0) + (v < 0 ? 1 : 0) + (n < 0 ? 1 : 0) + (t_kelvin < 0 ? 1 : 0);
    if (unknownCount != 1) {
        res.message = "Tentukan tepat satu variabel untuk dicari (-1)";
        return res;
    }

    if (p < 0) {
        if (v <= 0) { res.message = "Volume harus > 0"; return res; }
        res.pressure = (n * R * t_kelvin) / v;
        res.solvedVariable = "Tekanan (P)";
    } else if (v < 0) {
        if (p <= 0) { res.message = "Tekanan harus > 0"; return res; }
        res.volume = (n * R * t_kelvin) / p;
        res.solvedVariable = "Volume (V)";
    } else if (n < 0) {
        if (t_kelvin <= 0) { res.message = "Suhu harus > 0 Kelvin"; return res; }
        res.moles = (p * v) / (R * t_kelvin);
        res.solvedVariable = "Mol (n)";
    } else if (t_kelvin < 0) {
        if (n <= 0) { res.message = "Mol harus > 0"; return res; }
        res.temperature = (p * v) / (n * R);
        res.solvedVariable = "Suhu (T)";
    }

    res.valid = true;
    res.message = "Perhitungan Gas Ideal Berhasil";
    return res;
}

PHResult ChemistryModel::calcStrongAcidPH(double concentration, int valence) {
    PHResult res;
    if (concentration <= 0.0 || valence <= 0) {
        res.message = "Konsentrasi dan valensi harus > 0";
        return res;
    }
    res.h_conc = concentration * valence;
    res.ph = -std::log10(res.h_conc);
    res.poh = 14.0 - res.ph;
    res.oh_conc = std::pow(10.0, -res.poh);
    res.classification = "Asam Kuat";
    res.valid = true;
    return res;
}

PHResult ChemistryModel::calcStrongBasePH(double concentration, int valence) {
    PHResult res;
    if (concentration <= 0.0 || valence <= 0) {
        res.message = "Konsentrasi dan valensi harus > 0";
        return res;
    }
    res.oh_conc = concentration * valence;
    res.poh = -std::log10(res.oh_conc);
    res.ph = 14.0 - res.poh;
    res.h_conc = std::pow(10.0, -res.ph);
    res.classification = "Basa Kuat";
    res.valid = true;
    return res;
}

PHResult ChemistryModel::calcWeakAcidPH(double concentration, double ka) {
    PHResult res;
    if (concentration <= 0.0 || ka <= 0.0) {
        res.message = "Konsentrasi dan Ka harus > 0";
        return res;
    }
    res.h_conc = std::sqrt(ka * concentration);
    res.ph = -std::log10(res.h_conc);
    res.poh = 14.0 - res.ph;
    res.oh_conc = std::pow(10.0, -res.poh);
    res.classification = "Asam Lemah";
    res.valid = true;
    return res;
}

PHResult ChemistryModel::calcWeakBasePH(double concentration, double kb) {
    PHResult res;
    if (concentration <= 0.0 || kb <= 0.0) {
        res.message = "Konsentrasi dan Kb harus > 0";
        return res;
    }
    res.oh_conc = std::sqrt(kb * concentration);
    res.poh = -std::log10(res.oh_conc);
    res.ph = 14.0 - res.poh;
    res.h_conc = std::pow(10.0, -res.ph);
    res.classification = "Basa Lemah";
    res.valid = true;
    return res;
}

PHResult ChemistryModel::calcPHFromHConc(double hConc) {
    PHResult res;
    if (hConc <= 0.0) {
        res.message = "Konsentrasi [H+] harus > 0";
        return res;
    }
    res.h_conc = hConc;
    res.ph = -std::log10(hConc);
    res.poh = 14.0 - res.ph;
    res.oh_conc = std::pow(10.0, -res.poh);
    if (res.ph < 6.9) res.classification = "Asam";
    else if (res.ph > 7.1) res.classification = "Basa";
    else res.classification = "Netral";
    res.valid = true;
    return res;
}
