# Rabil is the working title for this project.

Development started on December 1st, 2026.

This is an LLVM compiler written in C++.

## How to compile Rabil files with a finished version of the compiler:

- Eventually the exe emitter syntax will be "rabil --emit-exe (origin filename).rab (output filename).exe"
- Eventually the ir emitter syntax will be "rabil --emit-ir (origin filename).rab (output filename).ll"


To toggle inline suggestions, go to View > command palatte > search "inline suggestions"


## Philosophy of Rabil:
- Speed
- Readability
- C-style
- Systems language
- No implicit type conversions - strongly typed
- Procedural
- High level semantics with low level control

## types (case-sensitive):

- Arithmatic between integers and floats is valid. Weakly typed.
- Support for unsigned integers has been removed because they are not fully supported in LLVM IR. Use signed integers instead. Will possibly be added back in the future.
### user-types:
- i8: 8-bit signed integer (1 byte)
- i16: 16-bit signed integer (2 bytes)
- i32: 32-bit signed integer (4 bytes)
- i64: 64-bit signed integer (8 bytes)
- float: 64-bit decimal number (8 bytes)
- bool: boolean value, true or false (1 byte)
- string: Characters stringed together (length of text + 1 byte for null terminator)
  - Strings are stored as a ptr to a null terminated char array
- char: A single character (1 byte)
- void: Usually used as a placeholder, but is stored as a null singular byte.
### compiler-types:
- typeRef: A reference to a type. Used for function arguments and return types.

## pre-processer statements:

- #insert |string path_to_file|;
  - Inserts the file specified by the path into the current file.
  - The path must be a string literal.
  - The path is relative to the working directory that the compiler is called from.
  - This is similar to the #include statement in C/C++.
  - This is used to include *local* libraries into the current file. For example, if you have a library called "helperFunctions.rab" in the same directory as your working directory, you can include it with "#insert "helperFunctions.rab";".
  - If you insert a file that does not exist, the compiler will throw an error.
  - If you insert a file that has already been inserted, the compiler will not throw an error. Duplicate insertions are depenedent on the user not to insert the same file multiple times.
  - Never insert a file that inserts the current file. This will cause an infinite loop and the compiler will stall infinitely without any error message. The compiler does not check for this because it is the user's responsibility to not do this.
- #const |identifier| |value|;
    - Defines a constant with the name specified and with the value given.
    - This is used to create constants in the current file. For example, if you have a constant called "PI" that you want to set to "3.14159", you can do this with "#const PI 3.14159;".

## statements
- let |name| = |value|;
  - Creates a variable with the name specified and with the initial value given.
  - The type is determined by the type of the value.
  - Values are mutuable.
  - Types are immutuable.
- |variable name| = |value|;
  - Reassigns the value of an existing variable.
  - The new value must match the type of the variable.
- exit(|integer|);
  - Exits the program immediantly and reports the number entered as the exit code.
- nop;
  - Does nothing, equivalent to pass in Python. Emits no IR.
## expressions
- new(|typeRef|) -> |any|;
  - Returns an empty or null instance of the type entered.
  - Integer types return a 0.
  - Float returns a mutable constant 0.0.
  - Char returns a 0.
  - String returns a string obj that is really just a ptr to a char array with the only element being a null terminator.
  - Bool returns false.
  - Ptr and array return null pointers. 
  - Void returns a null byte of type Void.
- typeOf(|value|) -> |string|;
  - Returns in string format the type of the value entered.
- print(|value|) -> |i32|;
  - Sends the value to the terminal.
  - Returns the length of the value in characters.
  - Returns a negative number if printing fails.
  - Cannot print arrays.
- input(|integer bufferSize|) -> |string|;
  - Pauses program execution and awaits typed input from the command line where the program is being ran.
  - Takes an integer as an argument which specifies the maximum number of characters that can be entered.
  - Note that that however large bufferSize is, a char array of bufferSize + 1 is allocated to store the null terminator.
  - bufferSize must be positive and fit within an i32.
