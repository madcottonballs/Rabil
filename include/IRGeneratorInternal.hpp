#pragma once

#include "AST.hpp"
#include "Token.hpp"

#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Instructions.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>

#include <memory>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace rabil::detail {

struct fieldMetadata {
    std::string name;
    ValueKind type;
    llvm::Value* defaultValue;
    // .containedKind is used for when a field is an array or ptr
    ValueKind containedKind;
    // .structName is used when the field is a struct reference itself and refers to the name of the struct the field is the type of
    //std::string structName; not in alpha version of structs
    bool usesDefault;
};

struct structMetadata {
    llvm::StructType* structType;
    std::vector<fieldMetadata> fields;
    std::string name;
};




// LLVM's Value only describes the LLVM IR value. ValueKind keeps the source
// language meaning that LLVM's types cannot always distinguish (for example,
// both a string and a user pointer have LLVM type `ptr`)
// TypedValue packages the root llvm::Value* under the field .value (which stores it's own llvm type) and the Rabil type under .kind.
// It also stores extra metadata for array and ptr objects
struct TypedValue {
public:
    llvm::Value* value;
    ValueKind kind;

    // For arrays, this is the kind of each element. For pointers, it is the
    // kind of the value that the pointer refers to.
    ValueKind containedKind = ValueKind::I8;

    // if the type is an array, this is used to know the num of elements. 
    // If the type is a void*, this holds the num of bytes allocated.
    llvm::Value* elementCount = nullptr;
    llvm::ArrayType* arrayType = nullptr;

    // if the type is a ValueKind::Struct, we have to store the name of the struct the object is an instance of.
    // I've decided to add this .structName field insted of reusing the containedKind field because containedKind is a ValueKind enum so it can't be modified to include user-defined types like structs.
    std::string structName;

    // Most LLVM values have an unambiguous scalar kind. This constructor
    // keeps existing arithmetic and LLVM builder code simple; expressions
    // whose source kind is ambiguous (ptr/string, i8/char, and arrays) use
    // the constructor below with an explicit ValueKind.
    TypedValue(llvm::Value* value)
        : value(value), kind(inferKind(value)) {}

    TypedValue(
        llvm::Value* value,
        ValueKind kind,
        ValueKind containedKind = ValueKind::I8
    )
        : value(value), kind(kind), containedKind(containedKind) {}

    // These operators let LLVM builder calls continue to receive the raw
    // llvm::Value* while code can also inspect the source-level kind.
    operator llvm::Value*() const { return value; }
    llvm::Value* operator->() const { return value; }

    // only returns true if the kind is an, i8, i16, i32, or i64
    bool kindIsInteger() {
        return (kind == ValueKind::I8 || kind == ValueKind::I16 || kind == ValueKind::I32 || kind == ValueKind::I64);
    }
private:
    static ValueKind inferKind(llvm::Value* value) {
        llvm::Type* type = value->getType();
        if (type->isIntegerTy(1)) return ValueKind::Bool;
        if (type->isIntegerTy(8)) return ValueKind::I8;
        if (type->isIntegerTy(16)) return ValueKind::I16;
        if (type->isIntegerTy(32)) return ValueKind::I32;
        if (type->isIntegerTy(64)) return ValueKind::I64;
        if (type->isFloatingPointTy()) return ValueKind::Float;
        if (type->isArrayTy()) return ValueKind::Array;
        if (type->isPointerTy()) return ValueKind::Ptr;
        throw std::runtime_error("cannot infer a ValueKind from this LLVM type");
    }
};

class CodeGenerator {
public:
    std::string generate(const Program& program);

private:
    llvm::LLVMContext context;
    llvm::IRBuilder<> builder{context};
    std::unique_ptr<llvm::Module> module;
    std::unordered_map<std::string, llvm::AllocaInst*> variables;
    std::unordered_map<std::string, ValueKind> variableTypes;
    // LLVM uses opaque pointers, so a pointer value does not tell us what it
    // points to. Keep the fixed-size array type beside each array variable.
    std::unordered_map<std::string, llvm::ArrayType*> arrayVariables;
    std::unordered_map<std::string, ValueKind> arrayElementKinds;

