#ifndef AST
#define AST

#include <algorithm>
#include <memory>
#include <string>
#include <vector>

// base class for all expression nodes
class ExprAST {
public:
    virtual ~ExprAST() = default;
};

// expression class for numeric literals
class NumberExprAST : public ExprAST {
    double val;

public:
    NumberExprAST(double val) : val(val) {};
};

// expression class for referencing a variable
class VariableExprAST : public ExprAST {
    std::string name;

public:
    VariableExprAST(const std::string& name) : name(name) {}
};

// expression class for a binary operator
class BinaryExpAST : public ExprAST {
    char op;
    std::unique_ptr<ExprAST> LHS, RHS;

public:
    BinaryExpAST(char op, std::unique_ptr<ExprAST> LHS,
        std::unique_ptr<ExprAST> RHS)
        : op(op), LHS(std::move(LHS)), RHS(std::move(RHS)) { }
};

// expression class for function calls
class CallExprAST : public ExprAST {
    std::string callee;
    std::vector<std::unique_ptr<ExprAST>> args;

public:
    CallExprAST(const std::string& callee,
        std::vector<std::unique_ptr<ExprAST>> args)
        : callee(callee), args(std::move(args)) {}
};

// prototype of function
class PrototypeAST {
    std::string name;
    std::vector<std::string> args;

public:
    PrototypeAST(const std::string& name,
        std::vector<std::string> args) : name(name), args(std::move(args)) {}

    const std::string& getName() const { return name; }
};

// function definition itself
class FunctionAST {
    std::unique_ptr<PrototypeAST> proto;
    std::unique_ptr<ExprAST> body;

public:
    FunctionAST(std::unique_ptr<PrototypeAST> proto,
        std::unique_ptr<ExprAST> body)
        : proto(std::move(proto)), body(std::move(body)) {}
};
 
#endif
