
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

    
    // Otherwise, treat it as an expression statement.
    auto expression = parseAddition();

    if (!match(TokenType::Semicolon)) {
        reportParserError("Expected ';' after expression.");
    }

    return std::make_unique<ExpressionStatement>(
        std::move(expression)
    );
}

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


// Parses: if statement;
std::unique_ptr<Statement> Parser::parseIfStatement() { // correct syntax: if |Bool| {};

    advance(); // Consume 'if'.

    auto expression = parseAddition(); // Parse the expression

    if (!match(TokenType::LeftCurly)) {
        reportParserError("Expected opening curly bracket after Bool in an if statement.");
    }

    // find closing curly bracket for then branch
    std::vector<std::unique_ptr<Statement>> Thenbody;
    int nested = 1;
    while (true) {
        if (position >= tokens.size()) {
            reportParserError("Expected '}' after if body.");
        }
        if (check(TokenType::LeftCurly)) {
            nested++;
        }
        if (check(TokenType::RightCurly)) {
            nested--;
            if (nested == 0) {
                break;
            }
        }
        Thenbody.push_back(parseStatement());
    }

    advance(); // consume the closing curly bracket

    if (match(TokenType::Else)) { // if this is an if statement WITH an else branch, we need to package the Statement with the else body as well
        if (!match(TokenType::LeftCurly)) {
            reportParserError("Expected opening curly bracket after else statement.");
        }

        // find closing curly bracket for else branch
        std::vector<std::unique_ptr<Statement>> Elsebody;
        int nested = 1;
        while (true) {
            if (position >= tokens.size()) {
                reportParserError("Expected '}' after else body.");
            }
            if (check(TokenType::LeftCurly)) {
                nested++;
            }
            if (check(TokenType::RightCurly)) {
                nested--;
                if (nested == 0) {
                    break;
                }
            }
            Elsebody.push_back(parseStatement());
        }

        advance(); // consume the closing curly bracket for else branch

        return std::make_unique<IfElseStatement>(
            std::move(expression),
            std::move(Thenbody),
            std::move(Elsebody)
        );
    } else { // if this is just an if statement with no else branch
        return std::make_unique<IfStatement>(
            std::move(expression),
            std::move(Thenbody)
        );
    }

}

std::unique_ptr<Statement> Parser::parseWhileStatement() { // correct syntax: while |bool| { };

    advance(); // Consume 'if'.

    auto expression = parseAddition(); // Parse the expression

    if (!match(TokenType::LeftCurly)) {
        reportParserError("Expected opening curly bracket after Bool in a while statement.");
    }

    // find closing curly bracket for while body
    std::vector<std::unique_ptr<Statement>> body = helper_FindClosingCurly();
    
    return std::make_unique<WhileStatement>(
            std::move(expression),
            std::move(body)
        );
    }
    
std::unique_ptr<Statement> Parser::parseNamespaceStatement() { // correct syntax: namespace |identifier| { };

    advance(); // Consume 'namespace'.

    
    if (!check(TokenType::Identifier)) {
        reportParserError("Expected an identifier after 'namespace'.");
    }

    Token name = advance(); // returns the current token AND advances 
    
    if (!match(TokenType::LeftCurly)) {
        reportParserError("Expected opening curly bracket after identifier in a namespace statement.");
    }

    // find closing curly bracket for while body
    std::vector<std::unique_ptr<Statement>> body = helper_FindClosingCurly();
    
    return std::make_unique<NamespaceStatement>(
            std::move(name.value),
            std::move(body)
        );
    }

std::unique_ptr<Statement> Parser::parseEnumStatement() { // correct syntax: enum |identifier| { }
    // enumName, names, and values are variables used to collect data for the EnumStatement AST node generated by this function
    std::string enumName;
    std::vector<std::string> names;
    std::vector<i32Literal> values;

    std::int32_t i = 0;

    // fieldName and fieldValue are variables updated every loop iteration 
    std::string fieldName;
    int fieldValue;
    // fields is a variable used to store the data so the fields can be added to the Parser Enum map
    EnumFields fields;

    advance(); // consume 'enum'

    if (!check(TokenType::Identifier)) {
        reportParserError("Expected identifier for the enum name after enum keyword.");
    }

    enumName = advance().value;

    if (!match(TokenType::LeftCurly)) {
        reportParserError("Expected opening curly bracket to denote start of enum block following identifier.");
    }

    while (true) { // every loop iteration processes 1 field
        if (!check(TokenType::Identifier)) { // start of field
            reportParserError("In enum body, expected fields of syntax \"NAME,\" or \"NAME = INT_LITERAL,\". Could not find field name.");
        }
        fieldName = advance().value;
        names.push_back(fieldName);

        if (match(TokenType::Assign)) { // means this is a custom assignment
            if (!check(TokenType::i32)) { // custom value
                reportParserError("In enum body, expected fields of syntax \"NAME,\" or \"NAME = INT_LITERAL,\". Could not find int literal.");
            }
            fieldValue = static_cast<int>(std::stoll(advance().value));
            values.push_back(i32Literal(fieldValue));

            fields.emplace(fieldName, i32Literal(fieldValue));

            if (match(TokenType::Comma)) {
                continue; // process next field
            } else if (match(TokenType::RightCurly)) {
                break; // end of processing fields
            } else {
                reportParserError("At end of field decleration with a custom value in enum, expected either a comma or a closing curly bracket. Found unknown tokens.");
            }
        } else { // means this is automatic assignment, token cursor hovering over the token following field name token
            fieldValue = static_cast<int>(i);
            values.push_back(i32Literal(fieldValue));
            
            fields.emplace(fieldName, i32Literal(fieldValue));

            i++; // only increment i if automatic assignment was used

            if (match(TokenType::Comma)) {
                continue; // process next field
            } else if (match(TokenType::RightCurly)) {
                break; // end of processing fields
            } else {
                reportParserError("At end of field decleration with a custom value in enum, expected either a comma or a closing curly bracket. Found unknown tokens.");
            }
        }
       
    }
    // add the details to the parser  enum map

    enums.emplace(enumName, fields);

    return std::make_unique<EnumStatement>(enumName, names, values);

}


