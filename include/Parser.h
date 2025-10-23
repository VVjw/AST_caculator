#ifndef PARSER_H
#define PARSER_H

#include<string>
#include"Lexer.h"
#include"ExprAST.h"
#include<memory>

class Parser{
    Lexer m_lexer;
    Token m_currentToken;

    void eat(TokenType expectedType);
        std::unique_ptr<ExprAST> parseFactor();
        std::unique_ptr<ExprAST> parseTerm();
        std::unique_ptr<ExprAST> parseExpression();
    
    public:
    Parser(const std::string& text);
    std::unique_ptr<ExprAST> parse();
};


#endif