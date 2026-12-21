#include "IRGeneratorInternal.hpp"

// Convert a top-level AST statement into LLVM instructions. Statements
// that produce a runtime value return its LLVM Value; others return null.
// the breakJump and nextJump arguments are used in loops so if the statement happens to be a break or next statement it knows which BasicBlock to jump to.
// The default values of breakJump and nextJump are nullptr, so if we reach a break or next statement and their nullptr's we know we're not in a loop and need to error.
llvm::Value* rabil::detail::CodeGenerator::generateStatement(const Statement& statement, llvm::BasicBlock* breakJump, llvm::BasicBlock* nextJump) {
    // variable assignment
    if (const auto* declaration =
            dynamic_cast<const VariableDeclaration*>(&statement)) {
        return generateVarDecleration(declaration);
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
        TypedValue value = generateExpression(*returnStatement->expression);
        const std::string functionName =
            builder.GetInsertBlock()->getParent()->getName().str();
        const auto expectedKind = functionReturnKinds.find(functionName);
        if (value->getType() != builder.GetInsertBlock()->getParent()->getReturnType() ||
            expectedKind == functionReturnKinds.end() ||
            value.kind != expectedKind->second) {
            throw std::runtime_error("function return type does not match its declared type");
        }
        builder.CreateRet(value.value);
        return value.value;
    }

    if (const auto* nopStatement = dynamic_cast<const NopStatement*>(&statement)) {
        return nullptr;
    }



    if (const auto* exit = dynamic_cast<const ExitStatement*>(&statement)) {
        if (builder.GetInsertBlock()->getParent()->getName() != "main") {
            throw std::runtime_error("exit(...) can only be used at the top level");
        }
        // exit(...) is implemented as returning from generated main().
        TypedValue result = generateExpression(*exit->expression);
        if (!result->getType()->isIntegerTy()) {
            throw std::runtime_error("exit(...) requires an integer value");
        }

        // The generated main returns i32, but Lumen integer expressions
        // are i64. CreateIntCast emits an instruction to convert the
        // expression to 32 bits; true requests a signed conversion.
        result = builder.CreateIntCast(
            result.value,
            builder.getInt32Ty(),
            true,
            "exitcode"
        );

        // CreateRet appends LLVM's "ret i32 ..." instruction. That ends
        // this block, so generate() ignores any later source statements.
        builder.CreateRet(result.value);
        return result.value;
    }

    if (const auto* nextStatement = dynamic_cast<const NextStatement*>(&statement)) {
        return generateNext(nextStatement, nextJump);
    }
    if (const auto* breakStatement = dynamic_cast<const BreakStatement*>(&statement)) {
        return generateBreak(breakStatement, breakJump);
    }

    if (const auto* ifStatement = dynamic_cast<const IfStatement*>(&statement)) {
        return generateIf(ifStatement, breakJump, nextJump);
    }

    if (const auto* ifElseStatement = dynamic_cast<const IfElseStatement*>(&statement)) {
        return generateIfElse(ifElseStatement, breakJump, nextJump);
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
        return generateExpression(*expression->expression).value;
    }

    // Just like expression handling, this prevents newly added statement
    // kinds from being accidentally ignored.
    throw std::runtime_error("unsupported statement in statements processing of LLVM IR generator stage of front end compilation");
}


