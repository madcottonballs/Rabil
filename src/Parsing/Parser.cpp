
#include "Parser.hpp"
#include "IRGeneratorInternal.hpp"

#include <utility>
#include <iostream>
#include <cstdlib>
#include <string>
#include <cstdint>
#include <variant>


[[noreturn]] void Parser::reportParserError(const char* message) const {
    std::cerr << "Rabil compilation Parser Error at token index " << std::to_string(position) << " : " << message << '\n';
    std::exit(EXIT_FAILURE);
}




// Constructor
Parser::Parser(std::vector<Token> tokens)
    : tokens(std::move(tokens)) {}

// Returns the current token.
const Token& Parser::currentToken() const {
    if (position >= tokens.size()) {
        reportParserError("Unexpected end of token stream.");
    }

    return tokens[position];
}

// Consumes the current token and returns it. Increments position.
const Token& Parser::advance() {
    const Token& token = currentToken();
    position++;
    return token;
}

// Consumes a token if it matches.
bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }

    return false;
}

// Checks the current token without consuming it.
bool Parser::check(TokenType type) const {
    if (position >= tokens.size()) {
        return false;
    }

    return currentToken().type == type;
}

// ---------------- EXPRESSION PARSING ----------------
// Literals, variables and parenthesized expressions.
std::unique_ptr<Expression> Parser::parsePrimary() {
    // all these match(rabil_type)'s are used to translate a i32 token into an AST node representing a i32
    if (match(TokenType::Bool)) {
        const Token& token = tokens[position - 1];
        if (token.value == "true") {
            return std::make_unique<BoolLiteral>(1);
        } else if (token.value == "false") {
            return std::make_unique<BoolLiteral>(0);
        }
    }
    if (match(TokenType::i8)) {
        const Token& token = tokens[position - 1];
        return std::make_unique<i8Literal>(
            static_cast<std::int8_t>(std::stoll(token.value))
        );
    }
    if (match(TokenType::i16)) {
        const Token& token = tokens[position - 1];
        return std::make_unique<i16Literal>(
            static_cast<std::int16_t>(std::stoll(token.value))
        );
    }
    if (match(TokenType::i32)) {
        const Token& token = tokens[position - 1];
        return std::make_unique<i32Literal>(
            static_cast<std::int32_t>(std::stoll(token.value))
        );
    }
    if (match(TokenType::i64)) {
        const Token& token = tokens[position - 1];
        return std::make_unique<i64Literal>(
            std::stoll(token.value)
        );
    }

    if (match(TokenType::Float)) {
        const Token& token = tokens[position - 1];
        return std::make_unique<FloatLiteral>(
            std::stod(token.value)
        );
    }

    if (match(TokenType::String)) {
        const Token& token = tokens[position - 1];
        return std::make_unique<StringLiteral>(token.value);
    }

    if (match(TokenType::Char)) {
        const Token& token = tokens[position - 1];
        return std::make_unique<CharLiteral>(token.value.at(0));
    }


    if (check(TokenType::Identifier)) { // this branch checks for variable expressions, enum field access, function calls, and indexed variable expressions
        std::string mutatedId = advance().value; // short for mutated identifier

        bool isEnumField = enums.contains(mutatedId); // checks if the enums contains an entry for the identifier.value

        if (isEnumField) {
            if (!match(TokenType::Dot)) {
                reportParserError("Afted name of enum, expected dot followed by field name, could not find dot.");
            }
            if (!check(TokenType::Identifier)) {
                reportParserError("Afted name of enum, expected dot followed by field name, could not find field name.");
            }
            std::string fieldName = advance().value;

            std::unordered_map<std::string, i32Literal> fields = enums.at(mutatedId);

            auto it = fields.find(fieldName); // it is the field we're looking for

            if (it == fields.end()) {
                std::string errorMessage = 
                    std::string("Tried to access field named \'") +
                    fieldName +
                    std::string("\' of enum named \'") +
                    mutatedId +
                    std::string("\' but that enum doesn't have a field named that.");

                reportParserError(errorMessage.c_str());
            }

            i32Literal fieldValue = it->second;

            return std::make_unique<i32Literal>(fieldValue.value);
        }

        while (match(TokenType::Dot)) {
            if (check(TokenType::Identifier)) {
                mutatedId += "." + advance().value; // advance() returns the currentToken AND advances to the next
            } else {
                reportParserError("Invalid dot operator structure, expected |identifier|.|identifier|");
            }
        }
        
        
        if (check(TokenType::LeftParen)) {
            return parseFunctionCall(mutatedId);
        } else if (check(TokenType::LeftSquare)) {
            return parseIndexedVariableExpression(mutatedId); // cursor is over opening left square bracket
        }
        return std::make_unique<VariableExpression>(mutatedId);
    }

    if (match(TokenType::Print)) {
        return parsePrintExpression();
    }

    if (match(TokenType::TypeOf)) {
        return parseTypeOfExpression();
    }

    if (match(TokenType::Deref)) {
        return parseDerefExpression();
    }

    if (match(TokenType::Input)) {
        return parseInputExpression();
    }

    if (match(TokenType::Malloc)) {
        return parseMallocExpression();
    }    

    if (match(TokenType::CATS)) {
        return parseCATSExpression();
    }

    if (match(TokenType::New)) {
        return parseNewExpression();
    }

    if (match(TokenType::GetElementCount)) {
        return parseGECExpression();
    }

    if (match(TokenType::Write)) {
        return parseWriteExpression();
    }

    if (match(TokenType::Read)) {
        return parseReadExpression();
    }

    if (match(TokenType::Cmd)) {
        return parseCmdExpression();
    }

    // add new expression functions above HERE

    if (match(TokenType::LeftParen)) {
        auto expression = parseAddition();

        if (!match(TokenType::RightParen)) {
            reportParserError("Expected closing parenthesis.");
        }

        return expression;
    }
    if (match(TokenType::LeftSquare)) { // correct syntax: LeftSquare TypeRef x i32 RightSquare
        std::string typeOfArray = currentToken().value;

        if (!match(TokenType::TypeRef)) {
            reportParserError("Expected a typeRef as first argument in array definition");
        }

        if (!match(TokenType::X)) {
            reportParserError("Expected an x between a typeRef and the number of elements in the array in array definition");
        }

        std::string numOfElementsAsString = currentToken().value;

        if (!match(TokenType::i32)) {
            reportParserError("Expected an i32 literal as the element count for the array definition");
        }

        int numOfElementsAsInt = std::stoi(numOfElementsAsString); // only convert the string value to an int when it's been confirmed it's an i32, otherwise it could result in a runtime type conversion error 

        if (!match(TokenType::RightSquare)) {
            reportParserError("Expected closing square bracket.");
        }

        return std::make_unique<ArrayDec>(std::move(numOfElementsAsInt), std::move(typeOfArray));
    }

    reportParserError("Expected an expression.");
}
// ============================================= STATEMENT PARSING ============================================= 

