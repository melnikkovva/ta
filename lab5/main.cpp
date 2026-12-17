#include "Lexer.h"
#include <iostream>
#include <fstream>
#include <sstream>

std::string ReadFileToString(std::string filePath)
{
    std::ifstream inputFile(filePath);
    if (!inputFile.is_open())
    {
        return "";
    }
    std::stringstream buffer;
    buffer << inputFile.rdbuf();
    return buffer.str();
}

void PrintToken(Token token)
{
    std::cout << "Id токена: " << (int)token.type
              << " | Тип: " << GetTypeName(token.type)
              << " | Лексема: '" << token.lexeme << "'"
              << " | Id лексемы: " << token.lexemeId
              << " | Строка: " << token.lineNumber
              << " | Позиция: " << token.position << std::endl;
}

void AnalyzeCode(std::string code, std::string sourceName)
{
    std::cout << "Анализ файла: " << sourceName << std::endl;

    Lexer myLexer(code);
    myLexer.SetTrackSpaces(false);

    Token currentToken = myLexer.GetNextToken();
    while (currentToken.type != TokenEndOfFile)
    {
        PrintToken(currentToken);
        currentToken = myLexer.GetNextToken();
    }
}

int main(int argc, char* argv[])
{
    std::string fileName = "source.txt";

    if (argc > 1)
    {
        fileName = argv[1];
    }

    std::string sourceCode = ReadFileToString(fileName);

    if (sourceCode.empty())
    {
        std::cout << "Внимание: файл '" << fileName << "' не найден или пуст." << std::endl;
        std::cout << "Используется встроенный тестовый пример." << std::endl;
        std::cout << std::endl;

        sourceCode = "let x = 10; /* комментарий */\n";
        sourceCode += "const pi = 3.14e-2;\n";
        sourceCode += "function sum(a, b) { return a + b; }\n";
        sourceCode += "let bin = 0b1010; let hex = 0xFF;";
    }

    AnalyzeCode(sourceCode, fileName);

    return 0;
}