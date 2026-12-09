#ifndef AST
#define AST

#include <memory>
#include <string>
#include <vector>

#include "llvm/IR/DerivedTypes.h"
#include "llvm/IR/LLVMContext.h"

// base class for all expression nodes
class ExprAST {
public:
    virtual ~ExprAST() = default;
    virtual llvm::Value* codegen() = 0;
};

// expression class for numeric literals
class NumberExprAST : public ExprAST {
    double val;

public:
    NumberExprAST(double val) : val(val) {};
    llvm::Value* codegen() override;
};

// expression class for referencing a variable
class VariableExprAST : public ExprAST {
    std::string name;

public:
    VariableExprAST(const std::string& name) : name(name) {}
    llvm::Value* codegen() override;
};

// expression class for a binary operator
class BinaryExprAST : public ExprAST {
    char op;
    std::unique_ptr<ExprAST> LHS, RHS;

public:
    BinaryExprAST(char op, std::unique_ptr<ExprAST> LHS,
        std::unique_ptr<ExprAST> RHS)
        : op(op), LHS(std::move(LHS)), RHS(std::move(RHS)) { }
    llvm::Value* codegen() override;
};

// expression class for function calls
class CallExprAST : public ExprAST {
    std::string callee;
    std::vector<std::unique_ptr<ExprAST>> args;

public:
    CallExprAST(const std::string& callee,
        std::vector<std::unique_ptr<ExprAST>> args)
        : callee(callee), args(std::move(args)) {}
    llvm::Value* codegen() override;
};

// prototype of function
class PrototypeAST {
    std::string name;
    std::vector<std::string> args;

public:
    PrototypeAST(const std::string& name,
        std::vector<std::string> args) : name(name), args(std::move(args)) {}

    llvm::Function* codegen();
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

    llvm::Function* codegen();
};
 
#endif
