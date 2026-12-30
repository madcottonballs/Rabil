
#pragma once

#include <vector>
#include <memory>
#include <cstddef>

#include "Token.hpp"
#include "AST.hpp"

class Parser {
private:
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
    EnumMap enums;
    std::vector<Token> tokens;
    std::size_t position = 0;

    // Token navigation
    const Token& currentToken() const;
    const Token& advance();
    bool match(TokenType type);
    bool check(TokenType type) const;

    [[noreturn]] void reportParserError(const char* message) const;

    // Expression parsing
    std::unique_ptr<Expression> parsePrimary();
    std::unique_ptr<Expression> parseFunctionCall(std::string functionName);
    std::unique_ptr<Expression> parseInputExpression();
    std::unique_ptr<Expression> parsePrintExpression();
    std::unique_ptr<Expression> parseTypeOfExpression();  
    std::unique_ptr<Expression> parseBooleanOpers();
    std::unique_ptr<Expression> parseArrowExpression(); 
    std::unique_ptr<Expression> parseUnary();
    std::unique_ptr<Expression> parseMultiplication();
    std::unique_ptr<Expression> parseAddition();
    std::unique_ptr<Expression> parseIndexedVariableExpression(std::string varName);
    std::unique_ptr<Expression> parseDerefExpression();
    std::unique_ptr<Expression> parseMallocExpression();
    std::unique_ptr<Expression> parseCATSExpression();
    std::unique_ptr<Expression> parseLengthExpression();
    std::unique_ptr<Expression> parseNewExpression();
    std::unique_ptr<Expression> parseGECExpression();
    std::unique_ptr<Expression> parseWriteExpression();    
    std::unique_ptr<Expression> parseReadExpression();
    std::unique_ptr<Expression> parseCmdExpression();    

    // Statement parsing
    std::unique_ptr<Statement> parseStatement();
    std::unique_ptr<Statement> parseVariableDeclaration();
    std::unique_ptr<Statement> parsePrintStatement();
    std::unique_ptr<Statement> parseExitStatement();
    std::unique_ptr<Statement> parseReassignStatement();
    std::unique_ptr<Statement> parseFunctionDef();
    std::unique_ptr<Statement> parseReturnStatement();
    std::unique_ptr<Statement> parseIfStatement();
    std::unique_ptr<Statement> parseNopStatement();
    std::unique_ptr<Statement> parseWhileStatement();
    std::unique_ptr<Statement> parseAnyLoopStatement();
    std::unique_ptr<Statement> parseCompoundStatement(std::string operation);
    std::unique_ptr<Statement> parseIndexedReassignStatement();
    std::unique_ptr<Statement> parseBreakStatement();
    std::unique_ptr<Statement> parseNextStatement();
    std::unique_ptr<Statement> parseNamespaceStatement();
    std::unique_ptr<Statement> parseEnumStatement();
    std::unique_ptr<Statement> parseOpenStatement();
    std::unique_ptr<Statement> parseStructDefStatement();        
    
    std::vector<std::unique_ptr<Statement>> helper_FindClosingCurly();

public:
    explicit Parser(std::vector<Token> tokens);
    std::unique_ptr<Program> parse();
};
