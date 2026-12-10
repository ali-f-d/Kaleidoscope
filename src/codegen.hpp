#ifndef CODEGEN
#define CODEGEN

#include"helper.hpp"
#include"ast.hpp"
#include "llvm/ADT/APFloat.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/DerivedTypes.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/Type.h"
#include "llvm/IR/Value.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Verifier.h"
#include <map>
#include <memory>
#include <vector>

static std::unique_ptr<llvm::LLVMContext> TheContext;
static std::unique_ptr<llvm::IRBuilder<>> Builder;
static std::unique_ptr<llvm::Module> TheModule;
static std::map<std::string, llvm::Value*> NamedValues;

llvm::Value* NumberExprAST::codegen() {
    return llvm::ConstantFP::get(*TheContext, llvm::APFloat(this->val));
}

llvm::Value* VariableExprAST::codegen() {
    llvm::Value* v = NamedValues[this->name];
    if(!v)
        logErrorV("Unknown variable name");
    return v;
}

llvm::Value* BinaryExprAST::codegen() {
    llvm::Value* L = this->LHS->codegen();
    llvm::Value* R = this->RHS->codegen();
    if(!L || !R)
        return nullptr;

    switch (this->op) {
    case '+':
        return Builder->CreateFAdd(L, R, "addtmp");
    case '-':
        return Builder->CreateFSub(L, R, "subtmp");
    case '*':
        return Builder->CreateFMul(L, R, "multmp");
    case '<':
        L = Builder->CreateFCmpULT(L, R, "cmptmp");
        // Convert bool 0/1 to double 0.0 or 1.0
        return Builder->CreateUIToFP(L, llvm::Type::getDoubleTy(*TheContext),
                                     "booltmp");
    default:
        return logErrorV("invalid binary operator");
    }
}

llvm::Value* CallExprAST::codegen() {
    // look up the name in the global module table
    llvm::Function* calleeF = TheModule->getFunction(this->callee);
    if(!calleeF)
        return logErrorV("Unknown function referenced");

    // if argument mismatch error
    if(calleeF->arg_size() != this->args.size())
        return logErrorV("Incorrect # arguments passed");
    
    std::vector<llvm::Value*> argsV;
    for(unsigned i = 0, e = this->args.size(); i != e; ++i) {
        argsV.push_back(this->args[i]->codegen());
        if(!argsV.back())
            return nullptr;
    }

    return Builder->CreateCall(calleeF, argsV, "calltmp");
}

llvm::Function* PrototypeAST::codegen() {
    // make the function type: double(double,double) etc.
    std::vector<llvm::Type*> doubles(this->args.size(),
                                     llvm::Type::getDoubleTy(*TheContext));
    llvm::FunctionType* ft =
        llvm::FunctionType::get(llvm::Type::getDoubleTy(*TheContext),
        doubles, false);

    llvm::Function* f =
        llvm::Function::Create(ft, llvm::Function::ExternalLinkage,
                this->name, TheModule.get());
    
    // set names for all arguments.
    unsigned idx = 0;
    for(auto &arg : f->args())
        arg.setName(this->args[idx++]);

    return f;
}

llvm::Function* FunctionAST::codegen() {
    // first: check for an existing function from a previous 'extern' declaration.
    llvm::Function* theFunction = TheModule->getFunction(this->proto->getName());

    if(!theFunction)
        theFunction = this->proto->codegen();

    if(!theFunction)
        return nullptr;
    
    if(!theFunction->empty())
        return (llvm::Function*)logErrorV("Function cannot be redefined.");

    // create a new basic block to start insertion into
    llvm::BasicBlock* bb = llvm::BasicBlock::Create(*TheContext,
            "entry", theFunction);
    Builder->SetInsertPoint(bb);

    // record the function arguments in the NamedValues map
    NamedValues.clear();
    for(auto &arg : theFunction->args())
        NamedValues[std::string(arg.getName())] = &arg;

    if(llvm::Value* retVal = this->body->codegen()) {
        // finish off the function
        Builder->CreateRet(retVal);

        // validate the generated code
        llvm::verifyFunction(*theFunction);

        return theFunction;
    }

    // error reading body
    theFunction->eraseFromParent();
    return nullptr;
}

#endif // CODEGEN
