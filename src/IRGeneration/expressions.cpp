#include "IRGeneratorInternal.hpp"


// the following macroes should be assigned their literal function names in slice.rab
#define STRING_SLICE_GET "slice.stringSliceGet"
#define ARRAY_SLICE_GET "slice.arraySliceGet"

// stores a std::string into the IR as a ptr to a null-terminated char array, returns the ptr 
rabil::detail::TypedValue rabil::detail::CodeGenerator::generateString(std::string value) {
    // For strings to be mutable, we have to allocate an array of chars with a null terminating byte.
    // The llvm::Value* in the TypedValue class will be a ptr to the first char in the string
    // std::string string->value
    llvm::Value* pointer;
    llvm::Type* elementType = builder.getInt8Ty(); // llvm char's are stored as i8
    int lengthOfString = value.length() + 1; // length of the string + 1 (for the null terminator)

    llvm::ArrayType* llvmArrayBundle = llvm::ArrayType::get(elementType, lengthOfString);

    llvm::AllocaInst* storage = builder.CreateAlloca(llvmArrayBundle, nullptr, "string.storage");

    // Load the pointer to the actual obj.
    llvm::Value* objPointer = builder.CreateInBoundsGEP(
        llvmArrayBundle,
        storage,
        {builder.getInt32(0), builder.getInt32(0)},
        "string.ptr"
    );

    int i = 0;
    unsigned char character;
    llvm::Value* bytePointer;
    while (i < lengthOfString) {
        bytePointer = builder.CreateInBoundsGEP(
            builder.getInt8Ty(), // divide the string into 1 byte char chunks
            objPointer,
            builder.getInt32(i),
            "string.char.ptr"
        );
        if (i == 0) {pointer = bytePointer;} // pointer to the string obj gets assigned the bytePointer of the first char

        // Write the new value into that element.
        if (i == (lengthOfString - 1)) {
            character = static_cast<unsigned char>('\0');
        } else {
            character = static_cast<unsigned char>(value[i]);
        }
        builder.CreateStore(builder.getInt8(character), bytePointer);
        i++;
    }

    return TypedValue(pointer, ValueKind::String);

}

    // Convert one AST expression into an LLVM value.
    // Generates the LLVM IR code for a expression
    //
    // Every branch below recognizes one kind of AST node. dynamic_cast asks
    // whether the base-class reference really refers to that derived class;
    // the cast returns nullptr if it does not. This is how the generator
    // distinguishes, for example, an IntegerLiteral from a BinaryExpression.
    
rabil::detail::TypedValue rabil::detail::CodeGenerator::generateExpression(const Expression& expression) {

        // ================================== TYPE GENERATION (converts a literal to llvm::Value*) ==================================
        if (const auto* i64 =
                dynamic_cast<const i64Literal*>(&expression)) {
            // Make an LLVM constant from the AST's int64_t value. getInt64Ty()
            // means a 64-bit integer (written "i64" in IR). LLVM integer
            // types are technically signless; later instructions such as
            // signed division choose how to interpret those bits.
            //
            // static_cast converts the C++ value to the unsigned parameter
            // type expected by ConstantInt::get. The final true asks LLVM to
            // sign-extend the value if a wider integer type is requested. At
            // i64 width, the same 64 bits as the AST's int64_t are preserved.
            return llvm::ConstantInt::get(
                builder.getInt64Ty(),
                static_cast<std::uint64_t>(i64->value),
                true
            );
        }
        if (const auto* i32 =
                dynamic_cast<const i32Literal*>(&expression)) {
            return llvm::ConstantInt::get(
                builder.getInt32Ty(),
                static_cast<std::uint32_t>(i32->value),
                true
            );
        }
        if (const auto* i16 =
                dynamic_cast<const i16Literal*>(&expression)) {
            return llvm::ConstantInt::get(
                builder.getInt16Ty(),
                static_cast<std::uint16_t>(i16->value),
                true
            );
        }
        if (const auto* i8 =
                dynamic_cast<const i8Literal*>(&expression)) {
            return llvm::ConstantInt::get(
                builder.getInt8Ty(),
                static_cast<std::uint8_t>(i8->value),
                true
            );
        }
        if (const auto* Bool =
                dynamic_cast<const BoolLiteral*>(&expression)) {
            return llvm::ConstantInt::get(
                builder.getInt1Ty(),
                static_cast<bool>(Bool->value),
                true
            );
        }

        if (const auto* Array =
                dynamic_cast<const ArrayDec*>(&expression)) {
            llvm::Type* elementType;
            if (Array->type == "i8" || Array->type == "char") {
                elementType = builder.getInt8Ty();
            } else if (Array->type == "i16") {
                elementType = builder.getInt16Ty();
            } else if (Array->type == "i32") {
                elementType = builder.getInt32Ty();
            } else if (Array->type == "i64") {
                elementType = builder.getInt64Ty();
            } else if (Array->type == "bool") {
                elementType = builder.getInt1Ty();
            } else if (Array->type == "float") {
                elementType = builder.getDoubleTy();
            } else if (Array->type == "string") {
                elementType = builder.getPtrTy();
            }

            llvm::ArrayType* llvmArrayBundle = llvm::ArrayType::get(elementType, Array->numOfElements);

            TypedValue returnValue = TypedValue(
                builder.CreateAlloca(llvmArrayBundle, nullptr, "arraytmp"),
                ValueKind::Array,
                getValueKind(Array->type)
            );
            returnValue.elementCount = builder.getInt32(Array->numOfElements);
            returnValue.arrayType = llvmArrayBundle;
            return returnValue;
        }


        if (const auto* character =
                dynamic_cast<const CharLiteral*>(&expression)) {
            return TypedValue(
                builder.getInt8(static_cast<unsigned char>(character->value)),
                ValueKind::Char
            );
        }


        if (const auto* floating =
                dynamic_cast<const FloatLiteral*>(&expression)) {
            // LLVM's double is a 64-bit floating-point type. Here we turn the
            // C++ double stored in the AST into an LLVM constant double.
            return llvm::ConstantFP::get(
                builder.getDoubleTy(),
                floating->value
            );
        }

        if (const auto* string =
                dynamic_cast<const StringLiteral*>(&expression)) {
            return generateString(string->value);
        }

        // ================================== Keywords in an expression ==================================
        if (const auto* print =
                dynamic_cast<const PrintExpression*>(&expression)) {
            return generatePrint(*print->expression);
        }

        if (const auto* typeof =
                dynamic_cast<const TypeOfExpression*>(&expression)) {
            return generateTypeOf(*typeof->expression);
        }

        if (const auto* cats =
                dynamic_cast<const CATSExpression*>(&expression)) {
            return generateCATS(*(cats->expression));
        }

        if (const auto* GEC =
                dynamic_cast<const getElementCountExpression*>(&expression)) {
            return generateGEC(*(GEC->expression));
        }


        if (const auto* deref =
                dynamic_cast<const DerefExpression*>(&expression)) {
            return generateDeref(*deref);
        }

        if (const auto* input = 
                dynamic_cast<const InputExpression*>(&expression)) {
            return generateInputExpression(*input);
        }

        if (const auto* call =
                dynamic_cast<const FunctionCallExpression*>(&expression)) {
            return generateCallExpression(*call);
        }

        if (const auto* malloc =
                dynamic_cast<const MallocExpression*>(&expression)) {
            return generateMalloc(*malloc);
        }

        if (const auto* newe =
                dynamic_cast<const NewExpression*>(&expression)) {
            return generateNewExpression(*(newe));
        }

        if (const auto* writeExpression =
                dynamic_cast<const WriteExpression*>(&expression)) {
            return generateWriteExpression(writeExpression);
        }

        if (const auto* readExpression =
                dynamic_cast<const ReadExpression*>(&expression)) {
            return generateReadExpression(readExpression);
        }

        if (const auto* cmdExpression =
                dynamic_cast<const CmdExpression*>(&expression)) {
            return generateCmdExpression(cmdExpression);
        }
        
// ================== ADD NEW EXPRESSION IR GENERATION FUNCTIONS RIGHT ABOVE HERE ==================  

        // ================================== VARIABLES ==================================
        if (const auto* variable =
                dynamic_cast<const VariableExpression*>(&expression)) {
            // Look up a variable that was recorded when its let declaration
            // was generated. find() returns an iterator; end() means "not
            // present". This catches typos/use-before-declaration early.
            const auto found = variables.find(variable->name);
            if (found == variables.end()) {
                throw std::runtime_error(
                    "use of undeclared variable '" + variable->name + "'"
                );
            }

            llvm::Value* loaded = builder.CreateLoad(
                found->second->getAllocatedType(),
                found->second,
                variable->name
            );
            auto kind = variableTypes.find(variable->name);
            if (kind == variableTypes.end()) {
                throw std::runtime_error(
                    "missing ValueKind for variable '" + variable->name + "'"
                );
            }
            ValueKind containedKind = ValueKind::I8;
            llvm::Value* elementCount = nullptr;
            if (kind->second == ValueKind::Array) {
                // we dont have to check if the variable exists because it's already checked earlier in variables.find()
                containedKind = arrayElementKinds.at(variable->name); // this is used to find the type of the elements
                // this 3 lines are used to get the element count
                llvm::ArrayType*& arrayType = arrayVariables.at(variable->name);
                auto preCastElementCount = arrayType->getNumElements();
                elementCount = builder.getInt32(preCastElementCount);
                // together the element type and count is used to faithfully reconstruct the array obj
            } else if (kind->second == ValueKind::Ptr) {
                const auto ptrVarTypeMap = pointerTargetKinds.find(variable->name);
                if (ptrVarTypeMap != pointerTargetKinds.end()) {
                    containedKind = ptrVarTypeMap->second;
                }
                const auto ptrVarElemCountInst = ptrVarElemCount.find(variable->name);
                if (ptrVarElemCountInst != ptrVarElemCount.end()) {
                    elementCount = ptrVarElemCountInst->second;
                }
            }
            TypedValue returnValue = TypedValue(loaded, kind->second, containedKind);
            returnValue.elementCount = elementCount;
            return returnValue;
        }
        // remember to eventually move this to a helper function
        if (const auto* indexedVariable =
                dynamic_cast<const IndexedVariableExpression*>(&expression)) {
            return generateIndexedVarExpression(*indexedVariable);
        }

        // ================================== EXPRESSIONS WITH SUB-NODES ==================================
        if (const auto* unary =
                dynamic_cast<const UnaryExpression*>(&expression)) {
            return generateUnaryExpression(*unary);
        }

        if (const auto* binary =
                dynamic_cast<const BinaryExpression*>(&expression)) {
            // A binary expression has two children and an operator, e.g.
            // left=2, op=Plus, right=3 for "2 + 3".
            return generateBinaryExpression(*binary);
        }

        if (const auto* arrow =
                dynamic_cast<const ArrowExpression*>(&expression)) {
            return generateArrowExpression(*arrow);
        }

        // If we add a new AST expression class later, this makes the missing
        // implementation visible instead of producing invalid or empty IR.
        throw std::runtime_error("unsupported expression in LLVM IR generator");
    }

