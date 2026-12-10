#include "driver.hpp"

int main(int, char**){
    BinopPrecedence['<'] = 10;
    BinopPrecedence['+'] = 20;
    BinopPrecedence['-'] = 20;
    BinopPrecedence['*'] = 40;

    // prime the first token
    fprintf(stderr, "ready> ");
    getNextToken();

    // make the module, which holds all the code.
    initializeModule();

    // run the main interpreter loop
    MainLoop();

    // print out all of the generated code.
    TheModule->print(llvm::errs(), nullptr);

    return 0;
}
