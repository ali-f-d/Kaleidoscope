#ifndef DERIVER
#define DERIVER

#include "lexer.hpp"
#include "parser.hpp"
#include <cstdio>


static void handleDefinition() {
    if(parseDefinition()) {
        fprintf(stderr, "Parsed a function definition.\n");
    } else {
        // skip token for error recovery
        getNextToken();
    }
}

static void handleExtern() {
    if(parseExtern()) {
        fprintf(stderr, "Parsed an extern\n");
    } else {
        // skip token for error recovery
        getNextToken();
    }
}

static void handleTopLevelExpr() {
    if(parseTopLevelExpr()) {
        fprintf(stderr, "Parsed a top-level expr\n");
    } else {
        // skip token for error recovery
        getNextToken();
    }
}

// top ::= definition | external | expression | ';'
static void MainLoop() {
    while (true) {
        fprintf(stderr, "ready> ");
        switch (CurTok) {
            case tok_eof:
                return;
            case ';':
                getNextToken();
                break;
            case tok_def:
                handleDefinition();
                break;
            case tok_extern:
                handleExtern();
                break;
            default:
                handleTopLevelExpr();
                break;
        }
    }
}

#endif
