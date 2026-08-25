#pragma once

#include <string>
#include <vector>
#include <complex>

struct Matrix {
    int rows = 2;
    int cols = 2;
    std::vector<std::vector<double>> data;

    Matrix(int r = 2, int c = 2, double initial = 0.0) : rows(r), cols(c) {
        data.resize(rows, std::vector<double>(cols, initial));
    }

    static Matrix identity(int n) {
        Matrix m(n, n, 0.0);
        for (int i = 0; i < n; ++i) m.data[i][i] = 1.0;
        return m;
    }
};

struct Vector3D {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    Vector3D(double _x = 0.0, double _y = 0.0, double _z = 0.0) : x(_x), y(_y), z(_z) {}
};

struct QuadraticResult {
    bool hasRealRoots = false;
    double root1_real = 0.0;
    double root1_imag = 0.0;
    double root2_real = 0.0;
    double root2_imag = 0.0;
    double discriminant = 0.0;
    std::string message;
};

struct LinearSystem2Result {
    bool hasSolution = false;
    double x = 0.0;
    double y = 0.0;
    std::string message;
};

struct LinearSystem3Result {
    bool hasSolution = false;
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    std::string message;
};

class ScientificModel {
public:
    ScientificModel();

    // Single operand math functions
    static double calcSin(double x);
    static double calcCos(double x);
    static double calcTan(double x);
    static double calcAsin(double x);
    static double calcAcos(double x);
    static double calcAtan(double x);
    static double calcSinh(double x);
    static double calcCosh(double x);
    static double calcTanh(double x);
    static double calcLn(double x);
    static double calcLog10(double x);
    static double calcLog2(double x);
    static double calcExp(double x);
    static double calcPower10(double x);
    static double calcPower2(double x);
    static double calcSqrt(double x);
    static double calcCbrt(double x);
    static double calcFactorial(double x);
    static double calcAbs(double x);

    // Two operand functions
    static double calcPower(double base, double exp);
    static double calcNthRoot(double val, double n);
    static double calcNPr(double n, double r);
    static double calcNCr(double n, double r);
    static double calcGcd(double a, double b);
    static double calcLcm(double a, double b);
    static double calcMod(double a, double b);
    static double calcLogBase(double x, double base);

    // Base Converter
    static std::string decToHex(long long val);
    static std::string decToBin(long long val);
    static std::string decToOct(long long val);
    static long long parseBase(const std::string& str, int base);

    // Matrix operations
    static Matrix matrixAdd(const Matrix& a, const Matrix& b, bool& ok, std::string& err);
    static Matrix matrixSub(const Matrix& a, const Matrix& b, bool& ok, std::string& err);
    static Matrix matrixMul(const Matrix& a, const Matrix& b, bool& ok, std::string& err);
    static Matrix matrixScalarMul(const Matrix& a, double k);
    static Matrix matrixTranspose(const Matrix& a);
    static double matrixDeterminant(const Matrix& a, bool& ok, std::string& err);
    static Matrix matrixInverse(const Matrix& a, bool& ok, std::string& err);
    static double matrixTrace(const Matrix& a, bool& ok, std::string& err);

    // Vector operations
    static Vector3D vectorAdd(const Vector3D& u, const Vector3D& v);
    static Vector3D vectorSub(const Vector3D& u, const Vector3D& v);
    static double vectorDot(const Vector3D& u, const Vector3D& v);
    static Vector3D vectorCross(const Vector3D& u, const Vector3D& v);
    static double vectorMagnitude(const Vector3D& v);
    static Vector3D vectorNormalize(const Vector3D& v, bool& ok);
    static double vectorAngle(const Vector3D& u, const Vector3D& v, bool& ok);

    // Equation Solvers
    static QuadraticResult solveQuadratic(double a, double b, double c);
    static LinearSystem2Result solveLinear2(double a1, double b1, double c1,
                                            double a2, double b2, double c2);
    static LinearSystem3Result solveLinear3(double a1, double b1, double c1, double d1,
                                            double a2, double b2, double c2, double d2,
                                            double a3, double b3, double c3, double d3);
};