// Chooses which statement parser to use.
std::unique_ptr<Statement> Parser::parseStatement() {

    if (check(TokenType::Let)) {
        return parseVariableDeclaration();
    }

    if (check(TokenType::Print)) {
        return parsePrintStatement();
    }

    if (check(TokenType::Exit)) {
        return parseExitStatement();
    }

    if (check(TokenType::Return)) {
        return parseReturnStatement();
    }

    if (check(TokenType::Break)) {
        return parseBreakStatement();
    }
    if (check(TokenType::Next)) {
        return parseNextStatement();
    }



    if (check(TokenType::Identifier)) {
        if (position + 1 < tokens.size()) {
            if (tokens[position + 1].type == TokenType::Assign) { // scalar variable reassignment: foo = 0;
                return parseReassignStatement();
            } else if (tokens[position + 1].type == TokenType::LeftSquare){ // array/string indexed reassignment: foo [ expression ] = 0;
                return parseIndexedReassignStatement();
            }
        }
    }

    if (check(TokenType::Identifier) && position + 1 < tokens.size() &&
        tokens[position + 1].type == TokenType::CompoundAdd) {
        return parseCompoundStatement("add");
    }

    if (check(TokenType::Identifier) && position + 1 < tokens.size() &&
        tokens[position + 1].type == TokenType::CompoundSub) {
        return parseCompoundStatement("sub");
    }

    if (check(TokenType::Identifier) && position + 1 < tokens.size() &&
        tokens[position + 1].type == TokenType::CompoundMult) {
        return parseCompoundStatement("mult");
    }

    if (check(TokenType::Identifier) && position + 1 < tokens.size() &&
        tokens[position + 1].type == TokenType::CompoundDiv) {
        return parseCompoundStatement("div");
    }

    if (check(TokenType::Def)) {
        return parseFunctionDef();
    }

    if (check(TokenType::If)) {
        return parseIfStatement(); // also parses the else branch if it exists
    }

    if (check(TokenType::Nop)) {
        return parseNopStatement();
    }
    
    if (check(TokenType::While)) {
        return parseWhileStatement();
    }

    if (check(TokenType::Loop)) {
        return parseAnyLoopStatement();
    }

    if (check(TokenType::Namespace)) {
        return parseNamespaceStatement();
    }

    if (check(TokenType::Enum)) {
        return parseEnumStatement();
    }

    if (check(TokenType::Open)) {
        return parseOpenStatement();
    }

    if (check(TokenType::Struct)) {
        return parseStructDefStatement();
    }
    
    // Otherwise, treat it as an expression statement.
    auto expression = parseAddition();

    if (!match(TokenType::Semicolon)) {
        reportParserError("Expected ';' after expression.");
    }

    return std::make_unique<ExpressionStatement>(
        std::move(expression)
    );
}

// ---------------- PROGRAM PARSING ----------------

// Parses statements until the token stream is exhausted.
std::unique_ptr<Program> Parser::parse() {

    auto program = std::make_unique<Program>();

    while (position < tokens.size()) {
        program->statements.push_back(parseStatement());
    }

    return program;
}
