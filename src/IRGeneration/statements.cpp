#include "IRGeneratorInternal.hpp"

// Convert a top-level AST statement into LLVM instructions. Statements
// that produce a runtime value return its LLVM Value; others return null.
llvm::Value* rabil::detail::CodeGenerator::generateStatement(const Statement& statement) {
    // variable assignment
    if (const auto* declaration =
            dynamic_cast<const VariableDeclaration*>(&statement)) {
        // A repeated declaration would make it unclear which value a
        // later use of the name should mean. There are no nested scopes
        // yet, so all names share this one map.
        if (variables.find(declaration->name) != variables.end()) {
            throw std::runtime_error(
                "variable '" + declaration->name + "' is already declared"
            );
        }

        // Generate the initializer first, then remember its Value under
        // the variable name. emplace adds one key/value pair to the map.
        // For "let x = 1 + 2", the map stores the result of that addition.
        llvm::Value* initialValue =
            generateExpression(*declaration->initializer);
        llvm::AllocaInst* slot =
            builder.CreateAlloca(initialValue->getType(), nullptr, declaration->name);
        builder.CreateStore(initialValue, slot);
        variables.emplace(declaration->name, slot);

        // An array expression evaluates to a pointer to its stack storage.
        // Remember the actual array type so print(arrayName) can recover the
        // element type and length later. Opaque LLVM pointers carry neither.
        if (dynamic_cast<const ArrayDec*>(declaration->initializer.get())) {
            auto* arrayStorage = llvm::dyn_cast<llvm::AllocaInst>(initialValue);
            if (!arrayStorage) {
                throw std::runtime_error(
                    "array definition did not produce stack storage"
                );
            }
            auto* arrayType = llvm::dyn_cast<llvm::ArrayType>(
                arrayStorage->getAllocatedType()
            );
            if (!arrayType) {
                throw std::runtime_error(
                    "array definition did not produce an LLVM array type"
                );
            }
            arrayVariables.emplace(declaration->name, arrayType);
        }
        return nullptr;
    }
    // variable reassignment
    if (const auto* reassignment =
            dynamic_cast<const VariableReassignment*>(&statement)) { // reassignment is an instance of the VariableReassignment class
        return generateScalarVariableReassignment(reassignment);
    }

    if (const auto* indexedReassignment =
            dynamic_cast<const IndexedVariableReassignment*>(&statement)) {
        return generateIndexedVariableReassignment(indexedReassignment);
    }

    if (const auto* comadd = // compound add
            dynamic_cast<const CompoundAdd*>(&statement)) {
        
        return generateCompound(comadd->name, *comadd->newValue, "add");
    }

    if (const auto* comsub =
            dynamic_cast<const CompoundSub*>(&statement)) {
        
        return generateCompound(comsub->name, *comsub->newValue, "sub");
    }

    if (const auto* commul =
            dynamic_cast<const CompoundMul*>(&statement)) {
        
        return generateCompound(commul->name, *commul->newValue, "mult");
    }

    if (const auto* comdiv =
            dynamic_cast<const CompoundDiv*>(&statement)) {
        
        return generateCompound(comdiv->name, *comdiv->newValue, "div");
    }


    if (const auto* print = dynamic_cast<const PrintStatement*>(&statement)) {
        // Keep the print-specific details in a helper so statement
        // dispatch stays easy to scan.
        return generatePrint(*print->expression);
    }

    if (const auto* returnStatement =
            dynamic_cast<const ReturnStatement*>(&statement)) {
        if (!builder.GetInsertBlock()->getParent() || builder.GetInsertBlock()->getParent()->getName() == "main") { // if parent function does not exist or is main
            throw std::runtime_error("return can only be used inside a function");
        }
        llvm::Value* value = generateExpression(*returnStatement->expression);
        if (value->getType() != builder.GetInsertBlock()->getParent()->getReturnType()) {
            throw std::runtime_error("function return type does not match its declared type");
        }
        builder.CreateRet(value);
        return value;
    }

    if (const auto* nopStatement = dynamic_cast<const NopStatement*>(&statement)) {
        return nullptr;
    }



    if (const auto* exit = dynamic_cast<const ExitStatement*>(&statement)) {
        if (builder.GetInsertBlock()->getParent()->getName() != "main") {
            throw std::runtime_error("exit(...) can only be used at the top level");
        }
        // exit(...) is implemented as returning from generated main().
        llvm::Value* result = generateExpression(*exit->expression);
        if (!result->getType()->isIntegerTy()) {
            throw std::runtime_error("exit(...) requires an integer value");
        }

        // The generated main returns i32, but Lumen integer expressions
        // are i64. CreateIntCast emits an instruction to convert the
        // expression to 32 bits; true requests a signed conversion.
        result = builder.CreateIntCast(
            result,
            builder.getInt32Ty(),
            true,
            "exitcode"
        );

        // CreateRet appends LLVM's "ret i32 ..." instruction. That ends
        // this block, so generate() ignores any later source statements.
        builder.CreateRet(result);
        return result;
    }

    if (const auto* ifStatement = dynamic_cast<const IfStatement*>(&statement)) {
        return generateIf(ifStatement);
    }

    if (const auto* ifElseStatement = dynamic_cast<const IfElseStatement*>(&statement)) {
        return generateIfElse(ifElseStatement);
    }

    if (const auto* whileStatement = dynamic_cast<const WhileStatement*>(&statement)) {
        return generateWhile(whileStatement);
    }

    if (const auto* unCondLoopStatement = dynamic_cast<const UnCondLoopStatement*>(&statement)) {
        return generateUnCondLoop(unCondLoopStatement);
    }

    if (const auto* iterativeLoopStatement = dynamic_cast<const IterativeLoopStatement*>(&statement)) {
        return generateIterativeLoop(iterativeLoopStatement);
    }

    if (const auto* specifiedLoopStatement = dynamic_cast<const SpecifiedLoopStatement*>(&statement)) {
        return generateSpecifiedLoop(specifiedLoopStatement);
    }

    if (const auto* expression =
            dynamic_cast<const ExpressionStatement*>(&statement)) {
            // A standalone expression like "2 + 3;" has no visible result.
            // Still generate it so invalid variable use is caught consistently
            // and the expression's instructions are represented in the IR.
        return generateExpression(*expression->expression);
    }

    // Just like expression handling, this prevents newly added statement
    // kinds from being accidentally ignored.
    throw std::runtime_error("unsupported statement in LLVM IR generator");
}

