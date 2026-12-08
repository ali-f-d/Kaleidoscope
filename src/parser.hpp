#ifndef PARSER
#define PARSER

#include"lexer.hpp"
#include"ast.hpp"
#include <cstdio>
#include <memory>
#include <memory_resource>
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

std::unique_ptr<ExprAST> parseExpression();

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
                args.push_back(arg);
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

#endif // PARSER
