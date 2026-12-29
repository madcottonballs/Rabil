#include "Parser.hpp"
// Parses: let name = expression;
std::unique_ptr<Statement> Parser::parseVariableDeclaration() { // correct syntax: let name = expression;

    advance(); // Consume 'let'.

    if (!check(TokenType::Identifier)) {
        reportParserError("Expected variable name after 'let'.");
    }

    std::string name = advance().value;

    if (!match(TokenType::Assign)) {
        reportParserError("Expected '=' after variable name.");
    }

    auto initializer = parseAddition(); // Parse the expression that initializes the variable.

    if (!match(TokenType::Semicolon)) {
        reportParserError("Expected ';' after variable declaration.");
    }

    return std::make_unique<VariableDeclaration>(
        name,
        std::move(initializer)
    ); // Packages the variable name and initializer into a VariableDeclaration statement.
}

std::unique_ptr<Statement> Parser::parseReassignStatement() { // correct syntax: name = expression;
    
    if (!check(TokenType::Identifier)) { // checks but doesnt consume
        reportParserError("Expected variable name for a reassignment statement");
    }

    std::string name = currentToken().value;

    advance(); // consumes the variable name token

    if (!match(TokenType::Assign)) {
        reportParserError("Expected '=' after variable name.");
    }

    auto newValue = parseAddition(); // Parse the expression that is the newvalue for the variable.

    if (!match(TokenType::Semicolon)) {
        reportParserError("Expected ';' after variable declaration.");
    }

    return std::make_unique<VariableReassignment>(
        name,
        std::move(newValue)
    ); // Packages the variable name and newValue into a VariableReassignment statement.
}

std::unique_ptr<Statement> Parser::parseIndexedReassignStatement() { // correct syntax: name [ expression ] = expression;
    
    if (!check(TokenType::Identifier)) { // checks but doesnt consume
        reportParserError("Expected variable name for an indexed reassignment statement");
    }

    std::string name = currentToken().value;

    advance(); // consumes the variable name token

    if (!match(TokenType::LeftSquare)) {
        reportParserError("Expected '[' after variable name in indexed reassignment statement.");
    }

    std::unique_ptr<Expression> index = parseAddition(); // Parse the expression that is the index for the variable.

    if (!match(TokenType::RightSquare)) {
        reportParserError("Expected ']' after index in indexed reassignment statement.");
    }

    if (!match(TokenType::Assign)) {
        reportParserError("Expected '=' after [ index ] in indexed reassignment statement.");
    }

    std::unique_ptr<Expression> newValue = parseAddition(); // Parse the expression that is the newValue for the variable.

    if (!match(TokenType::Semicolon)) {
        reportParserError("Expected ';' after variable declaration.");
    }

    return std::make_unique<IndexedVariableReassignment>(
        std::move(name),
        std::move(newValue),
        std::move(index)
    ); // Packages the variable name and newValue and index into a IndexedVariableReassignment statement.
}


std::unique_ptr<Statement> Parser::parseCompoundStatement(std::string operation) { // correct syntax: name += expression;
    
    if (!check(TokenType::Identifier)) { // checks but doesnt consume
        reportParserError("Expected variable name for a compound statement");
    }

    std::string name = currentToken().value;

    advance(); // consumes the variable name token

    if (operation == "add") {
        if (!match(TokenType::CompoundAdd)) {
            reportParserError("Expected '+=' after variable name.");
        }
    } else if (operation == "sub") {
        if (!match(TokenType::CompoundSub)) {
            reportParserError("Expected '-=' after variable name.");
        }
    } else if (operation == "mult") {
        if (!match(TokenType::CompoundMult)) {
            reportParserError("Expected '*=' after variable name.");
        }
    } else if (operation == "div") {
        if (!match(TokenType::CompoundDiv)) {
            reportParserError("Expected '/=' after variable name.");
        }
    } else {
        reportParserError("Valid operations are add, sub, mult, and div");
    }


    auto newValue = parseAddition(); // Parse the expression that is the newvalue for the variable.

    if (!match(TokenType::Semicolon)) {
        reportParserError("Expected ';' after variable declaration.");
    }

    if (operation == "add") {
        return std::make_unique<CompoundAdd>(name, std::move(newValue)); 
    } else if (operation == "sub") {
        return std::make_unique<CompoundSub>(name, std::move(newValue)); 
    } else if (operation == "mult") {
        return std::make_unique<CompoundMul>(name, std::move(newValue)); 
    } else if (operation == "div") {
        return std::make_unique<CompoundDiv>(name, std::move(newValue)); 
    } else {
        reportParserError("Valid operations are add, sub, mult, and div");
    }

}

// Parses: print expression;
std::unique_ptr<Statement> Parser::parsePrintStatement() { // correct syntax: print(expression);

    advance(); // Consume 'print'.

    // match() checks for the token and consumes it. Using check() here would
    // only look at '(' without advancing, leaving the parser in the wrong
    // place when it tries to read the expression inside print(...).
    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'print'.");
    }

    auto expression = parseAddition(); // Parse the expression to be printed.

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after print statement.");
    }

    if (!match(TokenType::Semicolon)) {
        reportParserError("Expected ';' after print statement.");
    }

    return std::make_unique<PrintStatement>(
        std::move(expression)
    );
}
