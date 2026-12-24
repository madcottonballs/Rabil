Rabil is the working title for this project. 
Development started on December 1st, 2026. 
This is an LLVM compiler written in C++.

How to compile Rabil compiler:
    From the Rabil top directory, call "cmake --build build"
    
How to compile Rabil files:
    The syntax to test during development is ".\build\Debug\rabil.exe --emit-exe (origin filename).rab (output filename).exe"

To toggle inline suggestions, go to View > command palatte > search "inline suggestions"

Need to implement:
    **Support for indexed reassignment for strings** 
    **macro's**
    **file I/O**
    **Add switch case statements**
    **Add support for enums**
    **Split the pre-processor stage into a unique file with a unique class**
    **Add structs**

Compiler developer notes:
    Build with "cmake --build build --config Debug"
    Generate IR with ".\build\Debug\rabil.exe --emit-ir (filename)"

    By default, this writes a .ll file beside the source file. For example:
        ".\build\Debug\rabil.exe --emit-ir .\tests\test.rab"
        creates ".\tests\test.ll"
    To choose a different output path, add it after the source filename:
        ".\build\Debug\rabil.exe --emit-ir .\tests\test.rab output.ll"
    To print IR in the terminal instead, use "-" as the output path:
        ".\build\Debug\rabil.exe --emit-ir .\tests\test.rab -"

    How to add a new statement/expression type to the compiler:
        ======== DESIGNING & DOCUMENTING STAGE ======== 
        1. Firstly, you need to decide whether to add this to the core language or the stdlib. Consider how complicated the IR generation stage would be. If you're adding it to the core language, proceed. Decide if this is statement or an expression. A statement is a command, while an expression returns a value.
        2. Add the function to the README.md file.
        3. Design the AST node for it, inheriting from either Statement or Expression class, add this to AST.hpp.
        ======== TOKENIZING STAGE ========
        4. In Token.hpp add a new token type for the statement/expression.
        5. In Lexer.cpp go into the closePreviousToken() function and add a case for the new token type inthe right section. This is where you will define how the lexer recognizes the new statement/expression. Model your case after the other cases in this function. It should add a token of the new token type to the tokens vector.
        ======== PARSING STAGE ========
        6. If the new token is a statement, add a check() for it in Parser.cpp in the parseStatement() function. If it is an expression, add a match() for it in parsePrimary() instead. Model your check/match after the other checks/matches in these functions. It should call a new function that you will create to parse the new statement/expression.
        7. Add the declaration of your new function to the Parser.hpp file.
        8. Create the new function in Parser.cpp to parse the new statement/expression. Model it after the other parse functions in this file, ideally copying and pasting the structure of an existing function with a similar syntax. It should create the new AST node of the node type you created in step 2 and return it. Remember that the parseAddition() function should be called when you expect an expression to be returned.
        ======== IR GENERATION STAGE ========
        9. 
            In this stage, you will create a function to generate the LLVM IR. There are 3 different routes to take depending on whether your new keyword is a control flow statement, a statement, or an expression. Add the declaration of your new function to the IRGeneratorInternal.hpp file. I suggest doing this before defining it. Remember the master function that calls generateStatement() is generate() in IRGenerator.cpp.

            If your new keyword is a control flow statement, add it's case to the statements.cpp file under the function generateStatement(). The function to generate the IR should be put in controlFlow.cpp.
         
            If your new keyword is a statement, add it's case to the statements.cpp file under the function generateStatement(). Model your new case after the other cases in this function. It should generate the LLVM IR for the new statement. Generate a new function that takes your new AST node type as an argument and generates the LLVM IR for it. 
            
            If your new keyword is an expression, add it's case to the expressions.cpp file under the function generateExpression(). Model your new case after the other cases in this function. It should generate the LLVM IR for the new expression. Create a new function that takes your new AST node type as an argument and generates the LLVM IR for it.
        ======== TESTING STAGE ========
        10. Test extensively. Make sure to test all edge cases and error cases. Add tests to the tests directory. 



LLVM IR notes:
    store [type] [origin], ptr [dest], align [size divisible by]

quick DEVELOPMENT commands:

cmake --build build (compiles the compiler)
.\build\Debug\rabil.exe --emit-exe "tests/test.rab" "tests/test.exe" (uses Rabil compiler to compile a test program to an exe)
.\build\Debug\rabil.exe --emit-ir "tests/test.rab" "tests/test.ll" (uses Rabil compiler to compile a test program to the llvm ir)
.\tests/test.exe (runs the generated test exe)
python clearGeneratedTestFiles.py (clears all generated test exe and llvm ir files)


