#include "Parser.hpp"

// ============================================= Parse expressions helpers ============================================= 
std::unique_ptr<Expression> Parser::parseCmdExpression() {
    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'cmd'.");
    }

    std::unique_ptr<Expression> command = parseAddition();
    
    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after cmd expression.");
    }

    return std::make_unique<CmdExpression>(std::move(command));
}

std::unique_ptr<Expression> Parser::parseFunctionCall(std::string functionName) {
    match(TokenType::LeftParen);
    std::vector<std::unique_ptr<Expression>> arguments;
    if (!check(TokenType::RightParen)) {
        do {
            arguments.push_back(parseAddition());
        } while (match(TokenType::Comma));
    }
    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after function arguments.");
    }
    return std::make_unique<FunctionCallExpression>(
        std::move(functionName), std::move(arguments)
    );
}

std::unique_ptr<Expression> Parser::parseInputExpression() {
    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'input'.");
    }

    auto expression = parseAddition();

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after 'input'.");
    }
    return std::make_unique<InputExpression>(std::move(expression));
}

std::unique_ptr<Expression> Parser::parsePrintExpression() {
    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'print'.");
    }

    auto expression = parseAddition();

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after print expression.");
    }

    return std::make_unique<PrintExpression>(std::move(expression));
}

std::unique_ptr<Expression> Parser::parseMallocExpression() {
    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'malloc'.");
    }

    auto expression = parseAddition();

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after malloc expression.");
    }

    return std::make_unique<MallocExpression>(std::move(expression));
}


std::unique_ptr<Expression> Parser::parseDerefExpression() {
    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'deref'.");
    }

    Token var = currentToken();
    if (!match(TokenType::Identifier)) {
        reportParserError("Expected a variable name to be passed into deref() function.");
    }

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after deref expression.");
    }

    return std::make_unique<DerefExpression>(std::move(var.value));
}

std::unique_ptr<Expression> Parser::parseGECExpression() {
    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'getElementCount'.");
    }

    auto expression = parseAddition();

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after 'getElementCount' expression.");
    }

    return std::make_unique<getElementCountExpression>(std::move(expression));
}


std::unique_ptr<Expression> Parser::parseCATSExpression() {

    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'CATS'.");
    }

    auto expression = parseAddition(); // Parse the expression to be printed.

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after CATS expression.");
    }

    return std::make_unique<CATSExpression>(
        std::move(expression)
    );
}

std::unique_ptr<Expression> Parser::parseNewExpression() {
    if (!match(TokenType::LeftParen)) {
        reportParserError("Malformed New function: Expected '(' after 'New' keyword.");
    }

    std::string typeref;

    if (check(TokenType::TypeRef)) {
        typeref = advance().value;
    } else {
        reportParserError("Malformed New function: expected a typeRef as the argument");
    }

    if (!match(TokenType::RightParen)) {
        reportParserError("Malformed New function: Expected ')' after 'New' expression.");
    }

    return std::make_unique<NewExpression>(
        std::move(typeref)
    );
}


std::unique_ptr<Expression> Parser::parseTypeOfExpression() {
    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'typeOf'.");
    }

    auto expression = parseAddition();

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after typeOf expression.");
    }

    return std::make_unique<TypeOfExpression>(std::move(expression));
}

std::unique_ptr<Expression> Parser::parseArrowExpression() { // [expression] -> [TypeRef]

    auto expression = parseAddition(); // parse the expression
    

    if (!match(TokenType::Arrow)) {
        reportParserError("Expected arrow operator between expression and a TypeRef");
    }

    if (!check(TokenType::TypeRef)) {
        reportParserError("Expected TypeRef after arrow operator");
    }
    const std::string destinationType = currentToken().value;
    std::string arrayElemType;
    std::uint64_t numOfElements = 0;

    advance(); // consume typeRef

    if (destinationType == "array") { // then we expect the token stream to look like (expression -> array[typeRef x i32]) 
        if (!match(TokenType::LeftSquare)) {
            reportParserError("Expected cast syntax to be: expression -> array[typeRef x i32], instead could not find opening square bracket.");
        }
        if (!check(TokenType::TypeRef)) {
            reportParserError("Expected cast syntax to be: expression -> array[typeRef x i32], instead could not find opening square bracket.");
        }
        arrayElemType = advance().value;

        if (!match(TokenType::X)) {
            reportParserError("Expected cast syntax to be: expression -> array[typeRef x i32], instead could not find the x in the array type and size specification.");
        }

        if (!check(TokenType::i32)) {
            reportParserError("Expected cast syntax to be: expression -> array[typeRef x i32], instead could not find i32 literal.");
        }
        numOfElements = std::stoull(advance().value);

        if (!match(TokenType::RightSquare)) {
            reportParserError("Expected cast syntax to be: expression -> array[typeRef x i32], instead could not find closing square bracket.");
        }
    }

    return std::make_unique<ArrowExpression>(
        std::move(expression), destinationType, std::move(arrayElemType), std::move(numOfElements)
    );
}

