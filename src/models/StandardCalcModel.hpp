#pragma once

#include <string>
#include <vector>
#include <stack>
#include <functional>

class StandardCalcModel {
public:
    StandardCalcModel();

    // Input handlers
    void inputDigit(char digit);
    void inputDot();
    void inputOperator(const std::string& op);
    void inputEquals();
    void inputClear();
    void inputClearEntry();
    void inputBackspace();
    void inputNegate();
    void inputPercent();
    void inputSquare();
    void inputSquareRoot();
    void inputReciprocal();

    // Memory operations
    void memoryClear();
    void memoryRecall();
    void memoryAdd();
    void memorySubtract();
    void memoryStore();
    bool hasMemory() const { return m_hasMemory; }
    double getMemoryValue() const { return m_memoryValue; }

    // Display getters
    std::string getDisplayValue() const;
    std::string getExpression() const;

    // Expression Evaluator (Shunting-yard algorithm & AST/RPN computation)
    static bool evaluateExpression(const std::string& expr, double& outResult, std::string& outError);

private:
    void commitCurrentEntry();
    void performPendingOperation();

    std::string m_currentInput;
    std::string m_expression;
    double m_firstOperand = 0.0;
    std::string m_pendingOp = "";
    bool m_isNewNumber = true;
    bool m_hasEvaluated = false;

    // Memory
    double m_memoryValue = 0.0;
    bool m_hasMemory = false;
};