- deref(|identifier|) -> |any|;
  - Dereferences a pointer variable and returns the value it points to.
  - Cannot dereference an expression. Only variables can be dereferenced.
  - Cannot dereference arrays. If you need a ptr to a block of memory, use malloc().
- charArrayToString(|ptr to first char in char array|) -> |string|;
  - This function can also be called CATS() for short, and is referred to as such in the codebase as well as error messages.
  - Importantly, this does not require the ptr to be pointing to a Rabil array containing char type. It can also be a void ptr which points to a memory block containing a null-terminated continuous sequence of characters.
  - Converts a character array to a string.
  - Char array must be null terminated. The pointer must point to the first character in the array.
  - Throws an error if the input is not a character array.
  - Could be used to, for example, convert concatenated strings to a string.
  - This is primarily used for getting the compiler to recognize strings built char by char in memory as strings. For example, if you have a function that returns a pointer to a character array, you can use this function to get the compiler to recognize it as a string.
  - This function generates no llvm IR code. It is purely a compiler function that is used to get the compiler to recognize a character array as a string.
  - Casting a void ptr to a string also accomplishes this task. This function is a remnant from before that feature was available.
- voidPtrToArray(|ptr|, |typeRef|) -> |array|;
  - This function can also be called VPTA.
  - Emits no IR, instead simply compels the compiler to recognize the contents of a void pointer as an array.
  - You have to pass the type of the new array as the second arg.
- getElementCount(|ptr or array|) -> |i32|;
  - Returns the number of elements (not byte count unless otherwise specified) stored in the object.
  - For void ptr's (like those returned by malloc()), it will return the number of bytes allocated.
  - For all other kind's of ptr's, it returns 1.
  - Does not work on strings. Use the strings.strLength() stdlib function in the strings library.
- malloc(|integer byteCount|) -> |ptr_void|;
  - Allocates byteCount number of bytes on the heap.
  - Returns a ptr to the first byte.
  - The ptr is considered to be of type void. So if you want to pass the result of a malloc into a function, call it ptr_void.
  - Feature inspired by C.
- cmd(|string command|) -> i32;
  - Cmd() runs the command string entered in the terminal.
  - The return value is the exit code of the command, which is frequently the exit code of whatever program you ran.
## control flow statements
- def |function name|(|type| |name|) -> |return type| {}
  - Defines a function. Example: def add(i32 a, i32 b) -> i32 {}
  - Arguments must specify their type.
  - Function parameters are mutable, and are local copies of their origin data unless otherwise specified.
  - Modifications to parameter values are local-only.
  - Strings, arrays, and pointers are NOT local copies of their origin data because their variable value is simply a ptr to a memory location. - The ptr is copied into a new allocation instance, the memory block isn't.
  - To reference a ptr type in a parameter, you must specify the type the ptr points to: "ptr_TypeRef argName".
  - To reference an array in a parameter, you do not use the array keyword. 
  - You write as if you're declaring a array literal, specifying type and element count. Example: "[i32 x 50] argName".
  - Examples:
  ```
    def readPointer(ptr<i32> value) -> i32 {
        return(deref(value));
    }

    def arrayFirst([i32 x 3] values) -> i32 {
        return(values[0]);
    }
  ```
- |function name|(|value|);
  - Calls a function.
- if |Bool| { |thenBlock| } else { |elseBlock| }
  - If the Bool is true, execute the thenBlock. If not, execute the elseBlock.
  - If-Else blocks cannot be chained. There is no "else if" statement. Use nested if-else statements instead.
- while |Bool| { |block| }
  - While the Bool is true, execute the block. When the Bool is false, exit the loop.
- loop { |block| }
  - UnconditionalLoop.
  - Executes the block indefinitely until a break statement is reached.
