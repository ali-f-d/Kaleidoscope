#ifndef HELPER
#define HELPER

#include"ast.hpp"
#include "llvm/IR/DerivedTypes.h"

std::unique_ptr<ExprAST> logError(const char* str) {
    fprintf(stderr, "Error: %s\n", str);
    return nullptr;
}
std::unique_ptr<PrototypeAST> logErrorP(const char* str) {
    logError(str);
    return nullptr;
}
llvm::Value* logErrorV(const char* str) {
    logError(str);
    return nullptr;
}

#endif // HELPER