rabil::detail::TypedValue rabil::detail::CodeGenerator::generateCmdExpression(const CmdExpression* definition) {
    TypedValue command = generateExpression(*(definition->command));

    if (command.kind != ValueKind::String) {
        throw std::runtime_error("Cmd command takes a string, but it's argument was not a string.");
    }

    llvm::FunctionCallee systemFn =
        module->getOrInsertFunction(
            "system",
            llvm::FunctionType::get(
                builder.getInt32Ty(),       // int return
                {
                    builder.getPtrTy()   // string command
                },
                false                     // not variadic
            )
        );

    // calls the system function
    llvm::Value* returnValue =
        builder.CreateCall(
            systemFn,
            {
                command.value
            },
            "system.result"
        );        

    return TypedValue(returnValue, ValueKind::I32);
}

rabil::detail::TypedValue rabil::detail::CodeGenerator::generateWriteExpression(const WriteExpression* writeExpression) {
    TypedValue file = generateExpression(*(writeExpression->file));
    TypedValue data = generateExpression(*(writeExpression->data));

    if ((file.kind != ValueKind::Ptr) || file.containedKind != ValueKind::Void) {
        throw std::runtime_error("Expected file parameter in write expression to be a void ptr.");
    }

    bool dataIsString = data.kind == ValueKind::String;
    bool dataIsVoidPtr = data.kind == ValueKind::Ptr && data.containedKind == ValueKind::Void;
    bool dataIsByteArray = data.kind == ValueKind::Array && data.containedKind == ValueKind::I8;

    if (!(dataIsString || dataIsVoidPtr || dataIsByteArray)) {
        throw std::runtime_error("Write() only supports writing strings, void ptr's, or i8 arrays. Data paramter was of a type that's not supported.");
    }

    llvm::Value* returnValue;

    unsigned bitWidth = module->getDataLayout().getPointerSizeInBits(0);
    llvm::IntegerType* size_t_type = llvm::IntegerType::get(context, bitWidth); // size_t_type is used for when data is a void ptr or a byte array


    if (dataIsString) {
        // declares the fopen function
        llvm::FunctionCallee fprintfFn =
            module->getOrInsertFunction(
                "fprintf",
                llvm::FunctionType::get(
                    builder.getInt32Ty(),       // int
                    {
                        builder.getPtrTy(),   // FILE* file
                        builder.getPtrTy()    // const char* data
                    },
                    false                     // not variadic
                )
            );

        // calls the fopen function
        returnValue =
            builder.CreateCall(
                fprintfFn,
                {
                    file.value,
                    data.value
                },
                "write.result"
            );        
    } else if (dataIsVoidPtr || dataIsByteArray) {
        // declares the fwrite function

        llvm::FunctionCallee fwriteFn =
            module->getOrInsertFunction(
                "fwrite",
                llvm::FunctionType::get(
                    size_t_type,       // size_t return value
                    {
                        builder.getPtrTy(),       // void* memory
                        size_t_type,              // size_t size
                        size_t_type,              // size_t count
                        builder.getPtrTy()        // FILE* file
                    },
                    false                     // not variadic
                )
            );

        llvm::Value* elementSize =
            llvm::ConstantInt::get(
                size_t_type,
                static_cast<std::uint64_t>(1),
                false
            );

        llvm::Value* elementCount =
            builder.CreateIntCast(
                data.elementCount,
                size_t_type,
                false,
                "to.size_t"
            );

        // calls the fwrite function
        returnValue =
            builder.CreateCall(
                fwriteFn,
                {
                    data.value,
                    elementSize,
                    elementCount,
                    file.value
                },
                "write.result"
            );        
    }


    return TypedValue(returnValue, ValueKind::I32);
}

