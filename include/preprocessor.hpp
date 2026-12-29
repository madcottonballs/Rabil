#pragma once

#include <string>
#include <vector>
#include <filesystem>

class PP { // short for pre-processor
public:
    PP() = default;

    std::string readFile(const std::string& path);
    std::string preProcessing(std::string& source, std::vector<std::filesystem::path>& namesOfInsertees);    
};
