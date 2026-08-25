#include "ScientificModel.hpp"
#include "SettingsModel.hpp"
#include <cmath>
#include <sstream>
#include <iomanip>
#include <bitset>
#include <algorithm>

ScientificModel::ScientificModel() {}

double ScientificModel::calcSin(double x) {
    double rad = SettingsModel::getInstance().toRadians(x);
    return std::sin(rad);
}

double ScientificModel::calcCos(double x) {
    double rad = SettingsModel::getInstance().toRadians(x);
    return std::cos(rad);
}

double ScientificModel::calcTan(double x) {
    double rad = SettingsModel::getInstance().toRadians(x);
    return std::tan(rad);
}

double ScientificModel::calcAsin(double x) {
    if (x < -1.0 || x > 1.0) return std::numeric_limits<double>::quiet_NaN();
    double rad = std::asin(x);
    return SettingsModel::getInstance().fromRadians(rad);
}

double ScientificModel::calcAcos(double x) {
    if (x < -1.0 || x > 1.0) return std::numeric_limits<double>::quiet_NaN();
    double rad = std::acos(x);
    return SettingsModel::getInstance().fromRadians(rad);
}

double ScientificModel::calcAtan(double x) {
    double rad = std::atan(x);
    return SettingsModel::getInstance().fromRadians(rad);
}

double ScientificModel::calcSinh(double x) {
    return std::sinh(x);
}

double ScientificModel::calcCosh(double x) {
    return std::cosh(x);
}

double ScientificModel::calcTanh(double x) {
    return std::tanh(x);
}

double ScientificModel::calcLn(double x) {
    if (x <= 0) return std::numeric_limits<double>::quiet_NaN();
    return std::log(x);
}

double ScientificModel::calcLog10(double x) {
    if (x <= 0) return std::numeric_limits<double>::quiet_NaN();
    return std::log10(x);
}

double ScientificModel::calcLog2(double x) {
    if (x <= 0) return std::numeric_limits<double>::quiet_NaN();
    return std::log2(x);
}

double ScientificModel::calcExp(double x) {
    return std::exp(x);
}

double ScientificModel::calcPower10(double x) {
    return std::pow(10.0, x);
}

double ScientificModel::calcPower2(double x) {
    return std::pow(2.0, x);
}

double ScientificModel::calcSqrt(double x) {
    if (x < 0) return std::numeric_limits<double>::quiet_NaN();
    return std::sqrt(x);
}

double ScientificModel::calcCbrt(double x) {
    return std::cbrt(x);
}

double ScientificModel::calcFactorial(double x) {
    if (x < 0 || x > 170 || std::floor(x) != x) return std::numeric_limits<double>::quiet_NaN();
    int n = static_cast<int>(x);
    double res = 1.0;
    for (int i = 2; i <= n; ++i) res *= i;
    return res;
}

double ScientificModel::calcAbs(double x) {
    return std::abs(x);
}

double ScientificModel::calcPower(double base, double exp) {
    return std::pow(base, exp);
}

double ScientificModel::calcNthRoot(double val, double n) {
    if (std::abs(n) < 1e-15) return std::numeric_limits<double>::quiet_NaN();
    if (val < 0 && std::fmod(n, 2.0) != 0.0) {
        return -std::pow(-val, 1.0 / n);
    }
    return std::pow(val, 1.0 / n);
}

double ScientificModel::calcNPr(double n, double r) {
    if (n < 0 || r < 0 || r > n || std::floor(n) != n || std::floor(r) != r) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return calcFactorial(n) / calcFactorial(n - r);
}

double ScientificModel::calcNCr(double n, double r) {
    if (n < 0 || r < 0 || r > n || std::floor(n) != n || std::floor(r) != r) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return calcFactorial(n) / (calcFactorial(r) * calcFactorial(n - r));
}

static long long gcd_ll(long long a, long long b) {
    a = std::abs(a);
    b = std::abs(b);
    while (b) {
        a %= b;
        std::swap(a, b);
    }
    return a;
}

double ScientificModel::calcGcd(double a, double b) {
    long long la = static_cast<long long>(std::round(a));
    long long lb = static_cast<long long>(std::round(b));
    return static_cast<double>(gcd_ll(la, lb));
}