rabil::detail::TypedValue rabil::detail::CodeGenerator::generateReadExpression(const ReadExpression* definition) {
    TypedValue file = generateExpression(*(definition->file));

    llvm::Value* returnValue;

    unsigned bitWidth = module->getDataLayout().getPointerSizeInBits(0);
    llvm::IntegerType* size_t_type = llvm::IntegerType::get(context, bitWidth); // size_t_type is used for when data is a void ptr or a byte array

    // 100% human made
    /*
    target LLVM IR in C code
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    char *contents = malloc((size_t)size + 1);
    size_t bytesRead = fread(contents, 1, (size_t)size, file);
    contents[bytesRead] = '\0';
    */
    // ==================================== CALL THE FSEEK FUNCTION ====================================

    // declares the fseek function
    llvm::FunctionCallee fseekFn =
        module->getOrInsertFunction(
            "fseek",
            llvm::FunctionType::get(
                builder.getInt32Ty(),       // int return
                {
                    builder.getPtrTy(),   // FILE* file
                    builder.getInt32Ty(),    // long offset
                    builder.getInt32Ty()    // int origin
                },
                false                     // not variadic
            )
        );

    // calls the fseek function
    llvm::Value* seekReturnValue =
        builder.CreateCall(
            fseekFn,
            {
                file.value,
                builder.getInt32(0),
                builder.getInt32(SEEK_END)
            },
            "seek.end"
        );        

    // ==================================== CALL THE FTELL FUNCTION ====================================

    llvm::FunctionCallee ftellFn =
        module->getOrInsertFunction(
            "ftell",
            llvm::FunctionType::get(
                builder.getInt32Ty(),       // long return
                {
                    builder.getPtrTy()   // FILE* file
                },
                false                     // not variadic
            )
        );

    // calls the fseek function
    llvm::Value* size =
        builder.CreateCall(
            ftellFn,
            {
                file.value
            },
            "seek.end"
        );        
    // ==================================== CALL THE REWIND FUNCTION ====================================
    
    // declares the rewind function
    llvm::FunctionCallee rewindFn =
        module->getOrInsertFunction(
            "rewind",
            llvm::FunctionType::get(
                builder.getVoidTy(), // void return
                {
                    builder.getPtrTy() // FILE*
                },
                false
            )
        );

    // calls the rewind function
    builder.CreateCall(
        rewindFn,
        {
            file.value
        }
    );

    // ==================================== CALL THE MALLOC FUNCTION ====================================
    // we have to allocate size_t(size + 1)

    llvm::Value* size_as_size_t = builder.CreateIntCast(
        size, // byte count
        size_t_type,
        true, // Rabil integers are signed
        "malloc.size"
    );    

    llvm::Value* sizePlus1;
    if (definition->textMode) { // if we're returning a string, we need to allocate sizePlus1 space (plus 1 for null terminator)
        sizePlus1 =
            builder.CreateAdd(
                size_as_size_t,
                llvm::ConstantInt::get(size_as_size_t->getType(), 1),
                "increment"
            );
    }


    llvm::Type* sizeType = builder.getIntNTy(
        static_cast<unsigned>(sizeof(std::size_t) * 8)
    );

    llvm::FunctionType* mallocDetails = llvm::FunctionType::get(
            builder.getPtrTy(), // return type: void*
            {sizeType},         // argument: size_t byte count
            false               // not variadic
        );

    // this creates the malloc function in the callable functions
    llvm::FunctionCallee mallocFunction = module->getOrInsertFunction("malloc", mallocDetails);    

    // this calls the malloc function
    llvm::Value* mallocResultIntermeddiate;
    if (definition->textMode) { // if we're returning a string, we need to allocate sizePlus1 space (plus 1 for null terminator)
        mallocResultIntermeddiate = builder.CreateCall(mallocFunction, {sizePlus1}, "malloc.result");
    } else {
        mallocResultIntermeddiate = builder.CreateCall(mallocFunction, {size_as_size_t}, "malloc.result");
    }

    TypedValue mallocResultTyped = TypedValue(mallocResultIntermeddiate, ValueKind::Ptr, ValueKind::Void);
    mallocResultTyped.elementCount = definition->textMode ? sizePlus1 : size_as_size_t;;

    // ==================================== CALL THE FREAD FUNCTION ====================================
    // size_t bytesRead = fread(contents, 1, (size_t)size, file);

    // declares the fread function
    llvm::FunctionCallee freadFn =
        module->getOrInsertFunction(
            "fread",
            llvm::FunctionType::get(
                size_t_type,       // size_t return
                {
                    builder.getPtrTy(),     // void* buffer
                    size_t_type,            // size_t elementSize
                    size_t_type,            // size_t elementCount
                    builder.getPtrTy()      // FILE* file
                },
                false                     // not variadic
            )
        );

    llvm::Value* elementSize = llvm::ConstantInt::get(size_t_type, 1, false); // gets 1 in the type of size_t
    // calls the fread function
    llvm::Value* bytesRead = // of type size_t
        builder.CreateCall(
            freadFn,
            {
                mallocResultTyped.value, // ptr to the buffer
                elementSize,
                size_as_size_t,
                file.value
            },
            "seek.end"
        );        

    if (definition->textMode) {
        // ==================================== SET THE LAST BYTE IN THE BUFFER TO BE A NULL BYTE ====================================
        //contents[bytesRead] = '\0';

        llvm::Value* bytePtr =
            builder.CreateInBoundsGEP(
                builder.getInt8Ty(),
                mallocResultTyped.value,
                bytesRead,
                "ptr.to.last.byte.of.buffer"
            );
        
        builder.CreateStore(builder.getInt8(0), bytePtr);

        // ==================================== TRANSFORM PTR<VOID> BUFFER INTO STRING ====================================
        return TypedValue(mallocResultTyped.value, ValueKind::String); // repackage the void ptr's core llvm::Value* obj as String. Just changes the metadata. 
    } else {
        return mallocResultTyped;
    }
}

