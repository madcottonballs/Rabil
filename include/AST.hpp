
#pragma once

#include <string>
#include <vector>
#include <memory>
#include <cstdint>
#include <utility>
#include <unordered_map>

#include "Token.hpp"

// ============================================================
// AST BASE CLASSES
// ============================================================

// Every node in our AST derives from ASTNode.
// The virtual destructor ensures that derived objects are
// properly destroyed when owned through a base-class pointer.
class ASTNode {
public:
    virtual ~ASTNode() = default;
};


// Expressions are AST nodes that represent values.
//
// Examples:
//     10
//     x
//     10 + 20
//     -5
class Expression : public ASTNode {
public:
    virtual ~Expression() = default;
};


// Statements are AST nodes that represent instructions.
//
// Examples:
//     let x = 10;
//     print(x);
//
class Statement : public ASTNode {
public:
    virtual ~Statement() = default;
};


// ============================================================
// PROGRAM
// ============================================================

// The root of the AST.
//
// A Program owns all the top-level statements in a source file.
// For example:
//
//     let x = 10;
//     print(x);
//
// Would produce a Program containing two statements.
class Program : public ASTNode {
public:
    std::vector<std::unique_ptr<Statement>> statements;
};


// ============================================================
// LITERAL EXPRESSIONS
// ============================================================

class BoolLiteral : public Expression {
public:
    bool value;

    explicit BoolLiteral(bool value)
        : value(value) {}
};


// Represents an integer literal.
//
// Example: 42

class i8Literal : public Expression {
public:
    std::int8_t value;

    explicit i8Literal(std::int8_t value)
        : value(value) {}
};

class i16Literal : public Expression {
public:
    std::int16_t value;

    explicit i16Literal(std::int16_t value)
        : value(value) {}
};

class i32Literal : public Expression {
public:
    std::int32_t value;

    explicit i32Literal(std::int32_t value)
        : value(value) {}
};

class i64Literal : public Expression {
public:
    std::int64_t value;

    explicit i64Literal(std::int64_t value)
        : value(value) {}
};

// Represents a floating-point literal.
//
// Example: 3.14
class FloatLiteral : public Expression {
public:
    double value;

    explicit FloatLiteral(double value)
        : value(value) {}
};


// Represents a string literal.
//
// Example: "hello world"
class StringLiteral : public Expression {
public:
    std::string value;

    explicit StringLiteral(std::string value)
        : value(std::move(value)) {}
};

class CharLiteral : public Expression {
public:
    char value;

    explicit CharLiteral(char value)
        : value(std::move(value)) {}
};

class ArrayDec : public Expression {
public:
    int numOfElements;
    std::string type;

    explicit ArrayDec(int numOfElements, std::string type)
        : numOfElements(std::move(numOfElements)), type(std::move(type)) {}
};

class PtrLiteral : public Expression {
public:
    void* value;
    TokenType typePointingTo;

    explicit PtrLiteral(void* value, TokenType typePointingTo)
        : value(std::move(value)), typePointingTo(std::move(typePointingTo)) {}
};


/*
    enums stores all the enum names as well as their field names and their literal values
    std::unordered_map<
        std::string,    // enumName
        std::unordered_map<
            std::string, // field name
            i32Literal // field value
            >
        > enums;
    */

using EnumFields =
    std::unordered_map<std::string, i32Literal>;

using EnumMap =
    std::unordered_map<std::string, EnumFields>;

// ============================================================
// VARIABLE EXPRESSIONS
// ============================================================

// Represents accessing a variable.
//
// Example: x
//
// This is different from a variable declaration.
// A VariableExpression refers to an existing variable.
class VariableExpression : public Expression {
public:
    std::string name;

    explicit VariableExpression(std::string name)
        : name(std::move(name)) {}
};

class IndexedVariableExpression : public Expression {
public:
    std::string name;
    std::unique_ptr<Expression> index;

    explicit IndexedVariableExpression(std::string name, std::unique_ptr<Expression> index)
        : name(std::move(name)),
        index(std::move(index)) {}
};



// ============================================================
// OPERATOR EXPRESSIONS
// ============================================================

// Represents an operation with one operand.
//
// Examples:
//     -5
//
// The operator is stored as a TokenType.
// The operand is another Expression node.
class UnaryExpression : public Expression {
public:
    TokenType op;
    std::unique_ptr<Expression> operand;

