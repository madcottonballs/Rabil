#include "Token.hpp"
#include "Lexer.hpp"
#include <vector>
#include <string>
#include <filesystem>
bool containsOnlyDigits(const std::string& text);
bool containsOnlyDigitsOrDots(const std::string& text); 
bool containsDot(const std::string& text);

std::vector<Token> Lexer::closePreviousToken(std::vector<Token> tokens, std::string tokenBeingBuilt) {
    if (tokenBeingBuilt == "") {
        return tokens;
    }
//========================================= Literals =========================================
    if (containsOnlyDigits(tokenBeingBuilt)) {                                              // int literal
        tokens.emplace_back(TokenType::i32, tokenBeingBuilt);
    } else if (containsOnlyDigitsOrDots(tokenBeingBuilt) && containsDot(tokenBeingBuilt)) { // float literal
        tokens.emplace_back(TokenType::Float, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "true" || tokenBeingBuilt == "false") {
        tokens.emplace_back(TokenType::Bool, tokenBeingBuilt);
//========================================= Keywords =========================================
    } else if (tokenBeingBuilt == "let") {
        tokens.emplace_back(TokenType::Let, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "print") {
        tokens.emplace_back(TokenType::Print, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "exit") {
        tokens.emplace_back(TokenType::Exit, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "typeOf") {
        tokens.emplace_back(TokenType::TypeOf, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "input") {
        tokens.emplace_back(TokenType::Input, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "nop") {
        tokens.emplace_back(TokenType::Nop, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "x") {
        tokens.emplace_back(TokenType::X, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "deref") {
        tokens.emplace_back(TokenType::Deref, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "malloc") {
        tokens.emplace_back(TokenType::Malloc, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "charArrayToString") {
        tokens.emplace_back(TokenType::CATS, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "CATS") {
        tokens.emplace_back(TokenType::CATS, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "new") {
        tokens.emplace_back(TokenType::New, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "getElementCount") {
        tokens.emplace_back(TokenType::GetElementCount, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "open") {
        tokens.emplace_back(TokenType::Open, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "as") {
        tokens.emplace_back(TokenType::As, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "write") {
        tokens.emplace_back(TokenType::Write, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "read") {
        tokens.emplace_back(TokenType::Read, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "cmd") {
        tokens.emplace_back(TokenType::Cmd, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "struct") {
        tokens.emplace_back(TokenType::Struct, tokenBeingBuilt);
//========================================= Operators =========================================
    } else if (tokenBeingBuilt == "->") {
        tokens.emplace_back(TokenType::Arrow, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "==") {
        tokens.emplace_back(TokenType::Equal, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "!=") {
        tokens.emplace_back(TokenType::NotEq, tokenBeingBuilt);
    } else if (tokenBeingBuilt == ">=") {
        tokens.emplace_back(TokenType::GtrOrEq, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "<=") {
        tokens.emplace_back(TokenType::LessOrEq, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "+=") {
        tokens.emplace_back(TokenType::CompoundAdd, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "-=") {
        tokens.emplace_back(TokenType::CompoundSub, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "*=") {
        tokens.emplace_back(TokenType::CompoundMult, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "/=") {
        tokens.emplace_back(TokenType::CompoundDiv, tokenBeingBuilt);
//========================================= Boolean operators =========================================
    } else if (tokenBeingBuilt == "and") {
        tokens.emplace_back(TokenType::And, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "or") {
        tokens.emplace_back(TokenType::Or, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "not") {
        tokens.emplace_back(TokenType::Not, tokenBeingBuilt);
//========================================= Control flow =========================================
    } else if (tokenBeingBuilt == "if") {
        tokens.emplace_back(TokenType::If, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "else") {
        tokens.emplace_back(TokenType::Else, tokenBeingBuilt);        
    } else if (tokenBeingBuilt == "def") {
        tokens.emplace_back(TokenType::Def, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "return") {
        tokens.emplace_back(TokenType::Return, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "while") {
        tokens.emplace_back(TokenType::While, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "loop") {
        tokens.emplace_back(TokenType::Loop, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "times") {
        tokens.emplace_back(TokenType::Times, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "break") {
        tokens.emplace_back(TokenType::Break, tokenBeingBuilt);
    } else if (tokenBeingBuilt == "next") {
        tokens.emplace_back(TokenType::Next, tokenBeingBuilt);        
    } else if (tokenBeingBuilt == "namespace") {
        tokens.emplace_back(TokenType::Namespace, tokenBeingBuilt);        
    } else if (tokenBeingBuilt == "enum") {
        tokens.emplace_back(TokenType::Enum, tokenBeingBuilt);        
//========================================= Type ref's =========================================
    } else if ( // type ref --- UPDATE WHEN NEW TYPES ARE INTRODUCED
        tokenBeingBuilt == "i8" ||
        tokenBeingBuilt == "i16" ||
        tokenBeingBuilt == "i32" ||
        tokenBeingBuilt == "i64" ||
        tokenBeingBuilt == "string" ||
        tokenBeingBuilt == "float" || 
        tokenBeingBuilt == "bool" || 
        tokenBeingBuilt == "char" ||
        tokenBeingBuilt == "ptr" ||
        tokenBeingBuilt == "array" ||
        tokenBeingBuilt == "void")
        {
        tokens.emplace_back(TokenType::TypeRef, tokenBeingBuilt);
    } else {
        tokens.emplace_back(TokenType::Identifier, tokenBeingBuilt);        // default case
    }
    return tokens;
}
// helper function -- DO NOT REMOVE, STILL IN USE
bool containsOnlyDigits(const std::string& text) {
    for (char c : text) {
        if (c < '0' || c > '9') { // Check if the character is not a digit
            return false; // if the character is not a digit, the string is not a number
        }
    }
    return !text.empty(); // Treat an empty string as not being a number
}
// helper function -- DO NOT REMOVE, STILL IN USE
bool containsOnlyDigitsOrDots(const std::string& text) {
    for (char c : text) {
        if (c < '0' || c > '9') { // true only if c is not between 48 and 57 inclusive, which are the ASCII values for 0-9
            if (c != '.') { // Check if the character is not a dot
                return false; // if the character is not a digit or dot, the string is not a number
            }
        }
    }
    return !text.empty(); // Treat an empty string as not being a number
}
// helper function -- DO NOT REMOVE, STILL IN USE
bool containsDot(const std::string& text) {
    for (char c : text) {
        if (c == '.') { // Check if the character is a dot
            return true; // if the character is a dot, the string contains a dot
        }
    }
    return false; // if no dot was found, return false
}


std::vector<Token> Lexer::tokenize(std::string source, std::string sourceFileName) {
    std::vector<Token> tokens;
    size_t position = 0; // char index for entire source
    size_t line = 0;
    bool inString = false;
    bool inChar = false;
    std::string tokenBeingBuilt;

    TokenType lastTokensType;

    while (position < source.length()) { // main loop
        char current = source[position];
        if ((inString && current != '"') || (inChar && current != '\'')) {
            tokenBeingBuilt.push_back(current);
            position++;
            continue;
        }
        switch (current) {
            // Windows text files use CRLF line endings. Treat '\r' as a
            // separator too, so it cannot become part of an identifier token.
            case '\r':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                break;
            case '\n':
                line++;
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                break;
            case '+':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::Plus, "+");
                break;
            case '*':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::Star, "*");
                break;
            case '/':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::Slash, "/");
                break;
            case '-':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::Minus, "-");
                break;
            case '&':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::Ampersand, "&");
                break;
            case ';':
                line++;
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::Semicolon, ";");
                break;
            case '!':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::Exclaim, "!");
                break;
            case '(':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::LeftParen, "(");
                break;
            case ')':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::RightParen, ")");
                break;
            case '{':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::LeftCurly, "{");
                break;
            case '}':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::RightCurly, "}");
                break;
            case '[':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::LeftSquare, "[");
                break;
            case ']':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::RightSquare, "[");
                break;
            case ',':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::Comma, ",");
                break;
            case '%':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::Modulo, "%");
                break;
            case '<':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::Less, "<");
                break;
            case ':':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                tokens.emplace_back(TokenType::Colon, ":");
                break;
            case '>':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                if (tokens.back().type == TokenType::Minus) { // if the last token was a minus
                    tokenBeingBuilt = "->";
                    tokens.pop_back(); // remove the last token from the tokens vector
                } else { // if the last token wasn't a minus, then this is a greater than oper
                    tokens.emplace_back(TokenType::Greater, ">");
                    tokenBeingBuilt.clear();
                }
                break;
            case '.':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                if (tokens.back().type == TokenType::i32) { // if the last token is an integer, then this dot is part of a float, so we need to add it to the token being built and remove the last token from the tokens vector
                    tokenBeingBuilt = tokens.back().value + "."; // add the last token's value and the dot to the token being built
                    tokens.pop_back(); // remove the last token from the tokens vector
                } else { // if the last token is not an integer, then this dot is a dot operator, so we can add it to the tokens vector
                    tokens.emplace_back(TokenType::Dot, ".");
                    tokenBeingBuilt.clear();
                }
                break;
            case '=':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                lastTokensType = tokens.back().type;
                
                if (lastTokensType == TokenType::Assign) { // if the last token was a equal sign, change the token being built to be the equality oper, which is then turned into a proper token later
                    tokenBeingBuilt = "==";
                    tokens.pop_back(); // remove the last token from the tokens vector
                } else if (lastTokensType == TokenType::Exclaim) { // if the last token was a !, change the token being built to be the not equal oper, which is then turned into a proper token later
                    tokenBeingBuilt = "!=";
                    tokens.pop_back(); // remove the last token from the tokens vector
                } else if (lastTokensType == TokenType::Greater) { // if the last token was a >, change the token being built to be the GtrOrEq oper, which is then turned into a proper token later
                    tokenBeingBuilt = ">=";
                    tokens.pop_back(); // remove the last token from the tokens vector
                } else if (lastTokensType == TokenType::Less) { // if the last token was a <, change the token being built to be the LessOrEq oper, which is then turned into a proper token later
                    tokenBeingBuilt = "<=";
                    tokens.pop_back(); // remove the last token from the tokens vector
                } else if (lastTokensType == TokenType::Plus) { // if the last token was a +, change the token being built to be the CompoundAdd oper, which is then turned into a proper token later
                    tokenBeingBuilt = "+=";
                    tokens.pop_back(); // remove the last token from the tokens vector
                } else if (lastTokensType == TokenType::Minus) { // if the last token was a -, change the token being built to be the CompoundSub oper, which is then turned into a proper token later
                    tokenBeingBuilt = "-=";
                    tokens.pop_back(); // remove the last token from the tokens vector
                } else if (lastTokensType == TokenType::Star) { // if the last token was a *, change the token being built to be the CompoundMult oper, which is then turned into a proper token later
                    tokenBeingBuilt = "*=";
                    tokens.pop_back(); // remove the last token from the tokens vector
                } else if (lastTokensType == TokenType::Slash) { // if the last token was a /, change the token being built to be the CompoundDiv oper, which is then turned into a proper token later
                    tokenBeingBuilt = "/=";
                    tokens.pop_back(); // remove the last token from the tokens vector
                } else {
                    tokens.emplace_back(TokenType::Assign, "=");
                }
                break;
            case '\"':
                if (inString) { // means this is the end quotation mark, meaning the token being built has reached the end and can be added to the tokens vector
                    tokens.emplace_back(TokenType::String, tokenBeingBuilt);
                    tokenBeingBuilt.clear();
                    inString = false;
                } else { // means it's the start of a string
                    inString = true;
                }
                break;
            case '\'':
                if (inChar) { // means this is the end quotation mark, meaning the token being built has reached the end and can be added to the tokens vector
                    tokens.emplace_back(TokenType::Char, tokenBeingBuilt);
                    tokenBeingBuilt.clear();
                    inChar = false;
                } else { // means it's the start of a char
                    inChar = true;
                }
                break;
            case ' ':
                tokens = closePreviousToken(tokens, tokenBeingBuilt);
                tokenBeingBuilt.clear();
                break;
            default:
                tokenBeingBuilt.push_back(source[position]); // adds the current char to the token being built
                break;
        }

        position++;
    }
    tokens = closePreviousToken(tokens, tokenBeingBuilt);
    return tokens;
}