llvm::Value* rabil::detail::CodeGenerator::generateCompound(
    const std::string& variableName,
    const Expression& rhsExpression,
    std::string operation
) {
    llvm::Value* combined;
    auto locationOfVarNameInHash = variables.find(variableName);
    if (locationOfVarNameInHash == variables.end()) {
        throw std::runtime_error(
            "variable '" + variableName + "' was attempted to be compound updated, but was not declared in this scope"
        );
    }

    llvm::Value* rhs = generateExpression(rhsExpression);

    llvm::AllocaInst* slot = locationOfVarNameInHash->second;
    if (rhs->getType() != slot->getAllocatedType()) {
        throw std::runtime_error(
            "cannot assign a value of a different type to variable '" +
            variableName + "'"
        );
    }

    llvm::Value* valOfVar = builder.CreateLoad(slot->getAllocatedType(), slot, "tempValOfVar"); // load the value of the variable into a reg

    bool varIsInteger = slot->getAllocatedType()->isIntegerTy();
    bool varIsFloat = slot->getAllocatedType()->isFloatingPointTy();
    if (varIsInteger) {
        if (operation == "add") {
            combined = builder.CreateAdd(valOfVar, rhs, "comaddtmp");                     // add the rhs to the valOfVar
        } else if (operation == "sub") {
            combined = builder.CreateSub(valOfVar, rhs, "comsubtmp");                     // sub the rhs to the valOfVar
        } else if (operation == "mult") {
            combined = builder.CreateMul(valOfVar, rhs, "commultmp");                     // mul the rhs to the valOfVar
        } else if (operation == "div") {
            combined = builder.CreateSDiv(valOfVar, rhs, "comdivtmp");                     // div the rhs to the valOfVar
        } else {
            throw std::runtime_error("Tried to generate a compound '" + operation + "' instruction. Only available types are add, sub, mult, and div. Check statements.cpp generateCompound()");
        }
    } else if (varIsFloat) {
        if (operation == "add") {
            combined = builder.CreateFAdd(valOfVar, rhs, "comaddtmp");                     // add the rhs to the valOfVar
        } else if (operation == "sub") {
            combined = builder.CreateFSub(valOfVar, rhs, "comsubtmp");                     // sub the rhs to the valOfVar
        } else if (operation == "mult") {
            combined = builder.CreateFMul(valOfVar, rhs, "commultmp");                     // mul the rhs to the valOfVar
        } else if (operation == "div") {
            combined = builder.CreateFDiv(valOfVar, rhs, "comdivtmp");                     // div the rhs to the valOfVar
        } else {
            throw std::runtime_error("Tried to generate a compound '" + operation + "' instruction. Only available types are add, sub, mult, and div. Check statements.cpp generateCompound()");
        }
    } else {
        throw std::runtime_error("Variable is not an integer or float, but compound statements require numeric values.");
    }

    builder.CreateStore(combined, slot);                                                        // store the combined value in the variable
    return combined;
}