double ScientificModel::calcLcm(double a, double b) {
    long long la = static_cast<long long>(std::round(a));
    long long lb = static_cast<long long>(std::round(b));
    if (la == 0 || lb == 0) return 0.0;
    return static_cast<double>(std::abs(la * lb) / gcd_ll(la, lb));
}

double ScientificModel::calcMod(double a, double b) {
    return std::fmod(a, b);
}

double ScientificModel::calcLogBase(double x, double base) {
    if (x <= 0 || base <= 0 || base == 1.0) return std::numeric_limits<double>::quiet_NaN();
    return std::log(x) / std::log(base);
}

std::string ScientificModel::decToHex(long long val) {
    std::ostringstream ss;
    ss << std::hex << std::uppercase << val;
    return ss.str();
}

std::string ScientificModel::decToBin(long long val) {
    if (val == 0) return "0";
    std::string s;
    unsigned long long uval = static_cast<unsigned long long>(val);
    while (uval > 0) {
        s = ((uval & 1) ? "1" : "0") + s;
        uval >>= 1;
    }
    return s;
}

std::string ScientificModel::decToOct(long long val) {
    std::ostringstream ss;
    ss << std::oct << val;
    return ss.str();
}

long long ScientificModel::parseBase(const std::string& str, int base) {
    try {
        return std::stoll(str, nullptr, base);
    } catch (...) {
        return 0;
    }
}