types:
    Arithmatic between integers and floats is valid. Weakly typed.
    Support for unsigned integers has been removed because they are not fully supported in LLVM IR. Use signed integers instead. Will possibly be added back in the future.
    i8: 8-bit signed integer
    i16: 16-bit signed integer
    i32: 32-bit signed integer
    i64: 64-bit signed integer
    float: 64-bit decimal number
    bool: boolean value, true or false
    string: Characters stringed together
    typeRef: A reference to a type. Used for function arguments and return types.

pre-processer statements:
    #insert |string path_to_file|;
        Inserts the file specified by the path into the current file.
        The path must be a string literal.
        The path is relative to the working directory that the compiler is called from.
        This is similar to the #include statement in C/C++.
        This is used to include *local* libraries into the current file. For example, if you have a library called "helperFunctions.rab" in the same directory as your working directory, you can include it with "#insert "helperFunctions.rab";".
        If you insert a file that does not exist, the compiler will throw an error.
        If you insert a file that has already been inserted, the compiler will not throw an error. Duplicate insertions are depenedent on the user not to insert the same file multiple times.
        Never insert a file that inserts the current file. This will cause an infinite loop and the compiler will stall infinitely without any error message. The compiler does not check for this because it is the user's responsibility to not do this.
statements:
    typeOf(|value|):
        Returns in string format the type of the value entered.
    print(|value|);
        Sends the value to the terminal.
        Returns the length of the value in characters.
        Returns a negative number if printing fails.
    let |name| = |value|;
        Creates a variable with the name specified and with the initial value given.
        The type is determined by the type of the value.
        Values are mutuable.
        Types are immutuable.
    |variable name| = |value|;
        Reassigns the value of an existing variable.
        The new value must match the type of the variable.
    exit(|integer|);
        Exits the program immediantly and reports the number entered as the exit code.
    return(|exit code|);
        Returns to the function caller the exit code entered.
        Exits a function.
    def |function name|(|type| |name|) -> |return type| {}
        Defines a function. Example: def add(i32 a, i32 b) -> i32 {}
        Arguments must specify their type.
    |function name|(|value|);
        Calls a function.
    input(|integer bufferSize|);
        Pauses program execution and awaits typed input from the command line where the program is being ran.
        Takes an integer as an argument which specifies the maximum number of characters that can be entered.
        Note that that however large bufferSize is, a char array of bufferSize + 1 is allocated to store the null terminator.
        bufferSize must be positive and fit within an i32.
    if |Bool| { |thenBlock| } else { |elseBlock| }
        If the Bool is true, execute the thenBlock. If not, execute the elseBlock.
        If-Else blocks cannot be chained. There is no "else if" statement. Use nested if-else statements instead.
    nop;
        Does nothing, equivalent to pass in Python.
    while |Bool| { |block| }
        While the Bool is true, execute the block. When the Bool is false, exit the loop.
    loop { |block| }
        UnconditionalLoop.
        Executes the block indefinitely until a break statement is reached.
    loop |identifer| { |block| }
        IterativeLoop.
        Executes the block indefinitely until a break statement is reached.
        The identifier is a new variable that is incremented by 1 each time the loop is executed. It starts at 0.
    loop |identifier|, |integer| times { |block| }
        SpecifiedLoop.
        Executes the block the number of times specified by the integer.
        The identifier is a new variable that is incremented by 1 each time the loop is executed. It starts at 0.
    next;
        Jump to the start of the loop. Can only be used in a loop.
        If the loop performs some action before running the body (such as a iterative loop incrementing an index), that action will still happen again before the body is run.
        Example:
        loop i {
            if i == 3 {
                next;
            }
            print(i);
            if i >= 10 {
                break;
            }
        }
        output:
        0
        1
        2
        4
        5
        6
        7
        8
        9
        10
    break;
        Breaks from a loop. Can only be used in a loop.
    deref(|identifier|);
        Dereferences a pointer variable and returns the value it points to.
        Cannot dereference an expression. Only variables can be dereferenced.
    charArrayToString(|ptr to first char in char array|);
        This function can also be called CATS() for short, and is referred to as such in the codebase as well as error messages.
        Importantly, this does not require the ptr to be pointing to a Rabil array containing char type. It can also be a void ptr which points to a memory block containing a null-terminated continuous sequence of characters.
        Converts a character array to a string.
        Char array must be null terminated. The pointer must point to the first character in the array.
        Throws an error if the input is not a character array.
        Could be used to, for example, convert concatenated strings to a string.
        This is primarily used for getting the compiler to recognize strings built char by char in memory as strings. For example, if you have a function that returns a pointer to a character array, you can use this function to get the compiler to recognize it as a string.
        This function generates no llvm IR code. It is purely a compiler function that is used to get the compiler to recognize a character array as a string.
    namespace |namespace name| { |block| }
        Creates a namespace. All functions and variables defined in the block are part of the namespace.
        To access a function or variable in a namespace, use the syntax: |namespace name|.|function or variable name|.
        Namespaces can be nested. For example, namespace A { namespace B { def func() -> i32 {} } } can be accessed with A.B.func().
