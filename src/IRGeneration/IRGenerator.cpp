#include "IRGenerator.hpp"
#include "IRGeneratorInternal.hpp"

#include <llvm/IR/Verifier.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/TargetParser/Host.h>
#include <llvm/TargetParser/Triple.h>

#include <stdexcept>

namespace rabil::detail {

bool CodeGenerator::currentBlockIsTerminated() const {
    const llvm::BasicBlock* block = builder.GetInsertBlock();
    return !block->empty() && block->back().isTerminator();
}

llvm::FunctionCallee CodeGenerator::getPrintf() {
    llvm::FunctionType* printfType = llvm::FunctionType::get(
        builder.getInt32Ty(),
        {builder.getPtrTy()},
        true
    );
    return module->getOrInsertFunction("printf", printfType);
}

llvm::Value* CodeGenerator::createStringPointer(
    const std::string& value,
    const llvm::Twine& name
) {
    llvm::GlobalVariable* global = builder.CreateGlobalString(value, name);
    return builder.CreateInBoundsGEP(
        global->getValueType(),
        global,
        {builder.getInt32(0), builder.getInt32(0)},
        name + "ptr"
    );
}

llvm::Type* CodeGenerator::getFunctionType(const std::string& name) {
    if (name == "i8") return builder.getInt8Ty();
    if (name == "i16") return builder.getInt16Ty();
    if (name == "i32") return builder.getInt32Ty();
    if (name == "i64") return builder.getInt64Ty();
    if (name == "u8") return builder.getInt8Ty();
    if (name == "u16") return builder.getInt16Ty();
    if (name == "u32") return builder.getInt32Ty();
    if (name == "u64") return builder.getInt64Ty();
    if (name == "float") return builder.getDoubleTy();
    if (name == "string") return builder.getPtrTy();
    if (name == "ptr") return builder.getPtrTy();
    if (name == "array") return builder.getPtrTy();
    if (name == "bool") return builder.getInt1Ty();
    if (name == "char") return builder.getInt8Ty();
    if (name == "void") return builder.getInt8Ty();
    throw std::runtime_error("unsupported function type '" + name + "'");
}

ValueKind CodeGenerator::getValueKind(const std::string& name) const {
    if (name == "i8") return ValueKind::I8;
    if (name == "i16") return ValueKind::I16;
    if (name == "i32") return ValueKind::I32;
    if (name == "i64") return ValueKind::I64;
    if (name == "float") return ValueKind::Float;
    if (name == "bool") return ValueKind::Bool;
    if (name == "string") return ValueKind::String;
    if (name == "char") return ValueKind::Char;
    if (name == "ptr") return ValueKind::Ptr;
    if (name == "array") return ValueKind::Array;
    if (name == "void") return ValueKind::Void;
    throw std::runtime_error("unsupported ValueKind '" + name + "'");
}

// this is the IR generation stage. This is the master function that translates the AST to IR.
std::string CodeGenerator::generate(const Program& program) {
    module = std::make_unique<llvm::Module>("rabil", context);
    module->setTargetTriple(
        llvm::Triple(llvm::sys::getDefaultTargetTriple())
    );

    // Declare structs before namespaces because structs can be part of a function in a namespace
    // but declare structs BEFORE functions because functions may use structs.
    // This checks for structs not in a namespace
    for (const auto& statement : program.statements) {
        if (const auto* sdefinition =
                dynamic_cast<const StructDefStatement*>(statement.get())) {
            generateStructDef(sdefinition);
        }
    }
    
    // check for namespace statements first because functions and variables will rely on knowing what namespace they're in 
    // generateNamespace generates all functions and statements and namespaces and structs in them
    std::string currentNamespace;
    for (const auto& statement : program.statements) {
        if (const auto* ndefinition =
                dynamic_cast<const NamespaceStatement*>(statement.get())) {
            generateNamespace(*ndefinition, currentNamespace);
        }
    }

    // Declare functions first so forward calls and recursion can resolve. This checks for functions not in a namespace
    for (const auto& statement : program.statements) {
        if (const auto* fdefinition =
                dynamic_cast<const FunctionDecStatement*>(statement.get())) {
            declareFunction(*fdefinition);
        }
    }
    for (const auto& statement : program.statements) {
        if (const auto* definition =
                dynamic_cast<const FunctionDecStatement*>(statement.get())) {
            generateFunctionBody(*definition);
        }
    }

    // Top-level statements execute in the generated process entry point.
    llvm::FunctionType* mainType =
        llvm::FunctionType::get(builder.getInt32Ty(), false);
    llvm::Function* mainFunction = llvm::Function::Create(
        mainType,
        llvm::Function::ExternalLinkage,
        "main",
        *module
    );
    llvm::BasicBlock* entry = llvm::BasicBlock::Create(context, "entry", mainFunction);
    builder.SetInsertPoint(entry);


    // this handles top level statements not in a namespace or function
    // IF YOU CHANGE THE PROCESSING OF TOP-LEVEL STATEMENTS, MAKE SURE TO ALSO CHANGE THE PROCESSING OF TOP-LEVEL STATEMENTS IN controlFlow.cpp generateNamespace()
    for (const auto& statement : program.statements) {
        // namespace and function dec were handled earlier
        if (dynamic_cast<const FunctionDecStatement*>(statement.get())) {
            continue;
        }
        if (dynamic_cast<const NamespaceStatement*>(statement.get())) {
            continue;
        }
        if (dynamic_cast<const EnumStatement*>(statement.get())) {
            continue;
        }
        if (dynamic_cast<const StructDefStatement*>(statement.get())) {
            continue;
        }

        if (currentBlockIsTerminated()) {
            break;
        }
        generateStatement(*statement);
    }

    if (!currentBlockIsTerminated()) {
        builder.CreateRet(builder.getInt32(0));
    }

    std::string verificationMessage;
    llvm::raw_string_ostream verificationStream(verificationMessage);
    if (llvm::verifyModule(*module, &verificationStream)) {
        verificationStream.flush();
        throw std::runtime_error(
            "LLVM rejected the generated module:\n" + verificationMessage
        );
    }

    std::string ir;
    llvm::raw_string_ostream irStream(ir);
    module->print(irStream, nullptr);
    irStream.flush();
    return ir;
}

} // namespace rabil::detail

std::string generateLLVMIR(const Program& program) {
    rabil::detail::CodeGenerator generator;
    return generator.generate(program);
}