llvm::Value* rabil::detail::CodeGenerator::generateVarDecleration(const VariableDeclaration* declaration) {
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
    // For "let foo = 1 + 2", the map stores the result of that addition.
    TypedValue initialValue = generateExpression(*(declaration->initializer));
    llvm::AllocaInst* slot = builder.CreateAlloca(initialValue->getType(), nullptr, declaration->name);
    builder.CreateStore(initialValue.value, slot);
    variables.emplace(declaration->name, slot);
    variableTypes.emplace(declaration->name, initialValue.kind);


    // An array expression evaluates to a pointer to its stack storage.
    // Remember the actual array type so internals can recover the
    // element type and length later. Opaque LLVM pointers carry neither.
    if (dynamic_cast<const ArrayDec*>(declaration->initializer.get())) {
        auto* arrayStorage = llvm::dyn_cast<llvm::AllocaInst>(initialValue.value);
        if (!arrayStorage) {
            throw std::runtime_error("array definition did not produce stack storage");
        }
        auto* arrayType = llvm::dyn_cast<llvm::ArrayType>(arrayStorage->getAllocatedType());
        if (!arrayType) {
            throw std::runtime_error(
                "array definition did not produce an LLVM array type"
            );
        }
        arrayVariables.emplace(declaration->name, arrayType);
        arrayElementKinds.emplace(declaration->name, initialValue.containedKind);
    } else if (initialValue.kind == ValueKind::Ptr) {
        pointerTargetKinds.emplace(declaration->name, initialValue.containedKind);
    }
    return nullptr;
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

    TypedValue typedRhs = generateExpression(rhsExpression);
    llvm::Value* rhs = typedRhs.value;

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

    TypedValue typedNewValue = generateExpression(*reassignment->newValue);
    llvm::Value* newValue = typedNewValue.value;
    llvm::AllocaInst* slot = locationOfVarNameInHash->second;
    const auto oldKind = variableTypes.find(reassignment->name);
    if (newValue->getType() != slot->getAllocatedType() ||
        oldKind == variableTypes.end() || oldKind->second != typedNewValue.kind) {
        throw std::runtime_error(
            "cannot assign a value of a different type to variable '" +
            reassignment->name + "'"
        );
    }

    // If this is an array reassignment, capture the right side's array type
    // before clearing old metadata. That also keeps self-assignment valid.
    llvm::ArrayType* assignedArrayType = nullptr;
    ValueKind assignedElementKind = typedNewValue.containedKind;
    if (typedNewValue.kind == ValueKind::Array) {
        if (auto* arrayStorage = llvm::dyn_cast<llvm::AllocaInst>(newValue)) {
            assignedArrayType = llvm::dyn_cast<llvm::ArrayType>(
                arrayStorage->getAllocatedType()
            );
        } else if (const auto* source = dynamic_cast<const VariableExpression*>(
                       reassignment->newValue.get())) {
            const auto sourceType = arrayVariables.find(source->name);
            const auto sourceElement = arrayElementKinds.find(source->name);
            if (sourceType != arrayVariables.end() &&
                sourceElement != arrayElementKinds.end()) {
                assignedArrayType = sourceType->second;
                assignedElementKind = sourceElement->second;
            }
        }
        const auto oldArrayType = arrayVariables.find(reassignment->name);
        if (oldArrayType != arrayVariables.end() && assignedArrayType &&
            oldArrayType->second != assignedArrayType) {
            throw std::runtime_error(
                "cannot assign an array with a different type to variable '" +
                reassignment->name + "'"
            );
        }
    }

    builder.CreateStore(newValue, slot);
    variableTypes[reassignment->name] = typedNewValue.kind;

    // The variable's contained type details follow the assigned value.
    arrayVariables.erase(reassignment->name);
    arrayElementKinds.erase(reassignment->name);
    pointerTargetKinds.erase(reassignment->name);
    if (typedNewValue.kind == ValueKind::Array && assignedArrayType) {
        arrayVariables.emplace(reassignment->name, assignedArrayType);
        arrayElementKinds.emplace(reassignment->name, assignedElementKind);
    } else if (typedNewValue.kind == ValueKind::Ptr) {
        pointerTargetKinds.emplace(
            reassignment->name, typedNewValue.containedKind
        );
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

    TypedValue typedNewValue =
        generateExpression(*(definition->newValue));
    llvm::Value* newValue = typedNewValue.value;

    TypedValue typedIndex =
        generateExpression(*(definition->index));
    llvm::Value* index = typedIndex.value;

    if (varType == "array") {
        llvm::AllocaInst* slot = locationOfVarNameInHash->second; // second is a ptr to the array
        llvm::ArrayType* arrayType = arrayVariables.at(definition->name);
        const auto expectedElementKind = arrayElementKinds.find(definition->name);

        if (newValue->getType() != arrayType->getElementType() ||
            expectedElementKind == arrayElementKinds.end() ||
            typedNewValue.kind != expectedElementKind->second) {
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
        arrayElementKinds[definition->name] = typedNewValue.kind;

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
