#include "StandardCalcModel.hpp"
#include "SettingsModel.hpp"
#include <cmath>
#include <sstream>
#include <cctype>
#include <algorithm>

StandardCalcModel::StandardCalcModel() {
    m_currentInput = "0";
    m_expression = "";
    m_isNewNumber = true;
    m_hasEvaluated = false;
}

void StandardCalcModel::inputDigit(char digit) {
    if (m_isNewNumber || m_hasEvaluated) {
        if (m_hasEvaluated) {
            m_expression.clear();
            m_hasEvaluated = false;
        }
        m_currentInput = std::string(1, digit);
        m_isNewNumber = false;
    } else {
        if (m_currentInput == "0") {
            m_currentInput = std::string(1, digit);
        } else {
            m_currentInput += digit;
        }
    }
}

void StandardCalcModel::inputDot() {
    if (m_isNewNumber || m_hasEvaluated) {
        if (m_hasEvaluated) {
            m_expression.clear();
            m_hasEvaluated = false;
        }
        m_currentInput = "0.";
        m_isNewNumber = false;
    } else {
        if (m_currentInput.find('.') == std::string::npos) {
            m_currentInput += ".";
        }
    }
}

void StandardCalcModel::inputOperator(const std::string& op) {
    double currentVal = 0.0;
    try {
        currentVal = std::stod(m_currentInput);
    } catch (...) {
        currentVal = 0.0;
    }

    if (!m_pendingOp.empty() && !m_isNewNumber) {
        performPendingOperation();
    } else {
        m_firstOperand = currentVal;
    }

    m_pendingOp = op;
    m_expression = SettingsModel::getInstance().formatNumber(m_firstOperand) + " " + op;
    m_isNewNumber = true;
    m_hasEvaluated = false;
}

void StandardCalcModel::performPendingOperation() {
    double secondOperand = 0.0;
    try {
        secondOperand = std::stod(m_currentInput);
    } catch (...) {
        secondOperand = 0.0;
    }

    double result = 0.0;
    if (m_pendingOp == "+") {
        result = m_firstOperand + secondOperand;
    } else if (m_pendingOp == "-" || m_pendingOp == "−") {
        result = m_firstOperand - secondOperand;
    } else if (m_pendingOp == "*" || m_pendingOp == "×") {
        result = m_firstOperand * secondOperand;
    } else if (m_pendingOp == "/" || m_pendingOp == "÷") {
        if (std::abs(secondOperand) < 1e-15) {
            m_currentInput = "Cannot divide by zero";
            m_isNewNumber = true;
            m_pendingOp.clear();
            return;
        }
        result = m_firstOperand / secondOperand;
    } else if (m_pendingOp == "%") {
        result = std::fmod(m_firstOperand, secondOperand);
    } else if (m_pendingOp == "^") {
        result = std::pow(m_firstOperand, secondOperand);
    } else {
        result = secondOperand;
    }

    m_firstOperand = result;
    m_currentInput = SettingsModel::getInstance().formatNumber(result);
}

void StandardCalcModel::inputEquals() {
    if (m_pendingOp.empty()) return;

    double secondOperand = 0.0;
    try {
        secondOperand = std::stod(m_currentInput);
    } catch (...) {
        secondOperand = 0.0;
    }

    std::string fullExpr = m_expression + " " + SettingsModel::getInstance().formatNumber(secondOperand) + " =";
    performPendingOperation();

    if (m_currentInput != "Cannot divide by zero") {
        SettingsModel::getInstance().addHistoryItem(fullExpr, m_currentInput, "Standar");
    }

    m_expression = fullExpr;
    m_pendingOp.clear();
    m_isNewNumber = true;
    m_hasEvaluated = true;
}

void StandardCalcModel::inputClear() {
    m_currentInput = "0";
    m_expression.clear();
    m_firstOperand = 0.0;
    m_pendingOp.clear();
    m_isNewNumber = true;
    m_hasEvaluated = false;
}

void StandardCalcModel::inputClearEntry() {
    m_currentInput = "0";
    m_isNewNumber = true;
}

void StandardCalcModel::inputBackspace() {
    if (m_isNewNumber || m_hasEvaluated) return;

    if (m_currentInput.length() > 1) {
        m_currentInput.pop_back();
        if (m_currentInput == "-" || m_currentInput.empty()) {
            m_currentInput = "0";
            m_isNewNumber = true;
        }
    } else {
        m_currentInput = "0";
        m_isNewNumber = true;
    }
}

void StandardCalcModel::inputNegate() {
    if (m_currentInput == "0" || m_currentInput == "Cannot divide by zero") return;

    if (m_currentInput.front() == '-') {
        m_currentInput.erase(0, 1);
    } else {
        m_currentInput = "-" + m_currentInput;
    }
}

void StandardCalcModel::inputPercent() {
    try {
        double val = std::stod(m_currentInput);
        val = val / 100.0;
        m_currentInput = SettingsModel::getInstance().formatNumber(val);
        m_isNewNumber = true;
    } catch (...) {}
}

void StandardCalcModel::inputSquare() {
    try {
        double val = std::stod(m_currentInput);
        double res = val * val;
        m_expression = "sqr(" + SettingsModel::getInstance().formatNumber(val) + ")";
        m_currentInput = SettingsModel::getInstance().formatNumber(res);
        m_isNewNumber = true;
    } catch (...) {}
}