- loop |identifer| { |block| }
  - IterativeLoop.
  - Executes the block indefinitely until a break statement is reached.
  - The identifier is a new variable that is incremented by 1 each time the loop is executed. It starts at 0.
- loop |identifier|, |integer| times { |block| }
  - SpecifiedLoop.
  - Executes the block the number of times specified by the integer.
  - The identifier is a new variable that is incremented by 1 each time the loop is executed. It starts at 0.
- next;
  - Jump to the start of the loop. Can only be used in a loop.
  - If the loop performs some action before running the body (such as a iterative loop incrementing an index), that action will still happen again before the body is run.
  - Example:
    ```
    loop i {
        if i == 3 {
            next;
        }
        print(i);
        if i >= 10 {
            break;
        }
    }
    ```
  - output:
    ```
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
    ```
- break;
  - Breaks from a loop. Can only be used in a loop.
- namespace |namespace name| { |block| }
  - Creates a namespace. All functions and variables defined in the block are part of the namespace.
  - To access a function or variable in a namespace, use the syntax: |namespace name|.|function or variable name|.
  - Namespaces can be nested. For example, namespace A { namespace B { def func() -> i32 {} } } can be accessed with A.B.func().
  - Feature inspired from C++.
- return(|exit code|);
  - Returns to the function caller the exit code entered.
  - Exits a function.
- enum |identifier name| { |identifier field|, |identifier field| = |i32 literal|, |identifier field|, |identifier field| }
  - An enum is a way of grouping together related integer constants.
  - The default behavior is initalizing to 0 and incrementing by 1 for every new field.
  - Fields are usually fully capitalized and do not require listing anything other than the name.
  - Optionally you may assign an i32 literal to the value by simply writing "foo = 5," where 5 is the value.
  - If you interrupt the flow of automatically assigned values by assigning a value, the next field will be +1 the previous automatically assigned field.
  - Values of each field is stored as a constant, meaning 
  - when referenced they don't require generating IR to load the variable out of memory because the compiler knows the value of the enum field.
  - Enum's are a zero-cost abstraction.
  - Fields can be accessed by writing the name of the enum followed by a dot followed by the field name.
  - Enums cannot be referenced before their assignment. Keep enum declerations at the top of files.
  - Example:
    ``` 
    enum example {
      FOO,          // automatically assigned 0
      BAR,          // automatically assigned 1
      FOOBAR = 20,  // assigned 20
      DYNA          // automatically assigned 2
    }

    let userAge = example.FOO; // generates IR that moves a 0 constant into a newly allocated userAge
    ``` 
## file I/O
- I suggest researching the fileIO library for stdlib functions covering file IO including file/dir creation, renaming, and deletion, as well as checking whether a certain path exists. 
- open(|string fileName|, |string mode|) as |identifier fileVar| { |block| }
  - Is a statement.
  - Within the block, you can perform file I/O on the file.
  - Once the block closes, the file automatically closes.
  - Inspired by Python, uses C stdlib under the hood.
  - Opens a file for reading, writing, or appending.
  - File name is relative to the working directory.
  - Creates a variable of type ptr_void which points to a C stdlib FILE object. It's assgiend element count is 1. Do not attempt to interact with the variable other than passing it around file I/O functions within the block. Not a pointer to the file buffer.
  - File I/O functions do not check if the file is open in a mode in which the specific function is supported. It is the user's resposibility to only user supported functions.
  - A break statement in the block will also close the file. This functionality can be used in place of a designated close() function. A next statement in the block will jump back to the first line of the open block.
  - The file name may be relative to the working directory or may be relative to the root directory; both are accepted.
  - Using the variable after the open() block produces undefined outcomes.
  - Supported text modes are:
    - "r" - Read an existing file.
    - "w" - Write; replace existing file contents (truncate) or create file.
    - "a" - Append to end of existing file, create if neccesary.
    - "r+" - Read and write an existing file. Does not create a new file. Does not erase file contents.
    - "w+" - Read and write, create file if neccesary, or truncate. Erases existing contents.
    - "a+" - Read and append, create if neccesary. Preserves existing contents. Writes go to end of file.
  - Supported binary modes are:
    - "rb" - Read an existing binary file.
    - "wb" - Write binary; replace existing file contents (truncate) or create file.
    - "ab" - Append binary to end of existing file, create if neccesary.
    - "rb+" - Read and write an existing binary file. Does not create a new file. Does not erase file contents.
    - "wb+" - Read and write binary, create file if neccesary, or truncate. Erases existing contents.
    - "ab+" - Read and append binary, create if neccesary. Preserves existing contents. Writes go to end of file.
