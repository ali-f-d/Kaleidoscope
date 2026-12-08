#ifndef PARSER
#define PARSER

#include"lexer.hpp"
#include"ast.hpp"
#include <cctype>
#include <cstdio>
#include <map>
#include <memory>
#include <memory_resource>
#include <regex>
#include <string>
#include <utility>
#include <vector>

static int CurTok;
static int getNextToken() { return CurTok = gettok(); }

std::unique_ptr<ExprAST> logError(const char* str) {
    fprintf(stderr, "Error: %s\n", str);
    return nullptr;
}
std::unique_ptr<PrototypeAST> logErrorP(const char* str) {
    logError(str);
    return nullptr;
}

/// numberexpr ::= number
std::unique_ptr<ExprAST> parseNumberExpr() {
    auto result = std::make_unique<NumberExprAST>(NumVal);
    getNextToken();
    return std::move(result);
}

static std::unique_ptr<ExprAST> parseExpression();

/// parnexpr ::= '(' expression ')'
std::unique_ptr<ExprAST> parseParenExpr() {
    getNextToken(); // eat (.
    auto v = parseExpression();
    if(!v) return nullptr;

    if(CurTok != ')')
        return logError("expected ')'");
    getNextToken(); // eat ).
    return v; // TODO: Why whithout std;:move?
}

/// identifierExpr
///      ::= identifier
///      ::= identifier '(' expression ')'
static std::unique_ptr<ExprAST> parseIdentifierExpr() {
    std::string idName = IdentifierStr;

    getNextToken(); // eat identifier

    if(CurTok != '(')
        return std::make_unique<VariableExprAST>(idName);

    getNextToken(); // eat (
    std::vector<std::unique_ptr<ExprAST>> args;
    if(CurTok != ')') {
        while(true) {
            if(auto arg = parseExpression())
                args.push_back(std::move(arg));
            else
                return nullptr;

            if(CurTok == ')')
                break;

            if(CurTok != ',')
                logError("Expected ')' or ',' in argument list");
            getNextToken();
        }
    }

    getNextToken(); // eat )

    return std::make_unique<CallExprAST>(idName, std::move(args));
}

/// primary
///     ::= identifierexpr
///     ::= numberexpr
///     ::= parenexpr
static std::unique_ptr<ExprAST> parsePrimary() {
    switch (CurTok) {
        default:
            return logError("unknown token when expecting an expression");
        case tok_identifier:
            return parseIdentifierExpr();
        case tok_number:
            return parseNumberExpr();
        case '(':
            return parseParenExpr();
    }
}

static std::map<char, int> BinopPrecedence;

// get the precedence of the pending binary operator token
static int getTokPrecedence() {
    if(!isascii(CurTok))
        return -1;
    
    // check if it's a valid binary operator
    int tokPrec = BinopPrecedence[CurTok];
    if(tokPrec <= 0) return -1;
    return tokPrec;
}

/// binoprhs
///     ::= ('+' primary)*
static std::unique_ptr<ExprAST> parseBinOpRHS(int exprPrec,
                                              std::unique_ptr<ExprAST> LHS) {
    while (true) {
        int tokPrec = getTokPrecedence();

        if(tokPrec < exprPrec)
            return LHS;

        int binOp = CurTok;
        getNextToken(); // eat binop

        // parse RHS
        auto RHS = parsePrimary();
        if(!RHS)
            return nullptr;

        int nextPrec = getTokPrecedence();
        if(tokPrec < nextPrec) {
            RHS = parseBinOpRHS(tokPrec+1, std::move(RHS));

            if(!RHS)
                return nullptr;
        }
        
        // merge LHS/RHS
        LHS = std::make_unique<BinaryExpAST>(binOp, std::move(LHS),
            std::move(RHS));
    }
}

/// expression
///     ::= primary binoprhs
static std::unique_ptr<ExprAST> parseExpression() {
    auto LHS = parsePrimary();
    if(!LHS)
        return nullptr;

    return parseBinOpRHS(0, std::move(LHS));
}

/// prototype
///     ::= id '(' id* ')'
static std::unique_ptr<PrototypeAST> parsePrototype() {
    if(CurTok != tok_identifier)
        return logErrorP("Expected function name in prototype");

    std::string fnName = IdentifierStr;
    getNextToken();

    if(CurTok != '(')
        return logErrorP("Expected '(' in prototype");

    // read the list of argument names
    std::vector<std::string> argNames;
    while (getNextToken() == tok_identifier)
        argNames.push_back(IdentifierStr);
    if(CurTok != ')')
        logErrorP("Expected ')' in prototype");

    getNextToken(); // eat )
    
    return std::make_unique<PrototypeAST>(fnName, argNames);
}

// definition ::= 'def' prototype expression
static std::unique_ptr<FunctionAST> parseDefinition() {
    getNextToken(); // eat 'def'
    auto proto = parsePrototype();
    if(!proto) return nullptr;

    if(auto e = parseExpression())
        return std::make_unique<FunctionAST>(std::move(proto), std::move(e));

    return nullptr;
}

// external ::= 'extern' prototype
static std::unique_ptr<PrototypeAST> parseExtern() {
    getNextToken(); // eat 'extern'
    return parsePrototype();
}

// toplevelexpr ::= expression
static std::unique_ptr<FunctionAST> parseTopLevelExpr() {
    if(auto e = parseExpression()) {
        // make an anonymous proto
        auto proto = std::make_unique<PrototypeAST>("__anon_expr", std::vector<std::string>());
        return std::make_unique<FunctionAST>(std::move(proto), std::move(e));
    }
    return nullptr;
}

#endif // PARSER