operators:
    |value| == |value|
        Checks if the values have the same value and same type.
        For example, i32(0) == i16(0) would give an error because they're not the same type.
        Returns a boolean.
    |value| > |value|
        Returns true if the left value is greater than the right value.
        Throws an error if the types are mismatched.
        Returns a boolean.
    |value| < |value|
        Returns true if the left value is less than the right value.
        Throws an error if the types are mismatched.
        Returns a boolean.
    |value| >= |value|
        Returns true if the left value is greater than or equal to the right value.
        Throws an error if the types are mismatched.
        Returns a boolean.
    |value| <= |value|
        Returns true if the left value is less than or equal to the right value.
        Throws an error if the types are mismatched.
        Returns a boolean.
    |bool| and |bool|
        Returns true if the left bool and the right bool are equal.
        Throws an error if the types aren't bool's.
        Returns a boolean.
    |bool| or |bool|
        Returns true if the left bool or the right bool are equal.
        Throws an error if the types aren't bool's.
        Returns a boolean.
    not |bool|
        Inverts the boolean. Returns a boolean. Input Bool must be a Bool or an error will occur.
    |variable| += |numeric value|;
        Adds the numeric value to the variable. Types must match.
    |variable| -= |numeric value|;
        Subtracts the numeric value from the variable. Types must match.
    |variable| *= |numeric value|;
        Multiplies the variable by the numeric value. Types must match.
    |variable| /= |numeric value|;
        Divides the variable by the numeric value. Types must match.
    |numeric value| -> |typeRef|;
        Converts the numeric value to the type specified by the typeRef.
        Throws an error if the conversion is not possible.
        Chars are considered numeric values (i8). For example, 'a' -> i32 would convert the character 'a' to its ASCII value of 97.

        If the source numeric value is a smaller bit width than the destination type, the value is sign-extended to fit the destination type. For example. i8 -> i16 loses no data.
        If the source numeric value is a larger bit width than the destination type, the value is truncated to fit the destination type. For example i16 -> i8 loses data if the value is larger than 127 or smaller than -128.

        Does not work with strings. Int to string conversions will be added to the stringlib library in the future. Only numeric types supported.

        Integer -> bool converts 0 to false and any other integer to true.

        Float -> int truncates the decimal portion of the float and converts it to an integer. For example, 3.14 -> 3. For negative floats, -3.74 -> -3.

        Float -> bool converts 0.0 to false and any other float to true.
    |numeric| % |numeric|
        Returns the remainder of the left numeric value divided by the right numeric value.
        Throws an error if the types are mismatched.
        Returns a numeric value.
    &|variable|
        Returns a pointer to the variable. The variable must be a variable and not an expression.
        Pointers can only point to scalars. 
arrays:
    |array variable|[|index|]
        Returns the value at the index specified in the array.
        Throws an error if the type of the index is not an integer.
        This also works for strings, which are treated as arrays of characters.
    |array variable|[|index|] = |new value|;
        Sets the element at the index specified in the array.
        The new value for the element must match the type of the elements in the array.
        Throws an error if the type of the index is not an integer.
        This also works for strings, which are treated as arrays of characters.
        Example:
            let example = "hello";
            example[0] = 'j';
            print(example);     // jello
            print(example[0]);  // j
    let |name| = [|typeRef| x |integer size|];
        Creates an array of the type specified by the typeRef and with the size specified by the integer.
        All data in the array is uninitialized.

Types (case-sensitive):
    i8, i16, i32, i64
    bool
    char
    string
    ptr

comments:
    //: Opens a single-line comment that terminates at the newline
    /*: begins a multi-line comment
    */: ends a multi-line comment

Things needed to be added:
    new(|typeRef|);
    insert |Identifier| as |Identifier|;
    Support for strings in the equal as well as not equal operators
    Add the stringlib library
    Add format(|string|, |vec<string>|)
    Cmd function expression
    increment and decrement operators
    indexed ptr reassignment statements;


Philosophy of Rabil:
	Speed
	Readability
	C-style
	Systems language
	No implicit type conversions - strongly typed
	Procedural