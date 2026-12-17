#include "Lexer.h"
#include <fstream>
#include <sstream>

bool IsLetter(char ch)
{
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_';
}

bool IsDigit(char ch)
{
    return ch >= '0' && ch <= '9';
}

bool IsBinDigit(char ch)
{
    return ch == '0' || ch == '1';
}

bool IsOctDigit(char ch)
{
    return ch >= '0' && ch <= '7';
}

bool IsHexDigit(char ch)
{
    return IsDigit(ch) || (ch >= 'a' && ch <= 'f') || (ch >= 'A' && ch <= 'F');
}

std::string GetTypeName(TokenType type)
{
    switch (type)
    {
        case TokenIdentifier: return "Идентификатор";
        case TokenKeyword:    return "Ключевое слово";
        case TokenInteger:    return "Целое число";
        case TokenDecimal:    return "Десятичное число";
        case TokenFixedPoint: return "Число с фикс. точкой";
        case TokenFloatPoint: return "Число с плавающей точкой";
        case TokenBinary:     return "Двоичное число";
        case TokenOctal:      return "Восьмеричное число";
        case TokenHexadecimal:return "Шестнадцатеричное число";
        case TokenOperator:   return "Операция";
        case TokenSeparator:  return "Разделитель";
        case TokenSpace:      return "Пробел";
        case TokenError:      return "Ошибка";
        case TokenEndOfFile:  return "Конец файла";
    }
    return "Неизвестно";
}

char Lexer::GetCurrentChar()
{
    if (currentIndex < sourceText.length())
    {
        return sourceText[currentIndex];
    }
    return '\0';
}

char Lexer::PeekNextChar()
{
    if (currentIndex + 1 < sourceText.length())
    {
        return sourceText[currentIndex + 1];
    }
    return '\0';
}

void Lexer::MoveNext()
{
    if (currentIndex < sourceText.length())
    {
        if (sourceText[currentIndex] == '\n')
        {
            currentLine++;
            currentColumn = 1;
        }
        else
        {
            currentColumn++;
        }
        currentIndex++;
    }
}

int Lexer::GetLexemeId(std::string lexemeText)
{
    for (int i = 0; i < lexemeTable.size(); i++)
    {
        if (lexemeTable[i] == lexemeText)
        {
            return i;
        }
    }
    lexemeTable.push_back(lexemeText);
    return lexemeTable.size() - 1;
}

Token Lexer::MakeToken(TokenType type, std::string lexemeText, int startLine, int startPos)
{
    Token newToken;
    newToken.type = type;
    newToken.lexeme = lexemeText;
    newToken.lexemeId = GetLexemeId(lexemeText);
    newToken.lineNumber = startLine;
    newToken.position = startPos;
    return newToken;
}

void Lexer::SkipSpaces()
{
    while (GetCurrentChar() == ' ' || GetCurrentChar() == '\t' ||
           GetCurrentChar() == '\r' || GetCurrentChar() == '\n')
    {
        MoveNext();
    }
}

bool Lexer::SkipComments()
{
    bool skipped = false;
    while (GetCurrentChar() == '/' && PeekNextChar() == '*')
    {
        skipped = true;
        MoveNext();
        MoveNext();
        while (!(GetCurrentChar() == '*' && PeekNextChar() == '/') && GetCurrentChar() != '\0')
        {
            MoveNext();
        }
        if (GetCurrentChar() != '\0')
        {
            MoveNext();
            MoveNext();
        }
    }
    return skipped;
}

bool Lexer::IsKeyword(std::string word)
{
    std::vector<std::string> keywords;
    
    keywords.push_back("break");
    keywords.push_back("case");
    keywords.push_back("catch");
    keywords.push_back("continue");
    keywords.push_back("do");
    keywords.push_back("else");
    keywords.push_back("finally");
    keywords.push_back("for");
    keywords.push_back("if");
    keywords.push_back("return");
    keywords.push_back("switch");
    keywords.push_back("throw");
    keywords.push_back("try");
    keywords.push_back("while");

    keywords.push_back("enum");
    keywords.push_back("function");
    keywords.push_back("import");
    keywords.push_back("in");
    keywords.push_back("var");
    keywords.push_back("void");
    keywords.push_back("let");

    keywords.push_back("any");
    keywords.push_back("boolean");
    keywords.push_back("number");
    keywords.push_back("set");
    keywords.push_back("string");
    keywords.push_back("symbol");
    keywords.push_back("type");
    keywords.push_back("from");
    keywords.push_back("of");
    keywords.push_back("as");
    keywords.push_back("async");
    keywords.push_back("await");

    keywords.push_back("false");
    keywords.push_back("null");
    keywords.push_back("true");

    for (int i = 0; i < keywords.size(); i++)
    {
        if (keywords[i] == word)
        {
            return true;
        }
    }
    return false;
}

Token Lexer::ReadIdentifier()
{
    int startLine = currentLine;
    int startPos = currentColumn;
    std::string lexemeText = "";
    while (IsLetter(GetCurrentChar()) || IsDigit(GetCurrentChar()))
    {
        lexemeText += GetCurrentChar();
        MoveNext();
    }
    if (IsKeyword(lexemeText))
    {
        return MakeToken(TokenKeyword, lexemeText, startLine, startPos);
    }
    return MakeToken(TokenIdentifier, lexemeText, startLine, startPos);
}