// Matrix operations
Matrix ScientificModel::matrixAdd(const Matrix& a, const Matrix& b, bool& ok, std::string& err) {
    if (a.rows != b.rows || a.cols != b.cols) {
        ok = false;
        err = "Matrix dimensions must match for addition";
        return a;
    }
    ok = true;
    Matrix res(a.rows, a.cols);
    for (int i = 0; i < a.rows; ++i) {
        for (int j = 0; j < a.cols; ++j) {
            res.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }
    return res;
}

Matrix ScientificModel::matrixSub(const Matrix& a, const Matrix& b, bool& ok, std::string& err) {
    if (a.rows != b.rows || a.cols != b.cols) {
        ok = false;
        err = "Matrix dimensions must match for subtraction";
        return a;
    }
    ok = true;
    Matrix res(a.rows, a.cols);
    for (int i = 0; i < a.rows; ++i) {
        for (int j = 0; j < a.cols; ++j) {
            res.data[i][j] = a.data[i][j] - b.data[i][j];
        }
    }
    return res;
}

Matrix ScientificModel::matrixMul(const Matrix& a, const Matrix& b, bool& ok, std::string& err) {
    if (a.cols != b.rows) {
        ok = false;
        err = "Matrix A cols must equal Matrix B rows";
        return Matrix(a.rows, b.cols);
    }
    ok = true;
    Matrix res(a.rows, b.cols, 0.0);
    for (int i = 0; i < a.rows; ++i) {
        for (int j = 0; j < b.cols; ++j) {
            for (int k = 0; k < a.cols; ++k) {
                res.data[i][j] += a.data[i][k] * b.data[k][j];
            }
        }
    }
    return res;
}

Matrix ScientificModel::matrixScalarMul(const Matrix& a, double k) {
    Matrix res(a.rows, a.cols);
    for (int i = 0; i < a.rows; ++i) {
        for (int j = 0; j < a.cols; ++j) {
            res.data[i][j] = a.data[i][j] * k;
        }
    }
    return res;
}

Matrix ScientificModel::matrixTranspose(const Matrix& a) {
    Matrix res(a.cols, a.rows);
    for (int i = 0; i < a.rows; ++i) {
        for (int j = 0; j < a.cols; ++j) {
            res.data[j][i] = a.data[i][j];
        }
    }
    return res;
}

static double getDet2x2(const std::vector<std::vector<double>>& m) {
    return m[0][0] * m[1][1] - m[0][1] * m[1][0];
}

static double getDet3x3(const std::vector<std::vector<double>>& m) {
    return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
         - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
         + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}

double ScientificModel::matrixDeterminant(const Matrix& a, bool& ok, std::string& err) {
    if (a.rows != a.cols) {
        ok = false;
        err = "Matrix must be square";
        return 0.0;
    }
    ok = true;
    if (a.rows == 1) return a.data[0][0];
    if (a.rows == 2) return getDet2x2(a.data);
    if (a.rows == 3) return getDet3x3(a.data);

    // Generic Gaussian elimination for NxN
    int n = a.rows;
    std::vector<std::vector<double>> mat = a.data;
    double det = 1.0;
    for (int i = 0; i < n; ++i) {
        int pivot = i;
        for (int j = i + 1; j < n; ++j) {
            if (std::abs(mat[j][i]) > std::abs(mat[pivot][i])) {
                pivot = j;
            }
        }
        if (std::abs(mat[pivot][i]) < 1e-12) return 0.0;
        if (pivot != i) {
            std::swap(mat[i], mat[pivot]);
            det = -det;
        }
        det *= mat[i][i];
        for (int j = i + 1; j < n; ++j) {
            double factor = mat[j][i] / mat[i][i];
            for (int k = i; k < n; ++k) {
                mat[j][k] -= factor * mat[i][k];
            }
        }
    }
    return det;
}

Matrix ScientificModel::matrixInverse(const Matrix& a, bool& ok, std::string& err) {
    if (a.rows != a.cols) {
        ok = false;
        err = "Matrix must be square to invert";
        return a;
    }
    int n = a.rows;
    double det = matrixDeterminant(a, ok, err);
    if (!ok || std::abs(det) < 1e-12) {
        ok = false;
        err = "Matrix is singular (det = 0), cannot invert";
        return a;
    }

    if (n == 2) {
        Matrix inv(2, 2);
        inv.data[0][0] = a.data[1][1] / det;
        inv.data[0][1] = -a.data[0][1] / det;
        inv.data[1][0] = -a.data[1][0] / det;
        inv.data[1][1] = a.data[0][0] / det;
        ok = true;
        return inv;
    }

    // Gauss-Jordan elimination for general square matrix
    std::vector<std::vector<double>> aug(n, std::vector<double>(2 * n, 0.0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) aug[i][j] = a.data[i][j];
        aug[i][i + n] = 1.0;
    }

    for (int i = 0; i < n; ++i) {
        int pivot = i;
        for (int j = i + 1; j < n; ++j) {
            if (std::abs(aug[j][i]) > std::abs(aug[pivot][i])) pivot = j;
        }
        if (std::abs(aug[pivot][i]) < 1e-12) {
            ok = false;
            err = "Matrix is singular";
            return a;
        }
        std::swap(aug[i], aug[pivot]);

        double div = aug[i][i];
        for (int j = 0; j < 2 * n; ++j) aug[i][j] /= div;

        for (int j = 0; j < n; ++j) {
            if (j != i) {
                double factor = aug[j][i];
                for (int k = 0; k < 2 * n; ++k) {
                    aug[j][k] -= factor * aug[i][k];
                }
            }
        }
    }

    Matrix res(n, n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            res.data[i][j] = aug[i][j + n];
        }
    }
    ok = true;
    return res;
}

double ScientificModel::matrixTrace(const Matrix& a, bool& ok, std::string& err) {
    if (a.rows != a.cols) {
        ok = false;
        err = "Matrix must be square";
        return 0.0;
    }
    ok = true;
    double tr = 0.0;
    for (int i = 0; i < a.rows; ++i) tr += a.data[i][i];
    return tr;
}

// Vector operations
Vector3D ScientificModel::vectorAdd(const Vector3D& u, const Vector3D& v) {
    return Vector3D(u.x + v.x, u.y + v.y, u.z + v.z);
}

Vector3D ScientificModel::vectorSub(const Vector3D& u, const Vector3D& v) {
    return Vector3D(u.x - v.x, u.y - v.y, u.z - v.z);
}

double ScientificModel::vectorDot(const Vector3D& u, const Vector3D& v) {
    return u.x * v.x + u.y * v.y + u.z * v.z;
}

Vector3D ScientificModel::vectorCross(const Vector3D& u, const Vector3D& v) {
    return Vector3D(
        u.y * v.z - u.z * v.y,
        u.z * v.x - u.x * v.z,
        u.x * v.y - u.y * v.x
    );
}

