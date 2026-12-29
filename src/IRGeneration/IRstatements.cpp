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
        return generateVariableReassignment(reassignment);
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
        if (!(result.value->getType()->isIntegerTy())) {
            throw std::runtime_error("exit(...) requires an integer value");
        }

        // The generated main returns i32, but Lumen integer expressions
        // are i64. CreateIntCast emits an instruction to convert the
        // expression to 32 bits; true requests a signed conversion.
        result.value = builder.CreateIntCast(
            result.value,
            builder.getInt32Ty(),
            true,
            "exitcode"
        );
        result.kind = ValueKind::I32;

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

    if (const auto* openStatement = dynamic_cast<const OpenStatement*>(&statement)) {
        return generateOpenStatement(openStatement);
    }


    // add new functions above HERE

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

llvm::Value* rabil::detail::CodeGenerator::generateOpenStatement(const OpenStatement* definition) {
    TypedValue path = generateExpression(*definition->path);
    TypedValue mode = generateExpression(*definition->mode);

    if (path.kind != ValueKind::String) {
        throw std::runtime_error("Path argument in open statement expected to be a string, but it wasn't.");
    }

    if (mode.kind != ValueKind::String) {
        throw std::runtime_error("Mode argument in open statement expected to be a string, but it wasn't.");
    }

    // declares the fopen function
    llvm::FunctionCallee fopenFn =
        module->getOrInsertFunction(
            "fopen",
            llvm::FunctionType::get(
                builder.getPtrTy(),       // FILE*
                {
                    builder.getPtrTy(),   // const char* filename
                    builder.getPtrTy()    // const char* mode
                },
                false                     // not variadic
            )
        );

    // calls the fopen function
    llvm::Value* file = // file is a ptr<void> that needs to be assigned to the new variable
        builder.CreateCall(
            fopenFn,
            {
                path.value,
                mode.value
            },
            "file"
        );        

    // this checks if the var name the user entered is valid
    if (variables.find(definition->varName) != variables.end()) {
        throw std::runtime_error(
            "variable '" + definition->varName + "' is already declared"
        );
    }

//  CREATING THE VARIABLE

    llvm::AllocaInst* slot = builder.CreateAlloca(file->getType(), nullptr, definition->varName); // allocates space for the ptr var
    builder.CreateStore(file, slot); // stores the file ptr at the variable location
    
    // update the variable metadata to keep track of this new variable
    variables.emplace(definition->varName, slot); // saves variable's storage location
    variableTypes.emplace(definition->varName, ValueKind::Ptr); // saves the variable type
    pointerTargetKinds.emplace(definition->varName, ValueKind::Void); // saves the type the ptr variable points to
    ptrVarElemCount.emplace(definition->varName, builder.getInt32(1)); // saves the number of elements the ptr variable has

//  GENERATING BODY STATEMENTS

    llvm::Function* currentFunction = builder.GetInsertBlock()->getParent();

    llvm::BasicBlock* bodyBlock = llvm::BasicBlock::Create(context, "openStatementBody", currentFunction);
    llvm::BasicBlock* exitBlock = llvm::BasicBlock::Create(context, "openStatementExit", currentFunction);

    builder.CreateBr(bodyBlock);

    builder.SetInsertPoint(bodyBlock);
    for (const auto& statement : definition->body) {
        if (currentBlockIsTerminated()) {
            break;
        }
        generateStatement(*statement, exitBlock, bodyBlock);
    }

    builder.CreateBr(exitBlock);
    builder.SetInsertPoint(exitBlock);

//  GENERATING EXIT STATEMENTS (close the file)

    // declares the fclose function
    llvm::FunctionCallee fcloseFn =
        module->getOrInsertFunction(
            "fclose",
            llvm::FunctionType::get(
                builder.getInt32Ty(),       // int returnValue
                {
                    builder.getPtrTy()   // FILE fileObj
                },
                false                     // not variadic
            )
        );

    // calls the fclose function
    llvm::Value* returnValue = // file is a ptr<void> that needs to be assigned to the new variable
        builder.CreateCall(
            fcloseFn,
            {file},
            "closeReturnValue"
        );        
    
    return returnValue;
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
    } else if (initialValue.kind == ValueKind::Array) {
        if (!initialValue.arrayType) {
            throw std::runtime_error(
                "array cast did not provide an LLVM array type"
            );
        }
        arrayVariables.emplace(declaration->name, initialValue.arrayType);
        arrayElementKinds.emplace(
            declaration->name,
            initialValue.containedKind
        );
    } else if (initialValue.kind == ValueKind::Ptr) {
        pointerTargetKinds.emplace(declaration->name, initialValue.containedKind);
        ptrVarElemCount.emplace(declaration->name, initialValue.elementCount);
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

llvm::Value* rabil::detail::CodeGenerator::generateVariableReassignment(const VariableReassignment* reassignment) {
    // Find the stack slot that stores this variable. The map lookup gives us
    // an iterator so we can check whether the name exists before using it.
    auto variableEntry = variables.find(reassignment->name);
    if (variableEntry == variables.end()) {
        throw std::runtime_error(
            "variable '" + reassignment->name + "' was attempted to be reassigned, but was not declared"
        );
    }

    // Generate the right-hand side first. This returns both the LLVM value to
    // store and its source-language ValueKind, which LLVM's type alone may not
    // distinguish (for example, signed and unsigned integers can share a type).
    TypedValue typedNewValue = generateExpression(*reassignment->newValue);
    // Keep the raw LLVM value separately because CreateStore needs an llvm::Value*.
    llvm::Value* newValue = typedNewValue.value;
    // The variable's alloca is its storage location; its allocated type is the
    // LLVM type that every assignment to this variable must have.
    llvm::AllocaInst* slot = variableEntry->second;
    // Look up the source-language type recorded when this variable was declared.
    const auto oldKind = variableTypes.find(reassignment->name);

    // Reject a reassignment if either the LLVM representation or the Rabil
    // ValueKind differs from the variable's declared type.
    if (newValue->getType() != slot->getAllocatedType() || oldKind == variableTypes.end() || oldKind->second != typedNewValue.kind) {
        throw std::runtime_error(
            "cannot assign a value of a different type to variable '" +
            reassignment->name + "'"
        );
    }

    // Arrays and pointers need extra metadata because their LLVM value type
    // alone does not say what elements they contain or what a pointer targets.
    // Save the right-hand side metadata before clearing the destination's old
    // metadata below; this order also supports assigning an array to itself.
    llvm::ArrayType* assignedArrayType = nullptr;
    // Start with the RHS's recorded element kind. If it is a named array, the
    // source metadata lookup below can provide its exact element kind.
    ValueKind assignedElementKind = typedNewValue.containedKind;
    if (typedNewValue.kind == ValueKind::Array) {
        // An array literal may be represented directly by an alloca. In that
        // case, its allocated LLVM type tells us the concrete array type.
        if (auto* arrayStorage = llvm::dyn_cast<llvm::AllocaInst>(newValue)) {
            assignedArrayType = llvm::dyn_cast<llvm::ArrayType>(
                arrayStorage->getAllocatedType()
            );
        } else if (const auto* source = dynamic_cast<const VariableExpression*>(
                       reassignment->newValue.get())) {
            // For a named array RHS, copy the type and element-kind metadata
            // previously associated with the source variable.
            const auto sourceType = arrayVariables.find(source->name);
            const auto sourceElement = arrayElementKinds.find(source->name);
            if (sourceType != arrayVariables.end() &&
                sourceElement != arrayElementKinds.end()) {
                assignedArrayType = sourceType->second;
                assignedElementKind = sourceElement->second;
            }
        }
        // If the destination already has array metadata, prevent it from being
        // reassigned an array with a different shape or element LLVM type.
        const auto oldArrayType = arrayVariables.find(reassignment->name);
        if (oldArrayType != arrayVariables.end() && assignedArrayType &&
            oldArrayType->second != assignedArrayType) {
            throw std::runtime_error(
                "cannot assign an array with a different type to variable '" +
                reassignment->name + "'"
            );
        }
    }

    // Store the generated RHS value into the destination variable's alloca.
    builder.CreateStore(newValue, slot);
    // Keep the source-language kind map in sync with the successful assignment.
    variableTypes[reassignment->name] = typedNewValue.kind;

    // Remove any stale array or pointer-target metadata from the old value.
    // the old object the variable was referencing is replaced by the new obj in the metadata the compiler tracks
    arrayVariables.erase(reassignment->name);
    arrayElementKinds.erase(reassignment->name);
    pointerTargetKinds.erase(reassignment->name);

    // Restore only the metadata needed by the new value: array type and
    // element kind for arrays, or target kind for pointers.
    if (typedNewValue.kind == ValueKind::Array && assignedArrayType) {
        arrayVariables.emplace(reassignment->name, assignedArrayType);
        arrayElementKinds.emplace(reassignment->name, assignedElementKind);
    } else if (typedNewValue.kind == ValueKind::Ptr) {
        pointerTargetKinds.emplace(
            reassignment->name, typedNewValue.containedKind
        );
    }

    // Reassignment is a statement, so there is no expression value to return.
    return nullptr;
}

llvm::Value* rabil::detail::CodeGenerator::generateIndexedVariableReassignment(const IndexedVariableReassignment* definition) {
/* values that can be accessed through definition->|var|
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

    ValueKind varType;  // An indexed reassignment could have the var being a string, array, or ptr.
    auto locationOfVarNameInArrayHash = arrayVariables.find(definition->name);
    auto locationOfVarNameInPtrHash = pointerTargetKinds.find(definition->name);
    if (locationOfVarNameInArrayHash == arrayVariables.end()) {
        // varType must be either a String or Ptr if it's in this block
        if (locationOfVarNameInPtrHash == pointerTargetKinds.end()) {
            varType = ValueKind::String;
        } else {
            varType = ValueKind::Ptr;
        }
    } else {
        varType = ValueKind::Array;
    }

    TypedValue typedNewValue = generateExpression(*(definition->newValue));
    llvm::Value* newValue = typedNewValue.value;

    TypedValue typedIndex = generateExpression(*(definition->index));
    llvm::Value* index = typedIndex.value;

    switch (varType) {
        case ValueKind::Array: {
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
            break;
        }
        case ValueKind::Ptr: {
            llvm::AllocaInst* slot = locationOfVarNameInHash->second; // second is a AllocaInst of the var in memory
            //llvm::ArrayType* arrayType = arrayVariables.at(definition->name);
            //const auto expectedElementKind = arrayElementKinds.find(definition->name);
            /*
            if (newValue->getType() != arrayType->getElementType() ||
                expectedElementKind == arrayElementKinds.end() ||
                typedNewValue.kind != expectedElementKind->second) {
                throw std::runtime_error(
                    "cannot assign a value of a different type than the type of the array named '" +
                    definition->name + "'"
                );
            }
            */

            // Load the pointer to the actual obj.
            llvm::Value* objPointer = builder.CreateLoad(
                slot->getAllocatedType(),
                slot,
                "obj.ptr"
            );

            // Calculate the address of ptr[index].
            llvm::Value* bytePointer = builder.CreateInBoundsGEP(
                builder.getInt8Ty(), // 
                objPointer,
                index,
                "byte.ptr"
            );

            // Write the new value into that element.
            builder.CreateStore(newValue, bytePointer);
            break;
        }
        case ValueKind::String: {
            llvm::AllocaInst* slot = locationOfVarNameInHash->second; // second is a AllocaInst of the var in memory
            //llvm::ArrayType* arrayType = arrayVariables.at(definition->name);
            //const auto expectedElementKind = arrayElementKinds.find(definition->name);
            /*
            if (newValue->getType() != arrayType->getElementType() ||
                expectedElementKind == arrayElementKinds.end() ||
                typedNewValue.kind != expectedElementKind->second) {
                throw std::runtime_error(
                    "cannot assign a value of a different type than the type of the array named '" +
                    definition->name + "'"
                );
            }
            */

            if (typedNewValue.kind != ValueKind::Char) // string indexed reassignment only accepts char's as a new value
                throw std::runtime_error("In the indexed reassignment of a char in a string variable, the new object being assigned was not of type Char");

            // Load the pointer to the actual obj.
            llvm::Value* objPointer = builder.CreateLoad(
                slot->getAllocatedType(),
                slot,
                "obj.ptr"
            );

            // Calculate the address of ptr[index].
            llvm::Value* bytePointer = builder.CreateInBoundsGEP(
                builder.getInt8Ty(), // divide the string into 1 byte char chunks
                objPointer,
                index,
                "byte.ptr"
            );

            // Write the new value into that element.
            builder.CreateStore(newValue, bytePointer);
            break;
        }
        default:
            {break;}
    }

    return nullptr;
}