// This function is the master-current function for the three types of loops that all use the loop keyword
// This function determines which type of loop it is and then returns that loop AST node
// Three valid syntaxes:
// loop { body }
// loop |identifier| { body }
// loop |identifier|, |expression| times { body }
std::unique_ptr<Statement> Parser::parseAnyLoopStatement() {
    advance(); // consume the Loop token

    if (match(TokenType::LeftCurly)) { // means this is an UnCondLoop
        auto body = helper_FindClosingCurly();
        return std::make_unique<UnCondLoopStatement>(std::move(body));
    }

    std::string name;
    if (check(TokenType::Identifier)) {

        name = currentToken().value;
        advance();

        if (match(TokenType::Comma)) { // specified loop
            auto expression = parseAddition(); // Parse the expression

            if (!match(TokenType::Times)) {
                reportParserError("Expected times keyword following expression in a specified loop statement");
            }

            if (!match(TokenType::LeftCurly)) {
                reportParserError("Expected a opening curly bracket before body statement for specified loop statement");
            }

            auto body = helper_FindClosingCurly();

            return std::make_unique<SpecifiedLoopStatement>(std::move(body), std::move(name), std::move(expression));

        } else if (match(TokenType::LeftCurly)) { // iterative loop
            auto body = helper_FindClosingCurly();
            return std::make_unique<IterativeLoopStatement>(std::move(body), std::move(name));
        } else {
            reportParserError("Unknown syntax for a Loop statement, expected a comma or opening curly bracket after identifier in Loop statement");
        }
    } else {
        reportParserError("Unknown syntax for a Loop statement, expected an identifier or opening curly bracket after Loop keyword");
    }
}

// Expects the cursor to be AT THE NEXT TOKEN AFTER an opening curly bracket
// Calls parseStatement on all statements found
std::vector<std::unique_ptr<Statement>> Parser::helper_FindClosingCurly() {
    // find closing curly bracket
    std::vector<std::unique_ptr<Statement>> body;
    int nested = 1;
    while (true) {
        if (position >= tokens.size()) {
            reportParserError("Expected '}' after body for a control flow or open statement.");
        }
        if (check(TokenType::LeftCurly)) {
            nested++;
        }
        if (check(TokenType::RightCurly)) {
            nested--;
            if (nested == 0) {
                break;
            }
        }
        body.push_back(parseStatement());
    }
    advance(); // consume the closing curly bracket
    return body;
}

