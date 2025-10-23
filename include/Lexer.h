#ifndef LEXER_H
#define LEXER_H

#include<string>

//token 的类型
enum class TokenType{
    TOKEN_EOF,
    TOKEN_NUMBER,
    TOKEN_OP,
    TOKEN_LPAREN,
    TOKEN_RPAREN
};

struct Token{
    TokenType type;
    double value = 0.0;
    char op=0;
};

class Lexer{
    std::string m_text;
    size_t m_pos=0;  //当前在字符串的位置
public:
    Lexer(const std::string& text);
    Token getNextToken();
};

#endif