rabil::detail::TypedValue rabil::detail::CodeGenerator::generateIndexedVarExpression(const IndexedVariableExpression& indexedVariable) {
    // Look up a variable that was recorded when its let declaration
    // was generated. find() returns an iterator; end() means "not
    // present". This catches typos/use-before-declaration early.
    const auto slotIt = variables.find(indexedVariable.name);  
    if (slotIt == variables.end()) {
        throw std::runtime_error(
            "use of undeclared variable '" + indexedVariable.name + "'"
        );
    }
    ValueKind variableType = variableTypes[indexedVariable.name];
    llvm::Value* index;
    llvm::Value* element;
    switch (variableType) {
        case ValueKind::Array: {
            auto typeIt = arrayVariables.find(indexedVariable.name);
            if (typeIt == arrayVariables.end()) {
                throw std::runtime_error("unknown array: " + indexedVariable.name);
            }
            
            llvm::ArrayType* arrayType = typeIt->second;

            // The variable slot contains the pointer to the array.
            llvm::Value* arrayPointer = builder.CreateLoad(
                slotIt->second->getAllocatedType(),
                slotIt->second,
                "array.ptr"
            );
            
            if (SliceExpression* slice = dynamic_cast<SliceExpression*>(indexedVariable.index.get())) { // this branch runs if index resolves to a SliceExpression*
                TypedValue startIndex = generateExpression(*(slice->left));
                TypedValue stopIndex = generateExpression(*(slice->right));
                
                llvm::Function* function = module->getFunction(ARRAY_SLICE_GET);
                if (!function) {
                    throw std::runtime_error(
                        std::string("Tried to slice array by internally calling function '") + ARRAY_SLICE_GET + std::string("', but it was not found.\nEnsure the slice library is imported if you're using the slice operator.")
                    );
                }

                std::vector<llvm::Value*> arguments;
                arguments.push_back(arrayPointer);
                arguments.push_back(startIndex.value);
                arguments.push_back(stopIndex.value);

                llvm::Value* ptrToArray = builder.CreateCall(function, arguments, "calltmp");
                return TypedValue(ptrToArray, ValueKind::Array);
            } else {
                index = generateExpression(*(indexedVariable.index));

                // GEP indices: 0 selects the array object; index selects its element.
                llvm::Value* elementPointer = builder.CreateInBoundsGEP(
                    arrayType,
                    arrayPointer,
                    {builder.getInt32(0), index},
                    "element.ptr"
                );

                element = builder.CreateLoad(
                    arrayType->getElementType(), elementPointer, "element"
                );
                return TypedValue(element, arrayElementKinds.at(indexedVariable.name));
            }

            break;}
        case ValueKind::Ptr: {
            // name of var: indexedVariable->name
            // Expression index: indexedVariable->index
            // llvm::Value* index: index
            // AllocaInst of var: slotIt->second

            // The variable slot contains the pointer to the block of memory.
            llvm::Value* pointerToMem = builder.CreateLoad(
                slotIt->second->getAllocatedType(),
                slotIt->second,
                "array.ptr"
            );

            index = generateExpression(*(indexedVariable.index));

            // GEP indices: 0 selects the memory object; index selects its element.
            llvm::Value* elementBytePointer = builder.CreateInBoundsGEP(builder.getInt8Ty(), pointerToMem, index, "element.ptr");

            element = builder.CreateLoad(
                builder.getInt8Ty(), elementBytePointer, "element"
            );
            return TypedValue(element, ValueKind::I8); // element is of 1 byte width because we are extracting exactly one byte
            break;}
        case ValueKind::String: {
            // The variable slot contains the pointer to the array.
            // a string var stores the ptr to the first char as it's value. Here we load that ptr as arrayPointer
            llvm::Value* arrayPointer = builder.CreateLoad(
                slotIt->second->getAllocatedType(), // i8 types
                slotIt->second, // alloca inst of the var
                "array.ptr"
            );

            // indexedVariable.index is an Expression that MAY be a SliceExpression. Here we check:
            if (SliceExpression* slice = dynamic_cast<SliceExpression*>(indexedVariable.index.get())) { // this branch runs if index resolves to a SliceExpression*
                // first we have to resolve both the lhs and rhs to TypedValues

                TypedValue startIndex = generateExpression(*(slice->left));
                TypedValue stopIndex = generateExpression(*(slice->right));
                
                llvm::Function* function = module->getFunction(STRING_SLICE_GET);
                if (!function) {
                    throw std::runtime_error(
                        std::string("Tried to slice string by internally calling function '") + STRING_SLICE_GET + std::string("', but it was not found.\nEnsure the slice library is imported if you're using the slice operator.")
                    );
                }

                std::vector<llvm::Value*> arguments;
                arguments.push_back(arrayPointer);
                arguments.push_back(startIndex.value);
                arguments.push_back(stopIndex.value);

                llvm::Value* ptrToString = builder.CreateCall(function, arguments, "calltmp");
                return TypedValue(ptrToString, ValueKind::String);
            } else { // this branch runs if index resolves to a TypedValue
                index = generateExpression(*(indexedVariable.index));
                llvm::Value* elementPointer = builder.CreateInBoundsGEP(
                    builder.getInt8Ty(),  // each element is one i8 (char)
                    arrayPointer,          // pointer to the first character
                    index,                // index into the characters
                    "char.ptr"
                );

                element = builder.CreateLoad(builder.getInt8Ty(), elementPointer, "element"); // actually load the element from the element ptr
                return TypedValue(element, ValueKind::Char);
            }
            break;}
        default: {
            throw std::runtime_error("Expected indexed var expression for \"" + indexedVariable.name + "[]\" to be indexing an object of type string, ptr, or array");
            break;}
    }

}

rabil::detail::TypedValue rabil::detail::CodeGenerator::generateGEC(const Expression& expression) {
    TypedValue source = generateExpression(expression);

    if (source.kind == ValueKind::Array || source.kind == ValueKind::Ptr) {
        return TypedValue(source.elementCount, ValueKind::I32);
    } else {
        throw std::runtime_error("getElementCount() only accepts Array's or Ptr's as an argument type");
    }
}

rabil::detail::TypedValue rabil::detail::CodeGenerator::generateCATS(const Expression& expression) {
    TypedValue source = generateExpression(expression);

    if (source.kind != ValueKind::Ptr) {
        throw std::runtime_error("CATS takes a ptr to the first character of a char array, instead found non-ptr. If you intended to pass a ptr to the first char of the array, write \"CATS(array var name)\"");
    }
    return TypedValue(source.value, ValueKind::String);
}

rabil::detail::TypedValue rabil::detail::CodeGenerator::generateMalloc(const MallocExpression& definition) {
    TypedValue parameter = generateExpression(*definition.expression);

    llvm::Type* sizeType = builder.getIntNTy(
        static_cast<unsigned>(sizeof(std::size_t) * 8)
    );

    llvm::FunctionType* mallocDetails = llvm::FunctionType::get(
            builder.getPtrTy(), // return type: void*
            {sizeType},         // argument: size_t byte count
            false               // not variadic
        );

    // this creates the malloc function in the callable functions
    llvm::FunctionCallee mallocFunction = module->getOrInsertFunction("malloc", mallocDetails);    

    // this calls the malloc function
    llvm::Value* byteCount = builder.CreateIntCast(
        parameter.value,
        sizeType,
        true, // Rabil integers are signed
        "malloc.size"
    );    
    llvm::Value* irValueStorage = builder.CreateCall(mallocFunction, {byteCount}, "malloc.result");

    TypedValue returnValue = TypedValue(irValueStorage, ValueKind::Ptr, ValueKind::Void);
    returnValue.elementCount = byteCount;
    return returnValue;
}

rabil::detail::TypedValue rabil::detail::CodeGenerator::generateDeref(const DerefExpression& definition) {
    auto it = variables.find(definition.varName);

    if (it == variables.end()) {
        throw std::runtime_error("Could not find variable referenced in a deref() function");
    }

    auto target = pointerTargetKinds.find(definition.varName);
    if (target == pointerTargetKinds.end()) {
        throw std::runtime_error("unknown pointer target type");
    }

    llvm::Type* targetType = nullptr;
    switch (target->second) {
    case ValueKind::I8:    targetType = builder.getInt8Ty(); break;
    case ValueKind::I16:   targetType = builder.getInt16Ty(); break;
    case ValueKind::I32:   targetType = builder.getInt32Ty(); break;
    case ValueKind::I64:   targetType = builder.getInt64Ty(); break;
    case ValueKind::Float: targetType = builder.getDoubleTy(); break;
    case ValueKind::Bool:  targetType = builder.getInt1Ty(); break;
    case ValueKind::Char:  targetType = builder.getInt8Ty(); break;
    case ValueKind::String: targetType = builder.getPtrTy(); break;
    case ValueKind::Ptr:   targetType = builder.getPtrTy(); break;  
    default:
        throw std::runtime_error("cannot dereference this ValueKind");
    }      

    llvm::AllocaInst* slot = it->second;

    llvm::Value* derefAddress = builder.CreateLoad(slot->getAllocatedType(), slot, "derefAddress");
    llvm::Value* derefValue = builder.CreateLoad(targetType, derefAddress, "derefValue");
    return TypedValue(derefValue);
}