double ScientificModel::vectorMagnitude(const Vector3D& v) {
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

Vector3D ScientificModel::vectorNormalize(const Vector3D& v, bool& ok) {
    double mag = vectorMagnitude(v);
    if (mag < 1e-12) {
        ok = false;
        return v;
    }
    ok = true;
    return Vector3D(v.x / mag, v.y / mag, v.z / mag);
}

double ScientificModel::vectorAngle(const Vector3D& u, const Vector3D& v, bool& ok) {
    double magU = vectorMagnitude(u);
    double magV = vectorMagnitude(v);
    if (magU < 1e-12 || magV < 1e-12) {
        ok = false;
        return 0.0;
    }
    ok = true;
    double cosTheta = vectorDot(u, v) / (magU * magV);
    if (cosTheta > 1.0) cosTheta = 1.0;
    if (cosTheta < -1.0) cosTheta = -1.0;
    double rad = std::acos(cosTheta);
    return SettingsModel::getInstance().fromRadians(rad);
}

// Equation Solvers
QuadraticResult ScientificModel::solveQuadratic(double a, double b, double c) {
    QuadraticResult res;
    if (std::abs(a) < 1e-14) {
        if (std::abs(b) < 1e-14) {
            res.message = "Bukan persamaan yang valid (a=0, b=0)";
            return res;
        }
        res.hasRealRoots = true;
        res.root1_real = -c / b;
        res.root2_real = res.root1_real;
        res.message = "Persamaan linier (a=0): x = " + SettingsModel::getInstance().formatNumber(res.root1_real);
        return res;
    }

    res.discriminant = b * b - 4.0 * a * c;
    if (res.discriminant >= 0) {
        res.hasRealRoots = true;
        res.root1_real = (-b + std::sqrt(res.discriminant)) / (2.0 * a);
        res.root2_real = (-b - std::sqrt(res.discriminant)) / (2.0 * a);
        res.message = "Akar Nyata (Real Roots)";
    } else {
        res.hasRealRoots = false;
        res.root1_real = -b / (2.0 * a);
        res.root1_imag = std::sqrt(-res.discriminant) / (2.0 * a);
        res.root2_real = res.root1_real;
        res.root2_imag = -res.root1_imag;
        res.message = "Akar Kompleks (Complex Roots)";
    }
    return res;
}

LinearSystem2Result ScientificModel::solveLinear2(double a1, double b1, double c1,
                                                 double a2, double b2, double c2) {
    LinearSystem2Result res;
    double det = a1 * b2 - a2 * b1;
    if (std::abs(det) < 1e-14) {
        res.hasSolution = false;
        res.message = "Sistem tidak memiliki solusi unik (determinan = 0)";
        return res;
    }
    res.hasSolution = true;
    res.x = (c1 * b2 - c2 * b1) / det;
    res.y = (a1 * c2 - a2 * c1) / det;
    res.message = "Solusi Unik Ditemukan";
    return res;
}

LinearSystem3Result ScientificModel::solveLinear3(double a1, double b1, double c1, double d1,
                                                 double a2, double b2, double c2, double d2,
                                                 double a3, double b3, double c3, double d3) {
    LinearSystem3Result res;
    std::vector<std::vector<double>> m = {
        {a1, b1, c1},
        {a2, b2, c2},
        {a3, b3, c3}
    };
    double det = getDet3x3(m);
    if (std::abs(det) < 1e-14) {
        res.hasSolution = false;
        res.message = "Sistem tidak memiliki solusi unik (det = 0)";
        return res;
    }

    std::vector<std::vector<double>> mx = {
        {d1, b1, c1},
        {d2, b2, c2},
        {d3, b3, c3}
    };
    std::vector<std::vector<double>> my = {
        {a1, d1, c1},
        {a2, d2, c2},
        {a3, d3, c3}
    };
    std::vector<std::vector<double>> mz = {
        {a1, b1, d1},
        {a2, b2, d2},
        {a3, b3, d3}
    };

    res.hasSolution = true;
    res.x = getDet3x3(mx) / det;
    res.y = getDet3x3(my) / det;
    res.z = getDet3x3(mz) / det;
    res.message = "Solusi Unik Ditemukan";
    return res;
}