void StandardCalcModel::inputSquareRoot() {
    try {
        double val = std::stod(m_currentInput);
        if (val < 0) {
            m_currentInput = "Invalid Input";
            m_isNewNumber = true;
            return;
        }
        double res = std::sqrt(val);
        m_expression = "√(" + SettingsModel::getInstance().formatNumber(val) + ")";
        m_currentInput = SettingsModel::getInstance().formatNumber(res);
        m_isNewNumber = true;
    } catch (...) {}
}

void StandardCalcModel::inputReciprocal() {
    try {
        double val = std::stod(m_currentInput);
        if (std::abs(val) < 1e-15) {
            m_currentInput = "Cannot divide by zero";
            m_isNewNumber = true;
            return;
        }
        double res = 1.0 / val;
        m_expression = "1/(" + SettingsModel::getInstance().formatNumber(val) + ")";
        m_currentInput = SettingsModel::getInstance().formatNumber(res);
        m_isNewNumber = true;
    } catch (...) {}
}

void StandardCalcModel::memoryClear() {
    m_memoryValue = 0.0;
    m_hasMemory = false;
}

void StandardCalcModel::memoryRecall() {
    if (!m_hasMemory) return;
    m_currentInput = SettingsModel::getInstance().formatNumber(m_memoryValue);
    m_isNewNumber = true;
}

void StandardCalcModel::memoryAdd() {
    try {
        double val = std::stod(m_currentInput);
        m_memoryValue += val;
        m_hasMemory = true;
        m_isNewNumber = true;
    } catch (...) {}
}

void StandardCalcModel::memorySubtract() {
    try {
        double val = std::stod(m_currentInput);
        m_memoryValue -= val;
        m_hasMemory = true;
        m_isNewNumber = true;
    } catch (...) {}
}

void StandardCalcModel::memoryStore() {
    try {
        m_memoryValue = std::stod(m_currentInput);
        m_hasMemory = true;
        m_isNewNumber = true;
    } catch (...) {}
}

std::string StandardCalcModel::getDisplayValue() const {
    return m_currentInput;
}

std::string StandardCalcModel::getExpression() const {
    return m_expression;
}

static int getPrecedence(const std::string& op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/" || op == "%" || op == "×" || op == "÷") return 2;
    if (op == "^") return 3;
    return 0;
}

bool StandardCalcModel::evaluateExpression(const std::string& expr, double& outResult, std::string& outError) {
    std::vector<std::string> tokens;
    std::string currentNum;
    
    // Simple tokenizer
    for (size_t i = 0; i < expr.length(); ++i) {
        char c = expr[i];
        if (std::isspace(c)) continue;
        if (std::isdigit(c) || c == '.') {
            currentNum += c;
        } else {
            if (!currentNum.empty()) {
                tokens.push_back(currentNum);
                currentNum.clear();
            }
            if (c == '-' && (tokens.empty() || tokens.back() == "(" || tokens.back() == "+" || tokens.back() == "-" || tokens.back() == "*" || tokens.back() == "/")) {
                currentNum += '-';
            } else {
                tokens.push_back(std::string(1, c));
            }
        }
    }
    if (!currentNum.empty()) {
        tokens.push_back(currentNum);
    }

    // Shunting-yard to RPN
    std::vector<std::string> rpn;
    std::stack<std::string> opStack;

    for (const auto& token : tokens) {
        if (std::isdigit(token[0]) || (token.length() > 1 && token[0] == '-' && std::isdigit(token[1]))) {
            rpn.push_back(token);
        } else if (token == "(") {
            opStack.push(token);
        } else if (token == ")") {
            while (!opStack.empty() && opStack.top() != "(") {
                rpn.push_back(opStack.top());
                opStack.pop();
            }
            if (!opStack.empty()) opStack.pop(); // Pop '('
        } else {
            int prec = getPrecedence(token);
            while (!opStack.empty() && opStack.top() != "(" && getPrecedence(opStack.top()) >= prec) {
                rpn.push_back(opStack.top());
                opStack.pop();
            }
            opStack.push(token);
        }
    }
    while (!opStack.empty()) {
        rpn.push_back(opStack.top());
        opStack.pop();
    }

    // Evaluate RPN
    std::stack<double> valStack;
    for (const auto& token : rpn) {
        if (std::isdigit(token[0]) || (token.length() > 1 && token[0] == '-' && std::isdigit(token[1]))) {
            valStack.push(std::stod(token));
        } else {
            if (valStack.size() < 2) {
                outError = "Syntax Error";
                return false;
            }
            double b = valStack.top(); valStack.pop();
            double a = valStack.top(); valStack.pop();
            double res = 0.0;
            if (token == "+") res = a + b;
            else if (token == "-") res = a - b;
            else if (token == "*" || token == "×") res = a * b;
            else if (token == "/" || token == "÷") {
                if (std::abs(b) < 1e-15) {
                    outError = "Divide by zero";
                    return false;
                }
                res = a / b;
            } else if (token == "^") res = std::pow(a, b);
            else if (token == "%") res = std::fmod(a, b);
            valStack.push(res);
        }
    }

    if (valStack.size() == 1) {
        outResult = valStack.top();
        return true;
    }
    outError = "Invalid Expression";
    return false;
}