rabil::detail::TypedValue rabil::detail::CodeGenerator::generateArrowExpression(const ArrowExpression& definition) {
    TypedValue lhs = generateExpression(*(definition.expression));
    // converted is a intermeddiate value, sitting as the immediate return value of a cast function.
    // Converted must be assigned to something other than nullptr during a succesful cast, otherwise the function reports a false error
    llvm::Value* converted = nullptr; 
    TypedValue returnValue(lhs.value, lhs.kind, lhs.containedKind);


    if (lhs.kindIsInteger()) { // handles the conversions if the lhs is an int
        if (definition.destType == "i8") { // int -> i8
            converted = builder.CreateIntCast(
            lhs.value,              // integer value to convert
            builder.getInt8Ty(), // destination type
            true,               // signed conversion
            "casttmp"            // optional name for the generated instruction
            );
            returnValue = TypedValue(converted, ValueKind::I8);
        } else if (definition.destType == "i16") { // int -> i16
            converted = builder.CreateIntCast(
            lhs.value,              // integer value to convert
            builder.getInt16Ty(), // destination type
            true,               // signed conversion
            "casttmp"            // optional name for the generated instruction
            );
            returnValue = TypedValue(converted, ValueKind::I16);
        } else if (definition.destType == "i32") { // int -> i32
            converted = builder.CreateIntCast(
            lhs.value,              // integer value to convert
            builder.getInt32Ty(), // destination type
            true,               // signed conversion
            "casttmp"            // optional name for the generated instruction
            );
            returnValue = TypedValue(converted, ValueKind::I32);
        } else if (definition.destType == "i64") { // int -> i64
            converted = builder.CreateIntCast(
            lhs.value,              // integer value to convert
            builder.getInt64Ty(), // destination type
            true,               // signed conversion
            "casttmp"            // optional name for the generated instruction
            );
            returnValue = TypedValue(converted, ValueKind::I64);
        } else if (definition.destType == "float") { // int -> float
            converted = builder.CreateSIToFP(lhs.value, builder.getDoubleTy());
            returnValue = TypedValue(converted, ValueKind::Float);
        } else if (definition.destType == "bool") { // int -> bool
            // because there is no direct conversion natively, it essentially runs "lhs != 0"
            converted = builder.CreateICmpNE(lhs.value, llvm::ConstantInt::get(lhs.value->getType(), 0));
            returnValue = TypedValue(converted, ValueKind::Bool);
        } else if (definition.destType == "char") { // int -> char
            converted = builder.CreateIntCast(
            lhs.value,              // integer value to convert
            builder.getInt8Ty(), // destination type
            true,               // signed conversion
            "casttmp"            // optional name for the generated instruction
            );
            returnValue = TypedValue(converted, ValueKind::Char);
        } else if (definition.destType == "ptr") {
            converted = builder.CreateIntToPtr(lhs.value, builder.getPtrTy(), "integer.as.ptr");
            returnValue = TypedValue(converted, ValueKind::Ptr);
            returnValue.containedKind = ValueKind::Void;
            returnValue.elementCount = builder.getInt32(1);
        }
    } else if (lhs.kind == ValueKind::Float) { // handles the conversions if the lhs is a float
        if (definition.destType == "i8") { // float -> i8
            converted = builder.CreateFPToSI(lhs.value, builder.getInt8Ty());
        } else if (definition.destType == "i16") { // float -> i16
            converted = builder.CreateFPToSI(lhs.value, builder.getInt16Ty());
        } else if (definition.destType == "i32") { // float -> i32
            converted = builder.CreateFPToSI(lhs.value, builder.getInt32Ty());
        } else if (definition.destType == "i64") { // float -> i64
            converted = builder.CreateFPToSI(lhs.value, builder.getInt64Ty());
        } else if (definition.destType == "float") { // float -> float
            converted = lhs.value;
        } else if (definition.destType == "bool") { // float -> bool
            // because there is no direct conversion natively, it essentially runs "lhs != 0.0"
            converted = builder.CreateFCmpONE(lhs.value, llvm::ConstantFP::get(lhs.value->getType(), 0.0));
        }
    } else if (lhs.kind == ValueKind::Bool) { // handles the conversions if the lhs is a bool
        if (definition.destType == "i8") { // bool -> i8
            converted = builder.CreateIntCast(lhs.value, builder.getInt1Ty(), true, "casttmp");
            returnValue = TypedValue(converted, ValueKind::I8);
        } else if (definition.destType == "i16") { // bool -> i16
            converted = builder.CreateIntCast(lhs.value, builder.getInt1Ty(), true, "casttmp");
            returnValue = TypedValue(converted, ValueKind::I16);
        } else if (definition.destType == "i32") { // bool -> i32
            converted = builder.CreateIntCast(lhs.value, builder.getInt1Ty(), true, "casttmp");
            returnValue = TypedValue(converted, ValueKind::I32);
        } else if (definition.destType == "i64") { // bool -> i64
            converted = builder.CreateIntCast(lhs.value, builder.getInt1Ty(), true, "casttmp");
            returnValue = TypedValue(converted, ValueKind::I64);
        } else if (definition.destType == "float") { // bool -> float
            converted = builder.CreateSIToFP(lhs.value, builder.getDoubleTy());
            returnValue = TypedValue(converted, ValueKind::Float);
        } else if (definition.destType == "bool") { // bool -> bool
            converted = lhs.value;
            returnValue = TypedValue(converted, ValueKind::Bool);
        }
    } else if (lhs.kind == ValueKind::Ptr) { // handles the conversions if the lhs is a ptr
        if (lhs.containedKind != ValueKind::Void) {
            throw std::runtime_error("Only void pointers can be cast to a new type.");
        }

        if (definition.destType == "string") {
            converted = lhs.value;
            returnValue = TypedValue(converted, ValueKind::String);
        } else if (definition.destType == "i8") {
            llvm::Value* converted = builder.CreateLoad(builder.getInt8Ty(), lhs.value, "casttmp");
            returnValue = TypedValue(converted, ValueKind::I8);
        } else if (definition.destType == "i16") {
            llvm::Value* converted = builder.CreateLoad(builder.getInt16Ty(), lhs.value, "casttmp");
            returnValue = TypedValue(converted, ValueKind::I16);
        } else if (definition.destType == "i32") {
            llvm::Value* converted = builder.CreateLoad(builder.getInt32Ty(), lhs.value, "casttmp");
            returnValue = TypedValue(converted, ValueKind::I32);
        } else if (definition.destType == "i64") {
            llvm::Value* converted = builder.CreateLoad(builder.getInt64Ty(), lhs.value, "casttmp");
            returnValue = TypedValue(converted, ValueKind::I64);
        } else if (definition.destType == "char") {
            llvm::Value* converted = builder.CreateLoad(builder.getInt8Ty(), lhs.value, "casttmp");
            returnValue = TypedValue(converted, ValueKind::Char);
        } else if (definition.destType == "bool") {
            llvm::Value* converted = builder.CreateLoad(builder.getInt1Ty(), lhs.value, "casttmp");
            returnValue = TypedValue(converted, ValueKind::Bool);
        } else if (definition.destType == "array") {
            converted = lhs.value;
            returnValue = TypedValue(converted, ValueKind::Array, getValueKind(definition.arrayElemType));
            returnValue.elementCount = builder.getInt32(definition.numOfElements);
            returnValue.arrayType = llvm::ArrayType::get(
                getFunctionType(definition.arrayElemType),
                definition.numOfElements
            );
        }
    }

    if (converted == nullptr) {
        throw std::runtime_error("Type casting unsuccesful");
    }
    return returnValue;
}

rabil::detail::TypedValue rabil::detail::CodeGenerator::generateNewExpression(const NewExpression& newExpression) {
    if (newExpression.type == "i8") {
        return TypedValue(builder.getInt8(0), ValueKind::I8);
    }
    if (newExpression.type == "i16") {
        return TypedValue(builder.getInt16(0), ValueKind::I16);
    }
    if (newExpression.type == "i32") {
        return TypedValue(builder.getInt32(0), ValueKind::I32);
    }
    if (newExpression.type == "i64") {
        return TypedValue(builder.getInt64(0), ValueKind::I64);
    }
    if (newExpression.type == "string") {
        return generateString(std::string());
    }
    if (newExpression.type == "char") {
        return TypedValue(builder.getInt8(0), ValueKind::Char);
    }

    if (newExpression.type == "float") {
        return TypedValue(llvm::ConstantFP::get(builder.getDoubleTy(), 0.0), ValueKind::Float);
    }
    if (newExpression.type == "bool") {
        return TypedValue(builder.getInt1(false), ValueKind::Bool);
    }
    if (newExpression.type == "ptr") {
        return TypedValue(llvm::ConstantPointerNull::get(builder.getPtrTy()), ValueKind::Ptr);
    }
    if (newExpression.type == "array") {
        return TypedValue(llvm::ConstantPointerNull::get(builder.getPtrTy()), ValueKind::Array);
    }
    if (newExpression.type == "void") {
        return TypedValue(builder.getInt8(0), ValueKind::Void);
    }


    throw std::runtime_error(std::string("Type '") + newExpression.type + std::string("' is unsupported for the new() function"));

}