Token Lexer::ReadDecimalNumber()
{
    int startLine = currentLine;
    int startPos = currentColumn;
    std::string lexemeText = "";
    bool hasDot = false;
    bool hasExp = false;

    while (IsDigit(GetCurrentChar()))
    {
        lexemeText += GetCurrentChar();
        MoveNext();
    }

    if (GetCurrentChar() == '.')
    {
        hasDot = true;
        lexemeText += GetCurrentChar();
        MoveNext();
        while (IsDigit(GetCurrentChar()))
        {
            lexemeText += GetCurrentChar();
            MoveNext();
        }
    }

    if (GetCurrentChar() == 'e' || GetCurrentChar() == 'E')
    {
        hasExp = true;
        lexemeText += GetCurrentChar();
        MoveNext();
        if (GetCurrentChar() == '+' || GetCurrentChar() == '-')
        {
            lexemeText += GetCurrentChar();
            MoveNext();
        }
        while (IsDigit(GetCurrentChar()))
        {
            lexemeText += GetCurrentChar();
            MoveNext();
        }
    }

    TokenType numberType = TokenInteger;
    if (hasExp)
    {
        numberType = TokenFloatPoint;
    }
    else if (hasDot)
    {
        numberType = TokenFixedPoint;
    }
    else
    {
        numberType = TokenDecimal;
    }
    return MakeToken(numberType, lexemeText, startLine, startPos);
}

Token Lexer::ReadNumber()
{
    int startLine = currentLine;
    int startPos = currentColumn;

    if (GetCurrentChar() == '0' && (PeekNextChar() == 'b' || PeekNextChar() == 'B'))
    {
        std::string lexemeText = "0b";
        MoveNext();
        MoveNext();
        while (IsBinDigit(GetCurrentChar()))
        {
            lexemeText += GetCurrentChar();
            MoveNext();
        }
        return MakeToken(TokenBinary, lexemeText, startLine, startPos);
    }

    if (GetCurrentChar() == '0' && (PeekNextChar() == 'o' || PeekNextChar() == 'O'))
    {
        std::string lexemeText = "0o";
        MoveNext();
        MoveNext();
        while (IsOctDigit(GetCurrentChar()))
        {
            lexemeText += GetCurrentChar();
            MoveNext();
        }
        return MakeToken(TokenOctal, lexemeText, startLine, startPos);
    }

    if (GetCurrentChar() == '0' && (PeekNextChar() == 'x' || PeekNextChar() == 'X'))
    {
        std::string lexemeText = "0x";
        MoveNext();
        MoveNext();
        while (IsHexDigit(GetCurrentChar()))
        {
            lexemeText += GetCurrentChar();
            MoveNext();
        }
        return MakeToken(TokenHexadecimal, lexemeText, startLine, startPos);
    }

    return ReadDecimalNumber();
}

Token Lexer::ReadSeparator()
{
    int startLine = currentLine;
    int startPos = currentColumn;
    char firstChar = GetCurrentChar();
    char secondChar = PeekNextChar();

    if ((firstChar == ':' && secondChar == ':') || (firstChar == '|' && secondChar == '|'))
    {
        std::string lexemeText(1, firstChar);
        lexemeText += secondChar;
        MoveNext();
        MoveNext();
        return MakeToken(TokenSeparator, lexemeText, startLine, startPos);
    }

    std::string separators = ",.:;(){}[]";
    if (separators.find(firstChar) != std::string::npos)
    {
        MoveNext();
        return MakeToken(TokenSeparator, std::string(1, firstChar), startLine, startPos);
    }

    std::string operators = "+-*/=";
    if (operators.find(firstChar) != std::string::npos)
    {
        MoveNext();
        return MakeToken(TokenOperator, std::string(1, firstChar), startLine, startPos);
    }

    MoveNext();
    return MakeToken(TokenError, std::string(1, firstChar), startLine, startPos);
}

Lexer::Lexer(std::string text)
{
    sourceText = text;
    currentIndex = 0;
    currentLine = 1;
    currentColumn = 1;
    trackSpaces = false;
}

void Lexer::SetTrackSpaces(bool value)
{
    trackSpaces = value;
}

Token Lexer::GetNextToken()
{
    if (trackSpaces && (GetCurrentChar() == ' ' || GetCurrentChar() == '\t'))
    {
        int startLine = currentLine;
        int startPos = currentColumn;
        std::string spaceText = "";
        while (GetCurrentChar() == ' ' || GetCurrentChar() == '\t')
        {
            spaceText += GetCurrentChar();
            MoveNext();
        }
        return MakeToken(TokenSpace, spaceText, startLine, startPos);
    }

    SkipSpaces();
    SkipComments();
    SkipSpaces();

    char currentChar = GetCurrentChar();

    if (currentChar == '\0')
    {
        return MakeToken(TokenEndOfFile, "EOF", currentLine, currentColumn);
    }

    if (IsLetter(currentChar))
    {
        return ReadIdentifier();
    }

    if (IsDigit(currentChar))
    {
        return ReadNumber();
    }

    return ReadSeparator();
}