    UnaryExpression(
        TokenType op,
        std::unique_ptr<Expression> operand
    )
        : op(op), operand(std::move(operand)) {}
};


// Represents an operation with two operands.
//
// Examples:
//     10 + 20
//     x - 5
//     4 * 3
//
// Each operand can itself be another expression.
// This allows expressions to be nested.
class BinaryExpression : public Expression {
public:
    std::unique_ptr<Expression> left;
    TokenType op;
    std::unique_ptr<Expression> right;

    BinaryExpression(
        std::unique_ptr<Expression> left,
        TokenType op,
        std::unique_ptr<Expression> right
    )
        : left(std::move(left)),
          op(op),
          right(std::move(right)) {}
};


// ============================================================
// STATEMENT NODES
// ============================================================

// Represents a variable declaration.
//
// Example:
//     let x = 10;
//
// name holds "x".
// initializer holds the expression representing 10.
//
// The initializer is an Expression because it could also be:
//     let x = 10 + 20;
//
class VariableDeclaration : public Statement {
public:
    std::string name;
    std::unique_ptr<Expression> initializer;

    VariableDeclaration(
        std::string name,
        std::unique_ptr<Expression> initializer
    )
        : name(std::move(name)),
          initializer(std::move(initializer)) {}
};

class VariableReassignment : public Statement {
public:
    std::string name;
    std::unique_ptr<Expression> newValue;

    VariableReassignment(
        std::string name,
        std::unique_ptr<Expression> newValue
    )
        : name(std::move(name)),
          newValue(std::move(newValue)) {}
};

class IndexedVariableReassignment : public Statement {
public:
    std::string name;
    std::unique_ptr<Expression> newValue;
    std::unique_ptr<Expression> index;

    IndexedVariableReassignment(std::string name, std::unique_ptr<Expression> newValue, std::unique_ptr<Expression> index)
        : name(std::move(name)),
          newValue(std::move(newValue)),
          index(std::move(index)) {}
};


class CompoundAdd : public Statement {
public:
    std::string name;
    std::unique_ptr<Expression> newValue;

    CompoundAdd(
        std::string name,
        std::unique_ptr<Expression> newValue
    )
        : name(std::move(name)),
          newValue(std::move(newValue)) {}
};

class CompoundSub : public Statement {
public:
    std::string name;
    std::unique_ptr<Expression> newValue;

    CompoundSub(
        std::string name,
        std::unique_ptr<Expression> newValue
    )
        : name(std::move(name)),
          newValue(std::move(newValue)) {}
};

class CompoundMul : public Statement {
public:
    std::string name;
    std::unique_ptr<Expression> newValue;

    CompoundMul(
        std::string name,
        std::unique_ptr<Expression> newValue
    )
        : name(std::move(name)),
          newValue(std::move(newValue)) {}
};

class CompoundDiv : public Statement {
public:
    std::string name;
    std::unique_ptr<Expression> newValue;

    CompoundDiv(
        std::string name,
        std::unique_ptr<Expression> newValue
    )
        : name(std::move(name)),
          newValue(std::move(newValue)) {}
};


class OpenStatement : public Statement {
public:
    // path and mode have to be expressions instead of strings because the parser needs to accept either string literals or string variables
    std::unique_ptr<Expression> path;
    std::unique_ptr<Expression> mode;
    std::string varName;
    std::vector<std::unique_ptr<Statement>> body;

    OpenStatement(
        std::unique_ptr<Expression> path,
        std::unique_ptr<Expression> mode,
        std::string varName,
        std::vector<std::unique_ptr<Statement>> body
    )
    : path(std::move(path)),
      mode(std::move(mode)),
      varName(std::move(varName)),
      body(std::move(body)) {}
};

// Represents a print statement.
//
// Example:
//     print(x + 10);
//
// The expression is what gets printed.
class PrintStatement : public Statement {
public:
    std::unique_ptr<Expression> expression;

    explicit PrintStatement(
        std::unique_ptr<Expression> expression
    )
        : expression(std::move(expression)) {}
};

class ExitStatement : public Statement {
public:
    std::unique_ptr<Expression> expression;

    explicit ExitStatement(
        std::unique_ptr<Expression> expression
    )
        : expression(std::move(expression)) {}
};

class NopStatement : public Statement {
public:
    NopStatement() = default;
};