std::unique_ptr<Statement> Parser::parseFunctionDef() { // correct syntax: def Identifier(TypeRef Identifier, TypeRef Identifier) -> TypeRef;

    advance(); // Consume 'def'.

    // match() checks for the token and consumes it. Check() only checks.
    if (!check(TokenType::Identifier)) {
        reportParserError("Expected an identifier after 'def'.");
    }

    Token functionName = advance();
    Token functionType;

    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after identifier in function definition statement.");
    }

    std::vector<FunctionParameterType> paramTypes;
    std::vector<Token> paramNames;

    bool inParams = true;

    while (inParams) { // loop over the params, populating the types and names into the paramTypes and paramNames vectors
        if (match(TokenType::LeftSquare)) {
            if (!check(TokenType::TypeRef)) {
                reportParserError("Expected a type reference as the array element type in a function parameter.");
            }
            const std::string elementType = advance().value;

            if (!match(TokenType::X)) {
                reportParserError("Expected 'x' between the array element type and element count.");
            }

            if (!check(TokenType::i32)) {
                reportParserError("Expected an i32 element count in an array function parameter.");
            }
            const std::uint64_t arraySize =
                std::stoull(currentToken().value);
            advance();

            if (!match(TokenType::RightSquare)) {
                reportParserError("Expected ']' after an array function parameter type.");
            }

            paramTypes.push_back(FunctionParameterType{
                FunctionParameterKind::Array,
                "array",
                elementType,
                arraySize
            });
        } else if (check(TokenType::TypeRef)) {
            const std::string type = advance().value;

            if (type == "array") {
                reportParserError("Array parameters must use [typeRef x i32] syntax.");
            }

            if (type == "ptr") {
                if (!match(TokenType::Less)) {
                    reportParserError("Expected Ptr<TypeRef> syntax in a function parameter.");
                }
                if (!check(TokenType::TypeRef)) {
                    reportParserError("Expected a type reference after 'ptr<' in a function parameter.");
                }
                const std::string targetType = advance().value;

                if (!match(TokenType::Greater)) {
                    reportParserError("Expected Ptr<TypeRef> syntax in a function parameter.");
                }

                paramTypes.push_back(FunctionParameterType{
                    FunctionParameterKind::Pointer,
                    type,
                    targetType,
                    0
                });
            } else {
                paramTypes.push_back(FunctionParameterType{
                    FunctionParameterKind::Scalar,
                    type,
                    "",
                    0
                });
            }
        } else {
            inParams = false;
        }

        if (!inParams) {
            continue;
        }

        if (!check(TokenType::Identifier)) {
            reportParserError("Expected an identifier after a function parameter type.");
        }
        paramNames.push_back(currentToken());
        advance();

        if (!match(TokenType::Comma)) {
            inParams = false;
        }
    }

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected '(' after identifier in function definition statement.");
    }

    if (!match(TokenType::Arrow)) {
        reportParserError("Expected arrow operator specifying return type in function definition statement.");
    }

    if (check(TokenType::TypeRef)) {
        functionType = currentToken();
        advance();
    } else {
        reportParserError("Expected type reference after arrow operator in function definition.");
    }

    if (!match(TokenType::LeftCurly)) {
        reportParserError("Expected '{' after function definition statement.");
    }

    // find closing curly bracket
    std::vector<std::unique_ptr<Statement>> body;
    int nested = 1;
    while (true) {
        if (position >= tokens.size()) {
            reportParserError("Expected '}' after function body.");
        }
        if (check(TokenType::LeftCurly)) {
            nested++;
        }
        if (check(TokenType::RightCurly)) {
            nested--;
            if (nested == 0) {
                break;
            }
        }
        body.push_back(parseStatement());
    }
    advance(); // Consume the function's closing brace.

    return std::make_unique<FunctionDecStatement>(
        std::move(functionName.value),
        std::move(paramNames),
        std::move(paramTypes),
        std::move(functionType.value),
        std::move(body)
    );
}

std::unique_ptr<Statement> Parser::parseReturnStatement() {
    advance(); // consume the return
    
    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'return'.");
    }

    auto expression = parseAddition(); // Parse the expression to be returned.

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after return statement.");
    }

    if (!match(TokenType::Semicolon)) {
        reportParserError("Expected ';' after return statement.");
    }

    return std::make_unique<ReturnStatement>(std::move(expression));
}

std::unique_ptr<Statement> Parser::parseExitStatement() { // correct syntax: exit(expression)

    advance(); // Consume 'exit'.

    if (!match(TokenType::LeftParen)) {
        reportParserError("Expected '(' after 'exit'.");
    }

    auto expression = parseAddition(); // Parse the expression to be exited.

    if (!match(TokenType::RightParen)) {
        reportParserError("Expected ')' after exit statement.");
    }

    if (!match(TokenType::Semicolon)) {
        reportParserError("Expected ';' after exit statement.");
    }

    return std::make_unique<ExitStatement>(
        std::move(expression)
    );
}

std::unique_ptr<Statement> Parser::parseNopStatement() { // correct syntax: nop;
    advance(); // Consume 'nop'.
    if (!(match(TokenType::Semicolon))) {
        reportParserError("Expected semicolon following nop statement");
    }
    return std::make_unique<NopStatement>(); 
}

std::unique_ptr<Statement> Parser::parseBreakStatement() { // correct syntax: break;
    advance(); // Consume 'break'.
    if (!(match(TokenType::Semicolon))) {
        reportParserError("Expected semicolon following break statement");
    }

    return std::make_unique<BreakStatement>(); 
}

std::unique_ptr<Statement> Parser::parseNextStatement() { // correct syntax: next;
    advance(); // Consume 'next'.
    if (!(match(TokenType::Semicolon))) {
        reportParserError("Expected semicolon following next statement");
    }

    return std::make_unique<NextStatement>(); 
}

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

// ---------------- PROGRAM PARSING ----------------

// Parses statements until the token stream is exhausted.
std::unique_ptr<Program> Parser::parse() {

    auto program = std::make_unique<Program>();

    while (position < tokens.size()) {
        program->statements.push_back(parseStatement());
    }

    return program;
}
