#pragma once

#include <regex>
#include <unordered_map>
#include <utility>

enum class TokenTypes {
  TP_OPERATOR,
  TP_NAME,
  TP_NUMBER,
  TP_KEYWORD,
  TP_NONE,
  TP_RESTRICTED,

  KEY_LET,
  KEY_PRINT,
  KEY_BEGIN,
  KEY_END,
  KEY_FOR,
  KEY_TO,
  KEY_NEXT,
  KEY_GOTO,
  KEY_GOSUB,
  KEY_RETURN,
  KEY_IF,
  KEY_THEN,
  KEY_DEF,
  KEY_READ,
  KEY_DATA,
  KEY_DIM,
  KEY_REM,
  KEY_LABEL,
  KEY_ELSE,

  OP_MUL,
  OP_DIV,
  OP_PLUS,
  OP_MINUS,
  OP_EQ,
  OP_HAT,
  OP_SEM,
  OP_COM,
  OP_PARENT_OPEN, // parenthesiss
  OP_PARENT_CLOSE,
  OP_LESS,
  OP_GREATER,
  OP_LESS_EQ,
  OP_GREATER_EQ,
  OP_NOT_EQ,
  OP_NEG, // unary minus (produced by the parser, not the lexer)

  WHITE_SPACE
};

inline const std::unordered_map<TokenTypes, int> parse_values = {
    {TokenTypes::TP_NUMBER, 0},  {TokenTypes::OP_HAT, 0},
    {TokenTypes::OP_NEG, 0},     {TokenTypes::OP_MUL, 1},
    {TokenTypes::OP_DIV, 1},     {TokenTypes::OP_PLUS, 2},
    {TokenTypes::OP_MINUS, 2},   {TokenTypes::OP_EQ, 3},
    {TokenTypes::OP_LESS, 3},    {TokenTypes::OP_GREATER, 3},
    {TokenTypes::OP_LESS_EQ, 3}, {TokenTypes::OP_GREATER_EQ, 3},
    {TokenTypes::OP_NOT_EQ, 3},  {TokenTypes::OP_PARENT_OPEN, 9},
    {TokenTypes::KEY_LET, 10},   {TokenTypes::KEY_PRINT, 10}};

/*
 *
 *inline const std::unordered_map<TokenTypes, int> parse_values = {
    // podstawowe typy
    {TokenTypes::TP_OPERATOR, 0},
    {TokenTypes::TP_NAME, 0},
    {TokenTypes::TP_NUMBER, 0},
    {TokenTypes::TP_KEYWORD, 0},
    {TokenTypes::TP_NONE, 0},

    // keywords
    {TokenTypes::KEY_LET, 3},
    {TokenTypes::KEY_PRINT, 3},
    {TokenTypes::KEY_BEGIN, 3},
    {TokenTypes::KEY_END, 3},
    {TokenTypes::KEY_FOR, 3},
    {TokenTypes::KEY_NEXT, 3},
    {TokenTypes::KEY_GOTO, 3},
    {TokenTypes::KEY_GOSUB, 3},
    {TokenTypes::KEY_RETURN, 3},
    {TokenTypes::KEY_IF, 3},
    {TokenTypes::KEY_THEN, 3},
    {TokenTypes::KEY_DEF, 3},
    {TokenTypes::KEY_READ, 3},
    {TokenTypes::KEY_DATA, 3},
    {TokenTypes::KEY_DIM, 3},
    {TokenTypes::KEY_REM, 3},

    // operatory
    {TokenTypes::OP_EQ, 0},
    {TokenTypes::OP_COM, 0},
    {TokenTypes::OP_SEM, 0},

    {TokenTypes::OP_PLUS, 1},
    {TokenTypes::OP_MINUS, 1},

    {TokenTypes::OP_MUL, 2},
    {TokenTypes::OP_DIV, 2},

    {TokenTypes::OP_HAT, 3},

    {TokenTypes::OP_PARENT_OPEN, 4},
    {TokenTypes::OP_PARENT_CLOSE, 4},

    {TokenTypes::WHITE_SPACE, 0},
};
 * */

inline const std::pair<TokenTypes, std::regex> TOKEN_SPEC[] = {
    {TokenTypes::KEY_LET, std::regex(R"(^\bLET\b)")},
    {TokenTypes::KEY_PRINT, std::regex(R"(^\bPRINT\b)")},
    {TokenTypes::KEY_BEGIN, std::regex(R"(^\bBEGIN\b)")},
    {TokenTypes::KEY_TO, std::regex(R"(^\bTO\b)")},
    {TokenTypes::KEY_END, std::regex(R"(^\bEND\b)")},
    {TokenTypes::KEY_FOR, std::regex(R"(^\bFOR\b)")},
    {TokenTypes::KEY_ELSE, std::regex(R"(^\bELSE\b)")},
    {TokenTypes::KEY_LABEL, std::regex(R"(^\bLABEL\b)")},
    {TokenTypes::KEY_NEXT, std::regex(R"(^\bNEXT\b)")},
    {TokenTypes::KEY_GOTO, std::regex(R"(^\bGOTO\b)")},
    {TokenTypes::KEY_GOSUB, std::regex(R"(^\bGOSUB\b)")},
    {TokenTypes::KEY_RETURN, std::regex(R"(^\bRETURN\b)")},
    {TokenTypes::KEY_IF, std::regex(R"(^\bIF\b)")},
    {TokenTypes::KEY_THEN, std::regex(R"(^\bTHEN\b)")},
    {TokenTypes::KEY_DEF, std::regex(R"(^\bDEF\b)")},
    {TokenTypes::KEY_READ, std::regex(R"(^\bREAD\b)")},
    {TokenTypes::KEY_DATA, std::regex(R"(^\bDATA\b)")},
    {TokenTypes::KEY_DIM, std::regex(R"(^\bDIM\b)")},
    {TokenTypes::KEY_REM, std::regex(R"(^\bREM\b)")},

    {TokenTypes::TP_NUMBER, std::regex(R"(^\d+(\.\d+)?)")},
    {TokenTypes::TP_NAME, std::regex(R"(^[A-Za-z_][A-Za-z0-9_]*)")},

    {TokenTypes::OP_LESS_EQ, std::regex(R"(^<=)")},
    {TokenTypes::OP_GREATER_EQ, std::regex(R"(^>=)")},
    {TokenTypes::OP_NOT_EQ, std::regex(R"(^<>)")},
    {TokenTypes::OP_LESS, std::regex(R"(^<)")},
    {TokenTypes::OP_GREATER, std::regex(R"(^>)")},
    {TokenTypes::OP_EQ, std::regex(R"(^=)")},
    {TokenTypes::OP_PLUS, std::regex(R"(^\+)")},
    {TokenTypes::OP_MINUS, std::regex(R"(^-)")},
    {TokenTypes::OP_MUL, std::regex(R"(^\*)")},
    {TokenTypes::OP_DIV, std::regex(R"(^/)")},
    {TokenTypes::OP_HAT, std::regex(R"(^\^)")},

    {TokenTypes::OP_SEM, std::regex(R"(^;)")},
    {TokenTypes::OP_COM, std::regex(R"(^,)")},
    {TokenTypes::OP_PARENT_OPEN, std::regex(R"(^\()")},
    {TokenTypes::OP_PARENT_CLOSE, std::regex(R"(^\))")},

    {TokenTypes::WHITE_SPACE, std::regex(R"(^\s+)")}};