// ============================================================
// CONTROL FLOW
// ============================================================
class NamespaceStatement : public Statement {
public:
    std::string namespaceName;
    std::vector<std::unique_ptr<Statement>> body;

    NamespaceStatement(
        std::string namespaceName,
        std::vector<std::unique_ptr<Statement>> body
    )
        : namespaceName(std::move(namespaceName)),
          body(std::move(body)) {}
};

class EnumStatement : public Statement {
public:
    std::string enumName;
    // names and values are paired vectors, 
    // index 0 of names represents the name of the first field, 
    // index 0 values represents the value of the first field
    std::vector<std::string> names; 
    std::vector<i32Literal> values;

    EnumStatement(
        std::string enumName,
        std::vector<std::string> names,
        std::vector<i32Literal> values
    )
        : enumName(enumName),
          names(names),
          values(values) {}
};

// This is temporary storage in the AST
struct struct_fieldMetadata {
    std::string name;
    std::string kind;
    std::string containedKind;
    bool usesDefault;
    std::unique_ptr<Expression> defaultValue;
};

class StructDefStatement : public Statement {
public:
    std::string name;
    std::vector<struct_fieldMetadata> fields;
};


enum class FunctionParameterKind {
    Scalar,
    Pointer,
    Array
};

struct FunctionParameterType {
    FunctionParameterKind kind;
    std::string type;
    std::string targetType;
    std::uint64_t arraySize = 0;
};

class FunctionDecStatement : public Statement {
public:
    std::string functionName;
    std::vector<Token> paramNames;
    std::vector<FunctionParameterType> paramTypes;
    std::string functionType;
    std::vector<std::unique_ptr<Statement>> body;

    FunctionDecStatement(
        std::string functionName,
        std::vector<Token> paramNames,
        std::vector<FunctionParameterType> paramTypes,
        std::string functionType,
        std::vector<std::unique_ptr<Statement>> body
    )
        : functionName(std::move(functionName)),
          paramNames(std::move(paramNames)),
          paramTypes(std::move(paramTypes)),
          functionType(std::move(functionType)),
          body(std::move(body)) {}
};

class ReturnStatement : public Statement {
public:
    std::unique_ptr<Expression> expression;

    explicit ReturnStatement(std::unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}
};



class BreakStatement : public Statement {
public:
    BreakStatement() = default;
};

class NextStatement : public Statement {
public:
    NextStatement() = default;
};


class IfStatement : public Statement {
public:
    std::unique_ptr<Expression> expression;
    std::vector<std::unique_ptr<Statement>> body;

    explicit IfStatement(
        std::unique_ptr<Expression> expression, std::vector<std::unique_ptr<Statement>> body
    )
        : expression(std::move(expression)),
         body(std::move(body)) {}
};

class IfElseStatement : public Statement {
public:
    std::unique_ptr<Expression> expression;
    std::vector<std::unique_ptr<Statement>> Thenbody;
    std::vector<std::unique_ptr<Statement>> Elsebody;

    explicit IfElseStatement(
        std::unique_ptr<Expression> expression, std::vector<std::unique_ptr<Statement>> Thenbody, std::vector<std::unique_ptr<Statement>> Elsebody
    )
        : expression(std::move(expression)),
         Thenbody(std::move(Thenbody)),
         Elsebody(std::move(Elsebody)) {}
};

class WhileStatement : public Statement {
public:
    std::unique_ptr<Expression> expression;
    std::vector<std::unique_ptr<Statement>> body;

    explicit WhileStatement(
        std::unique_ptr<Expression> expression, std::vector<std::unique_ptr<Statement>> body
    )
        : expression(std::move(expression)),
         body(std::move(body)) {}
};

class UnCondLoopStatement : public Statement {
public:
    std::vector<std::unique_ptr<Statement>> body;

    explicit UnCondLoopStatement(
        std::vector<std::unique_ptr<Statement>> body
    )
        : body(std::move(body)) {}
};

class IterativeLoopStatement : public Statement {
public:
    std::vector<std::unique_ptr<Statement>> body;
    std::string name; // name of the new variable

    explicit IterativeLoopStatement(
        std::vector<std::unique_ptr<Statement>> body,
        std::string name
    )
        : body(std::move(body)),
        name(std::move(name)) {}
};

class SpecifiedLoopStatement : public Statement {
public:
    std::vector<std::unique_ptr<Statement>> body;
    std::string name; // name of the new variable
    std::unique_ptr<Expression> times; // how many times we're looping 

