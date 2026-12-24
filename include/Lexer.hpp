#pragma once

#include <string>
#include <vector>
#include <filesystem>
#include "Token.hpp"

class Lexer {
public:
    Lexer() = default;

    std::vector<Token> tokenize(std::string source, std::string sourceFileName);
    std::vector<Token> closePreviousToken(std::vector<Token> tokens, std::string tokenBeingBuilt);
    std::string preProcessing(std::string& source, std::vector<std::filesystem::path>& namesOfInsertees);
};