llvm::Value* rabil::detail::CodeGenerator::generateScalarVariableReassignment(const VariableReassignment* reassignment) {
    auto locationOfVarNameInHash = variables.find(reassignment->name);
    if (locationOfVarNameInHash == variables.end()) {
        throw std::runtime_error(
            "variable '" + reassignment->name + "' was attempted to be reassigned, but was not declared"
        );
    }

    llvm::Value* newValue =
        generateExpression(*reassignment->newValue);
    llvm::AllocaInst* slot = locationOfVarNameInHash->second;
    if (newValue->getType() != slot->getAllocatedType()) {
        throw std::runtime_error(
            "cannot assign a value of a different type to variable '" +
            reassignment->name + "'"
        );
    }
    builder.CreateStore(newValue, slot);

    // Save a source variable's array type before erasing the destination
    // entry. This also handles self-assignment such as `items = items`.
    llvm::ArrayType* assignedArrayType = nullptr;
    if (const auto* sourceVariable =
            dynamic_cast<const VariableExpression*>(
                reassignment->newValue.get())) {
        const auto sourceArray = arrayVariables.find(sourceVariable->name);
        if (sourceArray != arrayVariables.end()) {
            assignedArrayType = sourceArray->second;
        }
    }

    // Keep array type information in step with reassignment. If the
    // right side is a different kind of value, this name is no longer
    // known to refer to an array for printing purposes.
    arrayVariables.erase(reassignment->name);
    if (dynamic_cast<const ArrayDec*>(reassignment->newValue.get())) {
        auto* arrayStorage = llvm::dyn_cast<llvm::AllocaInst>(newValue);
        if (arrayStorage) {
            if (auto* arrayType = llvm::dyn_cast<llvm::ArrayType>(
                    arrayStorage->getAllocatedType())) {
                arrayVariables.emplace(reassignment->name, arrayType);
            }
        }
    } else if (assignedArrayType) {
        arrayVariables.emplace(reassignment->name, assignedArrayType);
    }
    return nullptr;
}

llvm::Value* rabil::detail::CodeGenerator::generateIndexedVariableReassignment(const IndexedVariableReassignment* definition) {
/*
    std::string name;
    std::unique_ptr<Expression> newValue;
    std::unique_ptr<Expression> index;
*/
    auto locationOfVarNameInHash = variables.find(definition->name);
    if (locationOfVarNameInHash == variables.end()) {
        throw std::runtime_error(
            "Variable '" + definition->name + "' was attempted to be indexed reassigned, but was not declared"
        );
    }

    std::string varType;  // An indexed reassignment could have the var being a string, array, or ptr. Currently ptr has no support.
    auto locationOfVarNameInArrayHash = arrayVariables.find(definition->name);
    if (locationOfVarNameInArrayHash == arrayVariables.end()) {
        varType = "string";
    } else {
        varType = "array";
    }

    llvm::Value* newValue =
        generateExpression(*(definition->newValue));

    llvm::Value* index =
        generateExpression(*(definition->index));

    if (varType == "array") {
        llvm::AllocaInst* slot = locationOfVarNameInHash->second; // second is a ptr to the array
        llvm::ArrayType* arrayType = arrayVariables.at(definition->name);

        if (newValue->getType() != arrayType->getElementType()) {
            throw std::runtime_error(
                "cannot assign a value of a different type than the type of the array named '" +
                definition->name + "'"
            );
        }

        // Load the pointer to the actual array.
        llvm::Value* arrayPointer = builder.CreateLoad(
            slot->getAllocatedType(),
            slot,
            "array.ptr"
        );

        // Calculate the address of array[index].
        llvm::Value* elementPointer = builder.CreateInBoundsGEP(
            arrayType,
            arrayPointer,
            {builder.getInt32(0), index},
            "element.ptr"
        );

        // Write the new value into that element.
        builder.CreateStore(newValue, elementPointer);

    }
    /*

    llvm::ArrayType* assignedArrayType = nullptr;
    if (const auto* sourceVariable =
            dynamic_cast<const VariableExpression*>(definition->newValue.get())) {  // checks whether the newValue is a variable
        const auto sourceArray = arrayVariables.find(sourceVariable->name);
        if (sourceArray != arrayVariables.end()) {
            assignedArrayType = sourceArray->second;
        }
    }

    // Keep array type information in step with reassignment. If the
    // right side is a different kind of value, this name is no longer
    // known to refer to an array for printing purposes.
    
    arrayVariables.erase(reassignment->name);
    if (dynamic_cast<const ArrayDec*>(reassignment->newValue.get())) {
        auto* arrayStorage = llvm::dyn_cast<llvm::AllocaInst>(newValue);
        if (arrayStorage) {
            if (auto* arrayType = llvm::dyn_cast<llvm::ArrayType>(
                    arrayStorage->getAllocatedType())) {
                arrayVariables.emplace(reassignment->name, arrayType);
            }
        }
    } else if (assignedArrayType) {
        arrayVariables.emplace(reassignment->name, assignedArrayType);
    }*/


    return nullptr;
}


