#pragma once

#include <string>
#include <vector>

enum TokenType
{
    TokenIdentifier,
    TokenKeyword,
    TokenInteger,
    TokenDecimal,
    TokenFixedPoint,
    TokenFloatPoint,
    TokenBinary,
    TokenOctal,
    TokenHexadecimal,
    TokenOperator,
    TokenSeparator,
    TokenSpace,
    TokenError,
    TokenEndOfFile
};

struct Token
{
    TokenType type;
    std::string lexeme;
    int lexemeId;
    int lineNumber;
    int position;
};

bool IsLetter(char ch);
bool IsDigit(char ch);
bool IsBinDigit(char ch);
bool IsOctDigit(char ch);
bool IsHexDigit(char ch);
std::string GetTypeName(TokenType type);

class Lexer
{
private:
    std::string sourceText;
    int currentIndex;
    int currentLine;
    int currentColumn;
    bool trackSpaces;
    std::vector<std::string> lexemeTable;

    char GetCurrentChar();
    char PeekNextChar();
    void MoveNext();
    int GetLexemeId(std::string lexemeText);
    Token MakeToken(TokenType type, std::string lexemeText, int startLine, int startPos);
    void SkipSpaces();
    bool SkipComments();
    bool IsKeyword(std::string word);
    Token ReadIdentifier();
    Token ReadDecimalNumber();
    Token ReadNumber();
    Token ReadSeparator();

public:
    Lexer(std::string text);
    void SetTrackSpaces(bool value);
    Token GetNextToken();
};