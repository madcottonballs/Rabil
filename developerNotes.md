## Need to implement:

- **Support for indexed reassignment for strings**
- **macro's (#const)**
- **Add switch case statements**
- **Add structs**
- **Add format(|string|, |vec<string>|)**
- **Add increment and decrement operators**
- **Add support for slice operator for string-set, array-get, array-set, ptr-get, ptr-set**
- **Need to test enum's within namespaces**
- **Need to refactor the parsing stage, split it into expressions, statements, and then control flow**

## How to compile Rabil compiler:

- From the Rabil top directory, call "cmake --build build"

## How to compile Rabil files:

- The syntax to test during development is ".\build\Debug\rabil.exe --emit-exe (origin filename).rab (output filename).exe"

## Compiler developer notes:

- Build with "cmake --build build --config Debug"
- Generate IR with ".\build\Debug\rabil.exe --emit-ir (filename)"

- By default, this writes a .ll file beside the source file. For example:
  - ".\build\Debug\rabil.exe --emit-ir .\tests\test.rab"
  - creates ".\tests\test.ll"
- To choose a different output path, add it after the source filename:
  - ".\build\Debug\rabil.exe --emit-ir .\tests\test.rab output.ll"
- To print IR in the terminal instead, use "-" as the output path:
  - ".\build\Debug\rabil.exe --emit-ir .\tests\test.rab -"

- The compiler operates through 4 stages.
  - Stage 1: Pre-processor. Pre-processor statements such as #insert or #const, also including macroes, are resolved. Single line as well as multi-line comments are stripped. Libraries have their source files copied into the working file. All source files in the build are combined into the working file. 
  - Stage 2: Lexer. The lexer takes the string that stores the working file that was emitted by the pre-processor and converts it into A vector of tokens. Each token is an instance of the Token class and has a TokenType field representing it's significance while some tokens have values that give them extra meaning (int literal, bool literal, etc).
  - Stage 3: Parser. The parser takes the token vector representing the user build and converts it into an **A**bstract **S**yntax **T**ee (AST). The parser goes token by token, consuming them and emitting AST nodes that represent the logic of the tokens. For example, if it is parsing a statement and the statement expects an expression at a certain token, it calls the parseAddition() function which consumes tokens representing an expression (for example, i32:"5" Plus:"+" i32:"3") and emits an AST node of type BinaryExpression with a .op (operator) field which contains the TokenType of the operator (for example, an addition expression would have the field be TokenType::Plus). It also has a .left field which holds a sub-node that must be of a pointer to an instance of the class Expression or a class that inherits from Expression (an i32Literal node would also count as an Expression as it inherits from the Expression class). Simplified, this means there's a .left field for an instance of the BinaryExpression class, a .right field, and a .op field. .left and .right are ALSO both expressions that could simply be a literal or it could easily be a dozen sub-nodes deep, which would occur when you add a number after a complicated operation.  
  - Stage 4: 
    - LLVM-Intermeddiate-Representation-Generation. By this point, the program is now represented as an AST, with top-level statements as well as top-level functions, structs, and namespaces being stored in a vector of sub-nodes to the program root-node. The root-node then goes sub-node by sub-node, and each sub-node resolves and emits IR to generate it's own sub-nodes in a recursive manner. 
  
    - At the very deepest nodes of the AST, IR generation is very basic: see an i32 literal, emit a TypedValue which has the fields .value and .kind, as well as much more metadata stored for each value in a program, including .containedKind as well as .elementCount. Kind is a synonym for type. .kind as well as .containedKind are compile-time metadat about the value's type information. For i32 arrays, .kind would be ValueKind::Array, and .containedKind would be ValueKind::I32. .elementCount is a runtime llvm::Value* that stores how many elements the object has. For void ptr's, this stores how many bytes allocated to it by malloc or calloc. For arrays, this stores the element count, and along with .containedKind represents the elements in the array. The .elementCount field is accessed by the Rabil getElementCount() function. Strings do not make use of the .elementCount field (a field of the TypedValue class), instad the element count is found out via the string library function strings.strLength();

### How to add a new statement/expression function to the compiler:

- **======== DESIGNING & DOCUMENTING STAGE ========**

1. Firstly, you need to decide whether to add this to the core language or the stdlib. Consider how complicated the IR generation stage would be. If you're adding it to the core language, proceed. Decide if this is statement or an expression. A statement is a command, while an expression returns a value.
2. Add the function to the README.md file.
3. Design the AST node for it, inheriting from either Statement or Expression class, add this to AST.hpp.
- **======== TOKENIZING STAGE ========**

4. In Token.hpp add a new token type for the statement/expression.
5. In Lexer.cpp go into the closePreviousToken() function and add a case for the new token type inthe right section. This is where you will define how the lexer recognizes the new statement/expression. Model your case after the other cases in this function. It should add a token of the new token type to the tokens vector.
- **======== PARSING STAGE ========**

6. If the new token is a statement, add a check() for it in Parser.cpp in the parseStatement() function. If it is an expression, add a match() for it in parsePrimary() instead. Model your check/match after the other checks/matches in these functions. It should call a new function that you will create to parse the new statement/expression.
7. Add the declaration of your new function to the Parser.hpp file.
8. 
  - Create the next function to parse the new statement/expression.
  - If you're parsing control flow, put it in Parsing_controlFlow.cpp, if you're adding an expression, add it to Parsing_expressions.cpp, if you're adding a statement, add it to Parsing_statements.cpp, if you're adding a File IO function, add it to Parsing_FileIO.cpp. The core Parser.cpp file dispatches to other parser files by calling their functions through it's parsePrimary() and parseStatement() root functions.
  - Model it after the other parser functions in Parser's family of files, ideally copying and pasting the structure of an existing function with a similar syntax. It should create the new AST node of the node type you created in step 2 and return it. 
  - Remember that the parseAddition() function should be called when you expect an expression to be returned.
- **======== IR GENERATION STAGE ========**

9. In this stage, you will create a function to generate the LLVM IR. There are 3 different routes to take depending on whether your new keyword is a control flow statement, a statement, or an expression. Add the declaration of your new function to the IRGeneratorInternal.hpp file. I suggest doing this before defining it. Remember the master function that calls generateStatement() is generate() in IRGenerator.cpp.

- If your new keyword is a control flow statement, add it's case to the statements.cpp file under the function generateStatement(). The function to generate the IR should be put in controlFlow.cpp.

- If your new keyword is a statement, add it's case to the statements.cpp file under the function generateStatement(). Model your new case after the other cases in this function. It should generate the LLVM IR for the new statement. Generate a new function that takes your new AST node type as an argument and generates the LLVM IR for it.

- If your new keyword is an expression, add it's case to the expressions.cpp file under the function generateExpression(). Model your new case after the other cases in this function. It should generate the LLVM IR for the new expression. Create a new function that takes your new AST node type as an argument and generates the LLVM IR for it.

- **======== TESTING STAGE ========**

10. Test extensively. Make sure to test all edge cases and error cases. Add tests to the tests directory.

## LLVM IR notes:

- store [type] [origin], ptr [dest], align [size divisible by]

## quick DEVELOPMENT commands:

- `cmake --build build` (compiles the compiler)
- `.\build\Debug\rabil.exe --emit-exe "tests/test.rab" "tests/test.exe"` (uses Rabil compiler to compile a test program to an exe)
- `.\build\Debug\rabil.exe --emit-ir "tests/test.rab" "tests/test.ll"` (uses Rabil compiler to compile a test program to the llvm ir)
- `.\tests/test.exe` (runs the generated test exe)
- `python clearGeneratedTestFiles.py` (clears all generated test exe and llvm ir files)

### How enums work
Enums are stored in the Parser map "enums", which stores the enum name as well as all of it's field names and field values. Every time parseEnumStatement() comes, it adds to its enum map. It also emits an EnumStatement AST node which is later ignored by the top level statement processor in IRGenerator.cpp because all the processing of the enum statements happens in the parser. When the parser comes across an identifier which is also a key in the enums map, it checks if the token after the dot is a field name of that enum. If it is, it consumes the enum name, dot, and field name and replaces it with the field value which is an AST node of an i32Literal.
