## Need to implement:

- **Support for indexed reassignment for strings**
- **macro's**
- **file I/O**
- **Add switch case statements**
- **Add support for enums**
- **Split the pre-processor stage into a unique file with a unique class**
- **Add structs**
- **Add format(|string|, |vec<string>|)**
- **Add Cmd function expression**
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

### How to add a new statement/expression type to the compiler:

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
8. Create the new function in Parser.cpp to parse the new statement/expression. Model it after the other parse functions in this file, ideally copying and pasting the structure of an existing function with a similar syntax. It should create the new AST node of the node type you created in step 2 and return it. Remember that the parseAddition() function should be called when you expect an expression to be returned.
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