rabil::detail::TypedValue rabil::detail::CodeGenerator::generateCallExpression(const FunctionCallExpression& call) {
//   fields of FunctionCallExpression  
//    std::string functionName;
//    std::vector<std::unique_ptr<Expression>> arguments;

    llvm::Function* function = module->getFunction(call.functionName);
    if (!function) {
        throw std::runtime_error(
            "unknown function '" + call.functionName + "'"
        );
    }
    if (call.arguments.size() != function->arg_size()) {
        throw std::runtime_error(
            "wrong number of arguments for function '" + call.functionName + "'"
        );
    }
    std::vector<llvm::Value*> arguments;
    const auto expectedTypes = functionParameterTypes.find(call.functionName);
    if (expectedTypes == functionParameterTypes.end() ||
        expectedTypes->second.size() != call.arguments.size()) {
        throw std::runtime_error(
            "missing parameter type metadata for call to '" +
            call.functionName + "'"
        );
    }

    for (std::size_t i = 0; i < call.arguments.size(); ++i) {
        TypedValue argument = generateExpression(*call.arguments[i]);
        auto parameter = function->arg_begin();
        std::advance(parameter, static_cast<std::ptrdiff_t>(i));
        const FunctionParameterType& expected = expectedTypes->second.at(i);
        bool parameterMatches = false;

        if (expected.kind == FunctionParameterKind::Scalar) {
            parameterMatches =
                argument->getType() == parameter->getType() &&
                argument.kind == getValueKind(expected.type);
        } else if (expected.kind == FunctionParameterKind::Pointer) {
            parameterMatches =
                argument->getType() == parameter->getType() &&
                argument.kind == ValueKind::Ptr &&
                argument.containedKind == getValueKind(expected.targetType);
        } else {
            parameterMatches =
                argument->getType() == parameter->getType() &&
                argument.kind == ValueKind::Array &&
                argument.containedKind == getValueKind(expected.targetType);

            llvm::ArrayType* actualArrayType = nullptr;
            if (const auto* variable =
                    dynamic_cast<const VariableExpression*>(
                        call.arguments[i].get()
                    )) {
                const auto arrayType = arrayVariables.find(variable->name);
                if (arrayType != arrayVariables.end()) {
                    actualArrayType = arrayType->second;
                }
            } else if (auto* alloca =
                           llvm::dyn_cast<llvm::AllocaInst>(argument.value)) {
                actualArrayType = llvm::dyn_cast<llvm::ArrayType>(
                    alloca->getAllocatedType()
                );
            }

            const llvm::ArrayType* expectedArrayType =
                llvm::ArrayType::get(
                    getFunctionType(expected.targetType),
                    expected.arraySize
                );
            parameterMatches =
                parameterMatches &&
                actualArrayType == expectedArrayType;
        }

        if (!parameterMatches) {
            throw std::runtime_error(
                "argument type mismatch in call to '" + call.functionName + "'"
            );
        }
        arguments.push_back(argument.value);
    }
    llvm::Value* result = builder.CreateCall(function, arguments, "calltmp");
    const auto returnKind = functionReturnKinds.find(call.functionName);
    if (returnKind == functionReturnKinds.end()) {
        return TypedValue(result);
    }
    return TypedValue(result, returnKind->second);

}   

rabil::detail::TypedValue rabil::detail::CodeGenerator::generateUnaryExpression(const UnaryExpression& unary) {
    // Address-of applies to a named variable's existing stack slot. Returning
    // that slot preserves its address and records what type it points to.
    if (unary.op == TokenType::Ampersand) {
        const auto* variable =
            dynamic_cast<const VariableExpression*>(unary.operand.get());
        if (!variable) {
            throw std::runtime_error("address-of requires a variable name");
        }
        const auto slot = variables.find(variable->name);
        if (slot == variables.end()) {
            throw std::runtime_error(
                "cannot take the address of undeclared variable '" +
                variable->name + "'"
            );
        }
        const auto kind = variableTypes.find(variable->name);
        if (kind == variableTypes.end()) {
            throw std::runtime_error(
                "missing ValueKind for variable '" + variable->name + "'"
            );
        }
        TypedValue returnValue = TypedValue(slot->second, ValueKind::Ptr, kind->second);
        returnValue.elementCount = builder.getInt32(1);
        return returnValue;
    }

    // A unary expression has one child, such as the "5" in "-5".
    // Generate that child first so operand is an LLVM Value.
    TypedValue operand = generateExpression(*(unary.operand));

    // The parser currently only creates unary minus. Keep this check
    // explicit so new unary operators cannot silently get wrong IR.
    if (!(unary.op == TokenType::Minus || unary.op == TokenType::Not || unary.op == TokenType::Ampersand)) {
        throw std::runtime_error("unsupported unary operator");
    }
    if (unary.op == TokenType::Minus) {
        // Floating-point and integer negation use different LLVM
        // instructions. isFloatingPointTy()/isIntegerTy() inspect type.
        if (operand.kind == ValueKind::Float) {
            return TypedValue(
                builder.CreateFNeg(operand.value, "negtmp"), operand.kind
            );
        }
        if (operand->getType()->isIntegerTy()) {
            return TypedValue(
                builder.CreateNeg(operand.value, "negtmp"), operand.kind
            );
        }

        // For example, a string cannot be negated.
        throw std::runtime_error("unary '-' requires a number");
    } else if (unary.op == TokenType::Not) {
        if (operand.kind == ValueKind::Bool) {
            return TypedValue(
                builder.CreateNot(operand.value, "notTmp"), ValueKind::Bool
            );
        }
        throw std::runtime_error("unary 'not' operator requires a Bool");
    } else {
        throw std::runtime_error("I don't even know how you managed to get this error.");
    }
    throw std::runtime_error("I don't even know how you managed to get this error.");
}

