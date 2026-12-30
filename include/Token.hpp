#pragma once

#include <string>

enum class TokenType {
    // All entries in the enum must be capitalized

    // Literals and identifiers
    Identifier,
    String,
    Float,
    Bool,
    i8,
    i16,
    i32,
    i64,
    Char,
    Ptr,
    X, // used in array definitions

    // Keywords
    Let,
    Print,
    Exit,
    TypeOf,
    TypeRef,
    Def,
    Return,
    Input,
    If,
    Else,
    Nop,
    While,
    Loop,
    Times,
    Deref,
    Malloc,
    Break,
    Next,
    CATS,
    Namespace,
    New,
    GetElementCount,
    Enum,
    Open,
    As,
    Write,
    Read,
    Cmd,
    Struct,

    // Keywords/Operators
    And,
    Or,
    Not,

    // Operators
    Plus,
    Minus,
    Star,
    Slash,
    Assign,
    Equal,
    Dot,
    Arrow,
    Modulo,
    Ampersand,
    Colon,
    
    Greater,
    Less,
    GtrOrEq,
    LessOrEq,
    NotEq,

    CompoundAdd,
    CompoundSub,
    CompoundMult,
    CompoundDiv,

    // Punctuation
    Semicolon,
    LeftParen,
    RightParen,
    LeftCurly,
    RightCurly,
    Exclaim,
    Comma,
    LeftSquare,
    RightSquare,

    // Special
    EndOfFile,
    Unknown
};

enum class ValueKind {
    I8,
    I16,
    I32,
    I64,
    Float,
    Bool,
    String,
    Char,
    Ptr,
    Array,
    Void,
    Struct
};

struct Token {
    TokenType type;
    std::string value;
};