// cursor is over opening left bracket
std::unique_ptr<Expression> Parser::parseIndexedVariableExpression(std::string varName) {
    std::unique_ptr<Expression> index;
    if (!match(TokenType::LeftSquare)) {
        reportParserError("Expected left square bracket following identifier in indexed variable retrieval");
    }

    index = parseAddition(); 

    if (!match(TokenType::RightSquare)) {
        reportParserError("Expected right square bracket following index expression in indexed variable retrieval");
    }

    return std::make_unique<IndexedVariableExpression>(std::move(varName), std::move(index));
}

// Unary minus.
std::unique_ptr<Expression> Parser::parseUnary() {

    if (match(TokenType::Minus)) {
        return std::make_unique<UnaryExpression>(
            TokenType::Minus,
            parseUnary()
        );
    } else if (match(TokenType::Not)) {
        return std::make_unique<UnaryExpression>(
            TokenType::Not,
            parseUnary()
        );
    } else if (match(TokenType::Ampersand)) {
        return std::make_unique<UnaryExpression>(
            TokenType::Ampersand,
            parseUnary()
        );
    }

    return parsePrimary();
}

// Multiplication and division.
std::unique_ptr<Expression> Parser::parseMultiplication() {

    auto left = parseBooleanOpers();

    while (check(TokenType::Star) || check(TokenType::Slash) || check(TokenType::Modulo)) {

        TokenType op = advance().type;
        auto right = parseBooleanOpers();

        left = std::make_unique<BinaryExpression>(
            std::move(left),
            op,
            std::move(right)
        );
    }

    return left;
}

// Boolean algebra.
std::unique_ptr<Expression> Parser::parseBooleanOpers() {

    auto left = parseUnary();

    while (
        check(TokenType::Equal) ||
         check(TokenType::Greater) ||
          check(TokenType::Less) ||
           check(TokenType::NotEq) ||
            check(TokenType::GtrOrEq) ||
             check(TokenType::LessOrEq) ||
              check(TokenType::And) ||
               check(TokenType::Or)) { // add OR checks for each boolean operator as it gets added

        TokenType op = advance().type;
        auto right = parseUnary();

        left = std::make_unique<BinaryExpression>(
            std::move(left),
            op,
            std::move(right)
        );
    }

    return left;
}

// Addition and subtraction. Also parses multiplication, division, and boolean opers, unary for both sides.
std::unique_ptr<Expression> Parser::parseAddition() {

    auto left = parseMultiplication();

    while (check(TokenType::Plus) || check(TokenType::Minus)) {

        TokenType op = advance().type;
        auto right = parseMultiplication();

        left = std::make_unique<BinaryExpression>(
            std::move(left),
            op,
            std::move(right)
        );
    }

    // A cast applies to the expression parsed so far: value -> type.
    if (match(TokenType::Arrow)) {
        if (!check(TokenType::TypeRef)) {
            reportParserError("Expected TypeRef after arrow operator");
        }
        const std::string destinationType = currentToken().value;
        std::string arrayElemType;
        std::uint64_t numOfElements = 0;
        advance();

        if (destinationType == "array") {
            if (!match(TokenType::LeftSquare)) {
                reportParserError("Expected '[' after array cast type.");
            }
            if (!check(TokenType::TypeRef)) {
                reportParserError("Expected a type reference for array cast elements.");
            }
            arrayElemType = advance().value;

            if (!match(TokenType::X)) {
                reportParserError("Expected 'x' in array cast type.");
            }
            if (!check(TokenType::i32)) {
                reportParserError("Expected an i32 element count in array cast type.");
            }
            numOfElements = std::stoull(advance().value);

            if (!match(TokenType::RightSquare)) {
                reportParserError("Expected ']' after array cast type.");
            }
        }

        left = std::make_unique<ArrowExpression>(
            std::move(left),
            destinationType,
            std::move(arrayElemType),
            numOfElements
        );
    } else if (match(TokenType::Colon)) { // expression:expression
        auto right = parseMultiplication();

        left = std::make_unique<SliceExpression>(
            std::move(left), std::move(right)
        );
    }

    return left;
}