// Generate arithmetic for a node such as "left + right".
rabil::detail::TypedValue rabil::detail::CodeGenerator::generateBinaryExpression(const BinaryExpression& expression) {
    // Recursion means each child can itself be a literal, variable, or
    // nested expression. For "2 + 3 * 4", the parser's AST already
    // preserves the correct order, and these calls generate its children.
    TypedValue left = generateExpression(*expression.left);
    TypedValue right = generateExpression(*expression.right);


    if (expression.op == TokenType::Equal) {
        bool sameType = left->getType() == right->getType() &&
                        left.kind == right.kind;
        if (!sameType) {
            throw std::runtime_error("Cannot compare values of different types"); 
        }

        if (left->getType()->isIntegerTy()) {
            return builder.CreateICmpEQ(left, right, "intEqualityTmp");
        } else if (left->getType()->isFloatingPointTy()) {
            return builder.CreateFCmpOEQ(left, right, "floatEqualityTmp");
        } else {
            throw std::runtime_error("Tried to use a non-valid type in an equality operator. Valid types are all integer types, floats, and bools.");
        }
    
    } else if (expression.op == TokenType::NotEq) {
        bool sameType = left->getType() == right->getType() &&
                        left.kind == right.kind;
        if (!sameType) {
            throw std::runtime_error("Cannot compare values of different types"); 
        }

        if (left->getType()->isIntegerTy()) {
            return builder.CreateICmpNE(left, right, "intInEqualityTmp");
        } else if (left->getType()->isFloatingPointTy()) {
            return builder.CreateFCmpONE(left, right, "floatInEqualityTmp");
        } else {
            throw std::runtime_error("Tried to use a non-valid type in an equality operator. Valid types are all integer types, floats, and bools.");
        }

    } else if (expression.op == TokenType::GtrOrEq) {
        bool sameType = left->getType() == right->getType() &&
                        left.kind == right.kind;
        if (!sameType) {
            throw std::runtime_error("Cannot compare values of different types"); 
        }

        if (left->getType()->isIntegerTy()) {
            return builder.CreateICmpSGE(left, right, "intGtrOrEqTmp");
        } else if (left->getType()->isFloatingPointTy()) {
            return builder.CreateFCmpOGE(left, right, "floatGtrOrEqmp");
        } else {
            throw std::runtime_error("Tried to use a non-valid type in an equality operator. Valid types are all integer types, floats, and bools.");
        }

    } else if (expression.op == TokenType::LessOrEq) {
        bool sameType = left->getType() == right->getType() &&
                        left.kind == right.kind;
        if (!sameType) {
            throw std::runtime_error("Cannot compare values of different types"); 
        }

        if (left->getType()->isIntegerTy()) {
            return builder.CreateICmpSLE(left, right, "intLessOrEqTmp");
        } else if (left->getType()->isFloatingPointTy()) {
            return builder.CreateFCmpOLE(left, right, "floatLessOrEqTmp");
        } else {
            throw std::runtime_error("Tried to use a non-valid type in an equality operator. Valid types are all integer types, floats, and bools.");
        }

    } else if (expression.op == TokenType::And) {
        bool sameType = left.kind == right.kind &&
                        left->getType()->isIntegerTy(1) &&
                        right->getType()->isIntegerTy(1);
        if (!sameType) {
            throw std::runtime_error("Cannot do logical and on values that aren't of type Bool"); 
        }

        return builder.CreateLogicalAnd(left, right, "andtmp");

    } else if (expression.op == TokenType::Or) {
        bool sameType = left.kind == right.kind &&
                        left->getType()->isIntegerTy(1) &&
                        right->getType()->isIntegerTy(1);
        if (!sameType) {
            throw std::runtime_error("Cannot do logical or on values that aren't of type Bool"); 
        }

        return builder.CreateLogicalOr(left, right, "andtmp");
    
    } else if (expression.op == TokenType::Greater) {
        bool sameType = left->getType() == right->getType() &&
                        left.kind == right.kind;
        if (!sameType) {
            throw std::runtime_error("Cannot compare values of different types");
        }
        if (left->getType()->isIntegerTy()) {
            return builder.CreateICmpSGT(left, right, "intGreaterTmp");
        } else if (left->getType()->isFloatingPointTy()) {
            return builder.CreateFCmpOGT(left, right, "fltGreaterTmp");
        } else {
            throw std::runtime_error("Tried to use a non-valid type in an equality operator. Valid types are all integer types, floats, and bools.");
        }
        
    } else if (expression.op == TokenType::Less) {
        bool sameType = left->getType() == right->getType() &&
                        left.kind == right.kind;
        if (!sameType) {
            throw std::runtime_error("Cannot compare values of different types");
        }
        if (left->getType()->isIntegerTy()) {
            return builder.CreateICmpSLT(left, right, "intLessTmp");
        } else if (left->getType()->isFloatingPointTy()) {
            return builder.CreateFCmpOLT(left, right, "fltLessTmp");
        } else {
            throw std::runtime_error("Tried to use a non-valid type in an equality operator. Valid types are all integer types, floats, and bools.");
        }

    } else {
        // Ask LLVM what type each generated value has. Arithmetic is only
        // supported for integer and floating-point values in this backend.
        const bool leftIsFloat = left->getType()->isFloatingPointTy();
        const bool rightIsFloat = right->getType()->isFloatingPointTy();

        // A pointer here would mean a string was used in arithmetic, e.g.
        // "hello" + 2. Report a useful language error instead of asking LLVM
        // to build an invalid add instruction.
        if ((!leftIsFloat && !left->getType()->isIntegerTy()) ||
            (!rightIsFloat && !right->getType()->isIntegerTy())) {
                // TEMPORARY
                left->getType()->print(llvm::errs());
                llvm::errs() << '\n';
            throw std::runtime_error("arithmetic operators require numbers");
        }

        const bool useFloatingPoint = leftIsFloat && rightIsFloat;
        if (left.kind != right.kind) {
            throw std::runtime_error(
                "arithmetic operands must have the same Rabil type"
            );
        }
        if (leftIsFloat != rightIsFloat) {
            throw std::runtime_error("Either the lhs or rhs of a arithmatic operation is a float where an integer is expected.");
        }
        if (useFloatingPoint) {

            // LLVM has separate arithmetic instructions for doubles. "F" in
            // FAdd/FSub/FMul/FDiv means floating point. The final string is a
            // temporary name to make the printed IR easier for a human to read.
            switch (expression.op) {
                case TokenType::Plus:
                    return TypedValue(builder.CreateFAdd(left, right, "addtmp"), left.kind);
                case TokenType::Minus:
                    return TypedValue(builder.CreateFSub(left, right, "subtmp"), left.kind);
                case TokenType::Star:
                    return TypedValue(builder.CreateFMul(left, right, "multmp"), left.kind);
                case TokenType::Slash:
                    return TypedValue(builder.CreateFDiv(left, right, "divtmp"), left.kind);
                case TokenType::Modulo:
                    return TypedValue(builder.CreateFRem(left, right, "remtmp"), left.kind);
                default:
                    // This should only happen if the parser gains a new
                    // binary operator without adding support here.
                    throw std::runtime_error("unsupported binary operator");
            }
        }

        // If neither operand was a float, both are integers. Integer
        // operations use the non-F LLVM instruction names.
        switch (expression.op) {
            case TokenType::Plus:
                return TypedValue(builder.CreateAdd(left, right, "addtmp"), left.kind);
            case TokenType::Minus:
                return TypedValue(builder.CreateSub(left, right, "subtmp"), left.kind);
            case TokenType::Star:
                return TypedValue(builder.CreateMul(left, right, "multmp"), left.kind);
            case TokenType::Slash:
                // Lumen integer literals are signed, so use signed division.
                return TypedValue(builder.CreateSDiv(left, right, "divtmp"), left.kind);
            case TokenType::Modulo:
                return TypedValue(builder.CreateSRem(left, right, "remtmp"), left.kind);
            default:
                // As above, fail clearly for any operator not implemented.
                throw std::runtime_error("unsupported binary operator");
        }
    }
}