- write(|ptr_void file|, |string OR ptr_void OR array_i8 data|) -> i32;
  - Used only within an open() block.
  - File is a void ptr assigned by open().
  - Writes the data to the file.
  - File must be opened in a mode that supports writing or appending.
  - May not actually write the data to disk until the file closes, which happens when the open() block ends.
  - Can write the contents of a ptr to raw memory by passing the pointer in the data argument if opened in a binary mode. 
  - Also supports writing the contents of an i8 array directly into the file if opened in a binary mode. 
- read(|ptr_void file|, |boolLiteral textMode|) -> string OR ptr_void;
  - Reads the entire contents of the file into a string or a newly allocated block of memory.
  - Under the hood, it gets the byte size of the file, allocates that space using malloc, then loads the data into the new memory block.
  - If textMode is enabled, it returns a string. If textMode is false, it returns a void ptr which is equivalent to a malloc with the contents of the file loaded in.

## structs
- struct |identifier name| { |identifier|: |typeRef|; |identifier|: |typeRef| = |default| }
  - Structs are a custom user-defined-type that has fields.
  - Fields may be any object, including instances of other structs.
  - The struct definition may not be recursive.
  - When a struct instance is created, it calls the equivalent of new() for all the fields unless they have a default value.
  - The default value must resolve to be an integer with a matching type to it's corresponding type annotation. 
  - If you're assigning an enum value as a default value, you must annotate the type the enum value represents.
  - Example:
    ```
    struct example {
        foo: i32;
        bar: i8 = 32;
    }

    let foobar = new(example);
    foobar.foo = 20;
    print(foobar.foo);
    ```
## operators:

- |value| == |value|
  - Checks if the values have the same value and same type.
  - For example, i32(0) == i16(0) would give an error because they're not the same type.
  - Returns a boolean.
- |value| > |value|
  - Returns true if the left value is greater than the right value.
  - Throws an error if the types are mismatched.
  - Returns a boolean.
- |value| < |value|
  - Returns true if the left value is less than the right value.
  - Throws an error if the types are mismatched.
  - Returns a boolean.
- |value| >= |value|
  - Returns true if the left value is greater than or equal to the right value.
  - Throws an error if the types are mismatched.
  - Returns a boolean.
- |value| <= |value|
  - Returns true if the left value is less than or equal to the right value.
  - Throws an error if the types are mismatched.
  - Returns a boolean.
- |bool| and |bool|
  - Returns true if the left bool and the right bool are equal.
  - Throws an error if the types aren't bool's.
  - Returns a boolean.
- |bool| or |bool|
  - Returns true if the left bool or the right bool are equal.
  - Throws an error if the types aren't bool's.
  - Returns a boolean.
- not |bool|
  - Inverts the boolean. Returns a boolean. Input Bool must be a Bool or an error will occur.
- |variable| += |numeric value|;
  - Adds the numeric value to the variable. Types must match.
- |variable| -= |numeric value|;
  - Subtracts the numeric value from the variable. Types must match.
- |variable| *= |numeric value|;
  - Multiplies the variable by the numeric value. Types must match.
