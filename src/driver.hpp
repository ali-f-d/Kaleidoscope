#ifndef DERIVER
#define DERIVER

#include "codegen.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Intrinsics.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/Support/raw_ostream.h"
#include <cstdio>
#include <memory>


static void initializeModule() {
    // open a new context and module
    TheContext = std::make_unique<llvm::LLVMContext>();
    TheModule = std::make_unique<llvm::Module>("my cool jit", *TheContext);

    // create a new builder for the module
    Builder = std::make_unique<llvm::IRBuilder<>>(*TheContext);
}

static void HandleDefinition() {
    if(auto fnAST = parseDefinition()) {
        if(auto fnIR = fnAST->codegen()) {
            fprintf(stderr, "Read function definition:");
            fnIR->print(llvm::errs());
            fprintf(stderr, "\n");
        }
    } else {
        // skip token for error recovery
        getNextToken();
    }
}

static void HandleExtern() {
    if(auto protoAST = parsePrototype()) {
        if(auto fnIR = protoAST->codegen()) {
            fprintf(stderr, "Read extern: ");
            fnIR->print(llvm::errs());
            fprintf(stderr, "\n");
        }
    } else {
        // skip token for error recovery
        getNextToken();
    }
}

static void HandleTopLevelExpression() {
    // evaluate a top-level expression into an anonymous function.
    if(auto fnAST = parseTopLevelExpr()) {
        if(auto fnIR = fnAST->codegen()) {
            fprintf(stderr, "Read top-level expression:");
            fnIR->print(llvm::errs());
            fprintf(stderr, "\n");

            // remove the anonymous expression
            fnIR->eraseFromParent();
        }
    } else {
        // skip token for error recovery
        getNextToken();
    }
}

/// top ::= definition | external | expression | ';'
static void MainLoop() {
  while (true) {
    fprintf(stderr, "ready> ");
    switch (CurTok) {
    case tok_eof:
      return;
    case ';': // ignore top-level semicolons.
      getNextToken();
      break;
    case tok_def:
      HandleDefinition();
      break;
    case tok_extern:
      HandleExtern();
      break;
    default:
      HandleTopLevelExpression();
      break;
    }
  }
}

#endif