// Implement Lumen's print(expression) by calling the C printf function.
// There's no LLVM support for signed vs unsigned, so all formatting strings use the signed version, even for unsigned values.
rabil::detail::TypedValue rabil::detail::CodeGenerator::generatePrint(const Expression& expression) {
    // Generate the expression first. For a normal value, this is the value
    // printf will receive. For an array, it is the pointer to array storage.
    TypedValue value = generateExpression(expression);

    // LLVM uses opaque pointers, so a pointer's LLVM type does not reveal
    // whether it points to an array. An array expression returns its alloca
    // directly; an array variable returns a pointer loaded from its slot.
    llvm::Value* arrayStorage = nullptr;
    llvm::ArrayType* arrayType = nullptr;
    if (value.kind == ValueKind::Array) {
      if (auto* allocation = llvm::dyn_cast<llvm::AllocaInst>(value.value)) {
        arrayType = llvm::dyn_cast<llvm::ArrayType>(
            allocation->getAllocatedType()
        );
        if (arrayType) {
            arrayStorage = allocation;
        }
      } else if (const auto* variable =
                   dynamic_cast<const VariableExpression*>(&expression)) { // try to cast the generic expression to a variable expression
        const auto found = arrayVariables.find(variable->name);
        if (found != arrayVariables.end()) {
            arrayType = found->second;
            arrayStorage = value.value;
        }
      }
    }

    // Choose a printf format for one scalar. The array branch calls this
    // helper once per element, while an ordinary print calls it once.
    // Boolean values are converted to the strings "true" and "false" first.
    auto makeFormat = [&](TypedValue& item, bool addNewline) {
        const char* newline = addNewline ? "\n" : "";
        std::string formatText;

        if (item.kind == ValueKind::Float) {
            formatText = std::string("%g") + newline;
        } else if (item.kind == ValueKind::Bool) {
            llvm::Value* trueText = createStringPointer("true", "booltrue");
            llvm::Value* falseText = createStringPointer("false", "boolfalse");
            item.value = builder.CreateSelect(
                item.value, trueText, falseText, "booltext"
            );
            formatText = std::string("%s") + newline;
        } else if (item.kind == ValueKind::Char) {
            formatText = std::string("%c") + newline;
        } else if (item.kind == ValueKind::I8) {
            formatText = std::string("%hhd") + newline;
        } else if (item.kind == ValueKind::I16) {
            formatText = std::string("%hd") + newline;
        } else if (item.kind == ValueKind::I32) {
            formatText = std::string("%d") + newline;
        } else if (item.kind == ValueKind::I64) {
            formatText = std::string("%lld") + newline;
        } else if (item.kind == ValueKind::String) {
            // String array elements are pointers to null-terminated text.
            formatText = std::string("%s") + newline;
        } else if (item.kind == ValueKind::Ptr) {
            formatText = std::string("%p") + newline;
        } else {
            throw std::runtime_error(
                "print(...) cannot print this value type"
            );
        }

        return createStringPointer(formatText, "format");
    };

    if (arrayType) {
        // printf cannot print an LLVM array aggregate in one call. Print a
        // bracket, each element, and a closing bracket instead.
        auto printText = [&](const std::string& text) {
            llvm::Value* textPointer = createStringPointer(text, "array.text");
            llvm::Value* textFormat = createStringPointer("%s", "array.format");
            return builder.CreateCall(
                getPrintf(), {textFormat, textPointer}, "array.print"
            );
        };

        llvm::Value* lastPrintCall = printText("[");
        llvm::Type* elementType = arrayType->getElementType();

        // The array length is known at compile time, so this C++ loop emits
        // one small group of LLVM instructions for each element.
        for (std::uint64_t index = 0;
             index < arrayType->getNumElements();
             ++index) {
            if (index != 0) {
                lastPrintCall = printText(", ");
            }

            // The first GEP index selects the array object (zero); the
            // second selects the element inside that array.
            llvm::Value* elementPointer = builder.CreateInBoundsGEP(
                arrayType,
                arrayStorage,
                {builder.getInt32(0), builder.getInt32(index)},
                "array.element.ptr"
            );

            // printf needs the value, not its address, so load the element.
            llvm::Value* elementValue = builder.CreateLoad(
                elementType,
                elementPointer,
                "array.element"
            );
            TypedValue typedElement(elementValue, value.containedKind);
            llvm::Value* elementFormat = makeFormat(typedElement, false);
            lastPrintCall = builder.CreateCall(
                getPrintf(), {elementFormat, typedElement.value}, "array.element.print"
            );
        }

        // Finish the line and return the last printf result, matching the
        // existing behavior where print(...) returns printf's result.
        lastPrintCall = printText("]\n");
        return lastPrintCall;
    }

    // For a non-array expression, keep the normal one-value printf path.
    llvm::Value* format = makeFormat(value, true);
    return TypedValue(
        builder.CreateCall(getPrintf(), {format, value.value}, "printresult"),
        ValueKind::I32
    );
}
    
rabil::detail::TypedValue rabil::detail::CodeGenerator::generateInputExpression(const InputExpression& definition) {
    // Evaluate the requested capacity. Its LLVM value is only known at
    // runtime, so keep it as an LLVM Value instead of trying to use it as a
    // C++ integer or as the length of an ArrayType.
    TypedValue requestedSize = generateExpression(*definition.expression);
    if (!requestedSize->getType()->isIntegerTy()) {
        throw std::runtime_error("input(...) buffer size must be an integer");
    }

    // fgets takes its size argument as a C int (i32). Convert the requested
    // integer to that type so the same runtime value can be passed to fgets
    // and used as the dynamic element count for CreateAlloca.
    llvm::Value* bufferSize = builder.CreateIntCast(
        requestedSize.value,
        builder.getInt32Ty(),
        true,
        "input.capacity"
    );

    llvm::Type* ptrTy = builder.getPtrTy();

    auto fgetsFn = module->getOrInsertFunction(
        "fgets",
        llvm::FunctionType::get(
            ptrTy,
            {ptrTy, builder.getInt32Ty(), ptrTy},
            false
        )
    );

    // CreateAlloca's second argument is an LLVM value containing the number
    // of elements to allocate. Since bufferSize is generated at runtime, this
    // allocates that many i8 bytes dynamically on the stack.
    llvm::Value* storage =
        builder.CreateAlloca(builder.getInt8Ty(), bufferSize, "input.storage");

    // A scalar-element alloca with a runtime count already points to its
    // first element, so storage itself is the char buffer passed to C calls.
    llvm::Value* buffer = storage;
    // If fgets sees EOF before reading anything, it leaves the buffer
    // untouched. Initialize it so the returned string is still empty.
    builder.CreateStore(builder.getInt8(0), buffer);

    // On Windows, stdin is exposed by the UCRT through this accessor.
    // Its index 0 is the standard input stream.
    llvm::FunctionCallee getStdin = module->getOrInsertFunction(
        "__acrt_iob_func",
        llvm::FunctionType::get(
            ptrTy,
            {builder.getInt32Ty()},
            false
        )
    );
    llvm::Value* stdinValue =
        builder.CreateCall(getStdin, {builder.getInt32(0)}, "stdin");

    builder.CreateCall(
        fgetsFn,
        {buffer, bufferSize, stdinValue},
        "input.result"
    );

    // strcspn returns the first index containing either carriage return
    // or newline, or the index of the string terminator if neither exists.
    llvm::Type* sizeType = builder.getIntNTy(
        static_cast<unsigned>(sizeof(std::size_t) * 8)
    );
    llvm::FunctionCallee findLineEnd = module->getOrInsertFunction(
        "strcspn",
        llvm::FunctionType::get(sizeType, {ptrTy, ptrTy}, false)
    );
    llvm::Value* lineEnd = builder.CreateCall(
        findLineEnd,
        {buffer, createStringPointer("\r\n", "input.linebreaks")},
        "input.length"
    );
    llvm::Value* terminator = builder.CreateInBoundsGEP(
        builder.getInt8Ty(), buffer, lineEnd, "input.terminator"
    );
    builder.CreateStore(builder.getInt8(0), terminator);

    return TypedValue(buffer, ValueKind::String);
}
    // Return a string describing the LLVM type produced by an expression.
rabil::detail::TypedValue rabil::detail::CodeGenerator::generateTypeOf(const Expression& expression) {
    TypedValue generated = generateExpression(expression);
    std::string typeName;
    if (generated.kind == ValueKind::Bool) {
        typeName = "bool";
    } else if (generated.kind == ValueKind::Char) {
        typeName = "char";
    } else if (generated.kind == ValueKind::I8) {
        typeName = "i8";
    } else if (generated.kind == ValueKind::I16) {
        typeName = "i16";
    } else if (generated.kind == ValueKind::I32) {
        typeName = "i32";
    } else if (generated.kind == ValueKind::I64) {
        typeName = "i64";
    } else if (generated.kind == ValueKind::Float) {
        typeName = "float";
    } else if (generated.kind == ValueKind::String) {
        typeName = "string";
    } else if (generated.kind == ValueKind::Ptr) {
        typeName = "ptr";
    } else if (generated.kind == ValueKind::Array) {
        typeName = "array";
    } else {
        throw std::runtime_error(
            "typeOf(...) does not support this LLVM value type"
        );
    }

    return TypedValue(
        createStringPointer(typeName, "typeof"), ValueKind::String
    );
}

