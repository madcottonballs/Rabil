#include "Lexer.hpp"
#include "preprocessor.hpp"
#include <vector>
#include <string>
#include <filesystem>
#include <iostream>
#include <fstream>
#include <iterator>
#include <stdexcept>


[[noreturn]] void ppError(const char* message);
void ppWarning(std::string message);
std::string readFile(const std::string& path);


// pre-processing error
[[noreturn]] void ppError(const char* message) { 
    std::cerr << "Rabil compilation Pre-Processing Error: " << message << '\n';
    std::exit(EXIT_FAILURE);
}

void ppWarning(std::string message) { 
    std::cerr << "Rabil compilation Pre-Processing *warning*: " << message << '\n';
}

// helper function for pre-processer to resolve insert statements.
// Takes a path to the local file relative to the working directory
// returns the file contents as a std::string
// also checks if the file exists and errors if it doesn't
std::string PP::readFile(const std::string& path) {
    if (!std::filesystem::exists(path)) {
        throw std::runtime_error("File does not exist: " + path);
    }

    std::ifstream file(path, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Could not open file: " + path);
    }

    return std::string(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );
}

// pre-processing stage that will eventually be re-configured to be in a seperate file. For now, it's a god-function that has
// several distinct stages, including resolving insert's, macro's (in the future), and stripping single-line and multi-line comments
std::string PP::preProcessing(std::string& source, std::vector<std::filesystem::path>& namesOfInsertees) {
// ======================================= strips the source file of comments ======================================= 
    size_t position = 0;
    bool inComment = false;
    std::string strippedSource;

    while (position < source.length()) {
        if (inComment) {
            if (source[position] == '*' &&
                position + 1 < source.length() &&
                source[position + 1] == '/') {
                inComment = false;
                position += 2; // Consume both '*' and '/'.
                strippedSource.push_back(' ');
                continue;
            }
            if (source[position] == '\n') {
                strippedSource.push_back('\n');
            }
        } else if (source[position] == '/' &&
                   position + 1 < source.length() &&
                   source[position + 1] == '*') {
            inComment = true;
            position += 2; // Consume both '/' and '*'.
            strippedSource.push_back(' ');
            continue;
        } else if (source[position] == '/' &&
                   position + 1 < source.length() &&
                   source[position + 1] == '/') {
            // Skip to the newline; the next loop iteration will preserve it.
            strippedSource.push_back(' ');
            position += 2; // Consume both '/' characters.
            while (position < source.length() && source[position] != '\n') {
                position++;
            }
            continue;
        } else {
            strippedSource.push_back(source[position]);
        }
        position++;
    }
// ======================================= Resolve #insert's ======================================= 
    // strippedSource is the sourceFile from here on in this function

    position = 0;
    std::string insertText = "#insert";
    std::size_t index = strippedSource.find(insertText); // index is the var containing the index of the first instance of insertText
    std::size_t startOfStatement;
    std::string pathName;
    std::string inserteeFile;
    std::size_t statementLength;
    
    while (index != std::string::npos) { // loop runs until we cannot find the substring
        pathName = std::string();
        startOfStatement = index; // we have to save the starting loc of the statement because index is incremented in the inner loop

        index += insertText.length(); // we skip past the insertText
        index++; // we skip past the space
        if (strippedSource[index] != '\"') {
            ppError("#insert statement expected a string argument");
        }
        index++; // move past the opening double qoute

        // tokenize the pathName
        while (strippedSource[index] != '\"') { // runs index from the start of the path name all the way until the end of the qoute
            pathName += strippedSource[index];
            index++;
        }
        // coming out of the loop, we know the strippedSource[index] == '\"'
        index++; // advancing past the closing qoute
        if (strippedSource[index] != ';') {
            ppError("#insert statement expected to end with a semi-colon following string pathName");
        }
        // done tokenizing the statement, time to process it
        statementLength = index - startOfStatement + 1;


        inserteeFile = readFile(pathName);  // checks if the file exists and if it does it reads the contents in
        
        std::filesystem::path pathNameAsPathTy = pathName;
        bool pathAlreadyInserted = std::find(namesOfInsertees.begin(), namesOfInsertees.end(), pathNameAsPathTy) != namesOfInsertees.end();
        if (pathAlreadyInserted) {
            // skip over reading the file in, pre-processing it, and then replacing it in the main file
            // we use a label here because we still want the index to be reassigned and the insert statement erased to prevent running into it again
            inserteeFile = std::string(); // empty
            ppWarning("Path \"" + pathName + "\" has already been inserted or is the main file itself. We did not include it to prevent circular or dual inserts.");
            goto end; 
        }
        namesOfInsertees.push_back(pathNameAsPathTy);
        
        inserteeFile = preProcessing(inserteeFile, namesOfInsertees); // do pre-processing on the insertee file as well
        
        end:
        strippedSource.replace(startOfStatement, statementLength, inserteeFile); // deletes the insert statement and replaces it with the new file (unless the file is already in the main file, then we replace it with nothing)
        // this has to be checked at the end because all the code above requires index to be valid,
        // and it is valid until it is potentially reassigned to be invalid at this line
        index = strippedSource.find(insertText); // returns npos if the substring isnt found
    }

// ======================================= Resolve #const's =======================================
// UNFINISHED

    std::string constText = "#const";
    index = strippedSource.find(constText); // index is the var containing the index of the first instance of insertText

    //std::cerr << "============================== NEW FILE =========================" << strippedSource << '\n'; // debug that prints the output of the pre processing stage
    return strippedSource;

}