    // enter the variable name and recieve the type it's pointing to
    // this data is transferred from the original TypedValue obj into this map upon saving to a var
    // it is then used at every var reference to reconstruct the TypedValue obj
    std::unordered_map<std::string, ValueKind> pointerTargetKinds; 
    // enter the variable name, as long as it's a ptr it should have an entry here and will return the element count
    // this data is transferred from the original TypedValue obj into this map upon saving to a var
    // it is then used at every var reference to reconstruct the TypedValue obj
    std::unordered_map<std::string, llvm::Value*> ptrVarElemCount;

    // metadata for functions
    std::unordered_map<std::string, ValueKind> functionReturnKinds;
    std::unordered_map<std::string, std::vector<FunctionParameterType>> functionParameterTypes;

    // metadata for structs
    std::unordered_map<std::string, structMetadata> structs;

    bool currentBlockIsTerminated() const;
    llvm::FunctionCallee getPrintf();
    llvm::Value* createStringPointer(
        const std::string& value,
        const llvm::Twine& name
    );

    TypedValue generateString(std::string value);

    TypedValue generateExpression(const Expression& expression);
    TypedValue generateCallExpression(const FunctionCallExpression& call);
    TypedValue generateUnaryExpression(const UnaryExpression& unary);
    TypedValue generateBinaryExpression(const BinaryExpression& expression);
    TypedValue generatePrint(const Expression& expression);
    TypedValue generateInputExpression(const InputExpression& definition);
    TypedValue generateTypeOf(const Expression& expression);
    TypedValue generateArrowExpression(const ArrowExpression& definition);
    TypedValue generateDeref(const DerefExpression& definition);
    TypedValue generateMalloc(const MallocExpression& definition);
    TypedValue generateCATS(const Expression& expression);    
    TypedValue generateGEC(const Expression& expression); 
    TypedValue generateIndexedVarExpression(const IndexedVariableExpression& indexedVariable);    
    TypedValue generateNewExpression(const NewExpression& newExpression);   
    TypedValue generateWriteExpression(const WriteExpression* writeExpression);
    TypedValue generateReadExpression(const ReadExpression* definition);
    TypedValue generateCmdExpression(const CmdExpression* definition);
    
    llvm::Function* declareFunction(const FunctionDecStatement& definition, std::string prefix="");
    void generateFunctionBody(const FunctionDecStatement& definition, std::string prefix="");
    llvm::Value* generateStatement(const Statement& statement, llvm::BasicBlock* breakJump = nullptr, llvm::BasicBlock* nextJump = nullptr);
    llvm::Value* generateVariableReassignment(const VariableReassignment* reassignment);
    llvm::Value* generateIndexedVariableReassignment(const IndexedVariableReassignment* definition);
    llvm::Value* generateIf(const IfStatement* definition, llvm::BasicBlock* breakJump, llvm::BasicBlock* nextJump);
    llvm::Value* generateIfElse(const IfElseStatement* definition, llvm::BasicBlock* breakJump, llvm::BasicBlock* nextJump);
    llvm::Value* generateWhile(const WhileStatement* definition);
    llvm::Value* generateUnCondLoop(const UnCondLoopStatement* definition);
    llvm::Value* generateIterativeLoop(const IterativeLoopStatement* definition);
    llvm::Value* generateSpecifiedLoop(const SpecifiedLoopStatement* definition);
    llvm::Value* generateVarDecleration(const VariableDeclaration* declaration);
    llvm::Value* generateBreak(const BreakStatement* breakStatement, llvm::BasicBlock* breakJump);
    llvm::Value* generateNext(const NextStatement* nextStatement, llvm::BasicBlock* nextJump); 
    std::string generateNamespace(const NamespaceStatement& definition, std::string originalNamespace);
    llvm::Value* generateOpenStatement(const OpenStatement* definition);
    void generateStructDef(const StructDefStatement* definition);

    llvm::Type* getFunctionType(const std::string& name);
    ValueKind getValueKind(const std::string& name) const;
    
    llvm::Value* generateCompound(
        const std::string& variableName,
        const Expression& rhsExpression,
        std::string operation
    );
};

} // namespace rabil::detail
