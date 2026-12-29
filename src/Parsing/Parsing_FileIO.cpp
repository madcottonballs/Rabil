#include "Parser.hpp"
std::unique_ptr<Statement> Parser::parseOpenStatement() { // open ( string_Filename , string_mode ) as identifier_varName { Body }
    advance(); // consume open

    if (!match(TokenType::LeftParen)) {
        reportParserError("Could not find opening parenthesis in open(fileName, mode) as var { block } function.");
    }

    auto fileName = parseAddition(); // Parse the expression

    if (!match(TokenType::Comma)) {
        reportParserError("Could not find comma in open(fileName, mode) as var { block } function. Possibly only one argument was given.");
    }

    auto mode = parseAddition(); // Parse the expression

    if (!match(TokenType::RightParen)) {
        reportParserError("Could not find closing parenthesis in open(fileName, mode) as var { block } function.");
    }

    if (!match(TokenType::As)) {
        reportParserError("Could not find \"as\" keyword in open(fileName, mode) as var { block } function.");
    }

    if (!check(TokenType::Identifier)) {
        reportParserError("Could not find var name in open(fileName, mode) as var { block } function.");
    }

    std::string varName = advance().value;

    if (!match(TokenType::LeftCurly)) {
        reportParserError("Could not find opening curly bracket in open(fileName, mode) as var { block } function.");
    }

    auto body = helper_FindClosingCurly();

    return std::make_unique<OpenStatement>(
        std::move(fileName),
        std::move(mode),
        std::move(varName),
        std::move(body)
    );

}

std::unique_ptr<Expression> Parser::parseWriteExpression() {
    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'write'.");
    }

    std::unique_ptr<Expression> file = parseAddition();
    
    if (!match(TokenType::Comma)) {
        reportParserError("Expected ',' between write expression arguments.");
    }
    
    std::unique_ptr<Expression> data = parseAddition();

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after write expression.");
    }

    return std::make_unique<WriteExpression>(std::move(file), std::move(data));
 
}

std::unique_ptr<Expression> Parser::parseReadExpression() {
    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'read'.");
    }

    std::unique_ptr<Expression> file = parseAddition();
    
    if (!match(TokenType::Comma)) {
        reportParserError("Expected ',' between read expression arguments.");
    }

    if (!check(TokenType::Bool)) {
        reportParserError("Expected bool literal between as the second read() argument. Boolean variables not supported for the textMode argument.");
    }
    
    bool textMode = advance().value == "true"; // converts "true" and "false" to true and false.

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after read expression.");
    }

    return std::make_unique<ReadExpression>(std::move(file), std::move(textMode));
}
