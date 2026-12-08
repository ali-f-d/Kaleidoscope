#include "driver.hpp"

int main(int, char**){
    BinopPrecedence['<'] = 10;
    BinopPrecedence['+'] = 20;
    BinopPrecedence['-'] = 20;
    BinopPrecedence['*'] = 40;

    // prime the first token
    fprintf(stderr, "ready> ");
    getNextToken();

    // run the main interpreter loop
    MainLoop();

    return 0;
}