    explicit SpecifiedLoopStatement(
        std::vector<std::unique_ptr<Statement>> body,
        std::string name,
        std::unique_ptr<Expression> times
    )
        : body(std::move(body)),
        name(std::move(name)),
        times(std::move(times)) {}
};

// ============================================================
// EXPRESSION NODES
// ============================================================

// Represents print(...) when its printf result is used as an expression.
class PrintExpression : public Expression {
public:
    std::unique_ptr<Expression> expression;

    explicit PrintExpression(std::unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}
};

/*
class EnumFieldAccessExpression : public Expression {
    std::string enumName;
    std::
}*/

class getElementCountExpression : public Expression {
public:
    std::unique_ptr<Expression> expression;

    explicit getElementCountExpression(std::unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}
};

class CATSExpression : public Expression {
public:
    std::unique_ptr<Expression> expression;

    explicit CATSExpression(std::unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}
};


class MallocExpression : public Expression {
public:
    std::unique_ptr<Expression> expression;

    explicit MallocExpression(std::unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}
};

class DerefExpression : public Expression {
public:
    std::string varName;

    explicit DerefExpression(std::string varName)
        : varName(std::move(varName)) {}
};

class TypeOfExpression : public Expression { // the TypeOfExpression class inherits from Expression class
public:
    std::unique_ptr<Expression> expression; // the TypeOfExpression class holds a Expression* called expression

    explicit TypeOfExpression(std::unique_ptr<Expression> expression) // this defines the constructor for TypeOfExpression. When you create a instance, you must pass an expression in.
        : expression(std::move(expression)) {} // The constructor receives a unique_ptr and transfers ownership of its object into the class member.
};

class ArrowExpression : public Expression {
public:
    std::unique_ptr<Expression> expression;
    std::string destType;
    // these fields are only used when the dest type is an array. These specify the array type and size
    std::string arrayElemType;
    std::uint64_t numOfElements;

    explicit ArrowExpression(
        std::unique_ptr<Expression> expression,
        std::string destType,
        std::string arrayElemType = "",
        std::uint64_t numOfElements = 0
    )
        : expression(std::move(expression)), destType(std::move(destType)), arrayElemType(std::move(arrayElemType)), numOfElements(std::move(numOfElements)) {}
};

class SliceExpression : public Expression {
public:
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;

    SliceExpression(
        std::unique_ptr<Expression> left,
        std::unique_ptr<Expression> right
    )
        : left(std::move(left)),
          right(std::move(right)) {}
};

class NewExpression : public Expression {
public:
    std::string type;

    explicit NewExpression(std::string type)
        : type(std::move(type)) {}
};

class CmdExpression : public Expression {
public:
    std::unique_ptr<Expression> command;

    CmdExpression(std::unique_ptr<Expression> command)
        : command(std::move(command)) {}
};

class InputExpression : public Expression {
public:
    std::unique_ptr<Expression> expression;

    explicit InputExpression(std::unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}
};

class FunctionCallExpression : public Expression {
public:
    std::string functionName;
    std::vector<std::unique_ptr<Expression>> arguments;

    FunctionCallExpression(
        std::string functionName,
        std::vector<std::unique_ptr<Expression>> arguments
    ) : functionName(std::move(functionName)),
        arguments(std::move(arguments)) {}
};

class WriteExpression : public Expression {
public:
    std::unique_ptr<Expression> file;
    std::unique_ptr<Expression> data;

    WriteExpression(std::unique_ptr<Expression> file, std::unique_ptr<Expression> data) : file(std::move(file)), data(std::move(data)) {}
};

class ReadExpression : public Expression {
public:
    std::unique_ptr<Expression> file;
    bool textMode;

    ReadExpression(std::unique_ptr<Expression> file, bool textMode) : file(std::move(file)), textMode(std::move(textMode)) {}
};

// Represents an expression used as a statement.
//
// Example:
//     someFunction();
//
// This gives us room to support standalone expressions
// without requiring them to be part of a declaration.
// Have no idea where this is used but if i delete it it wont compile
// DO NOT REMOVE
class ExpressionStatement : public Statement {
public:
    std::unique_ptr<Expression> expression;

    explicit ExpressionStatement(
        std::unique_ptr<Expression> expression
    )
        : expression(std::move(expression)) {}
};