- |variable| /= |numeric value|;
  - Divides the variable by the numeric value. Types must match.
- |numeric value| -> |typeRef|;
  - Converts the value to the type specified by the typeRef.

  - Throws an error if the conversion is not possible.
  - Chars are considered numeric values (i8). For example, 'a' -> i32 would convert the character 'a' to its ASCII value of 97.

  - If the source numeric value is a smaller bit width than the destination type, the value is sign-extended to fit the destination type. For example. i8 -> i16 loses no data.
  - If the source numeric value is a larger bit width than the destination type, the value is truncated to fit the destination type. For example i16 -> i8 loses data if the value is larger than 127 or smaller than -128.

  - Does not work with strings. Int to string conversions will be added to the stringlib library in the future.

  - Integer -> bool converts 0 to false and any other integer to true.

  - Integer -> ptr makes the compiler consider the value in the int to be an address. The type the ptr points to is considered to be void. The element count is considered to be 1.

  - Float -> int truncates the decimal portion of the float and converts it to an integer. For example, 3.14 -> 3. For negative floats, -3.74 -> -3.

  - Float -> bool converts 0.0 to false and any other float to true.

  - Ptr_void -> string compels the compiler to treat the block of memory as a null-terminated char array, and re-assigns the type of the ptr to be a string. Emits no IR.

  - Ptr_void -> integer compels the compiler to treat however many bytes large the destination integer type as a number.

  - Ptr_void -> char compels the compiler to treat the first byte the ptr points to as a char.

  - Ptr_void -> bool compels the compiler to treat the first byte the ptr points to as a bool. 0 == False, 1 == True.

  - Ptr_void -> array[typeRef x integerSize] compels the compiler to treat the memory block the ptr points to as a array of specified type and size. 
- |numeric| % |numeric|
  - Returns the remainder of the left numeric value divided by the right numeric value.
  - Throws an error if the types are mismatched.
  - Returns a numeric value.
- &|variable|
  - Returns a pointer to the variable. The variable must be a variable and not an expression.
  - Pointers can only point to scalars.
- |string or array or ptr|[|index start|:|index end|]
  - To use this operator, you **HAVE** to insert the slice library, and make sure the #insert statement is outside of any other namespace blocks. The way the slice operator works is by calling a function in the slice library. Will error if it cannot find the right function. Alternatively, you could write your own function that is called by the slice operator by naming it the same thing as the corresponding slice function. Names can be found in slice.rab.
  - Returns a substring or subarray of the string or array or ptr. The start index is inclusive and the end index is exclusive. The start index
  - must be less than the end index. The start index must be greater than or equal to 0. The end index must be less than or equal to the 
  - length of the string or array or ptr. Throws an error if the type is not a string, array, or ptr.
  - If the compiler doesn't recognize your indices, add parenthesis around them. For example, instead of writing "string[0:x + 1]", write "string[0:(x + 1)]".
  - Example:
    ```
    let example = "hello";
    print(example[0:4]); // prints "hell"
    print(example[1:5]); // prints "ello"
    ```

## arrays:

- |array variable|[|index|]
  - Returns the value at the index specified in the array.
  - Throws an error if the type of the index is not an integer.
  - This also works for strings, which are treated as arrays of characters.
- |array variable|[|index|] = |new value|;
  - Sets the element at the index specified in the array.
  - The new value for the element must match the type of the elements in the array.
  - Throws an error if the type of the index is not an integer.
  - This also works for strings, which are treated as arrays of characters.
  - Example:
    ```
    let example = "hello";
    example[0] = 'j';
    print(example);     // jello
    print(example[0]);  // j
    ```
- let |name| = [|typeRef| x |integer size|];
  - Creates an array of the type specified by the typeRef and with the size specified by the integer.
  - All data in the array is uninitialized.

## comments:

- //: Opens a single-line comment that terminates at the newline
- /*: begins a multi-line comment
- */: ends a multi-line comment