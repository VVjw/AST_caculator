#include"Parser.h"
#include<stdexcept>

Parser::Parser(const std::string& text):
        m_lexer(text),m_currentToken(m_lexer.getNextToken()){}

    //消费当前token，并从lexer获取下一个
void Parser::eat(TokenType expectedType){
    if(m_currentToken.type==expectedType){
    m_currentToken=m_lexer.getNextToken();
    }else{
    throw std::runtime_error("语法错误");
    }

}
    //解析factor
std::unique_ptr<ExprAST> Parser::parseFactor() {
    if (m_currentToken.type == TokenType::TOKEN_NUMBER) {
        double value = m_currentToken.value;
        eat(TokenType::TOKEN_NUMBER);
        return std::make_unique<NumberExprAST>(value);
    } else if (m_currentToken.type == TokenType::TOKEN_LPAREN) {
        eat(TokenType::TOKEN_LPAREN);
        auto node = parseExpression();
        eat(TokenType::TOKEN_RPAREN);
        return node;
    } else {
        throw std::runtime_error("错误：语法错误, 期望得到数字或 '('");
    }
}

std::unique_ptr<ExprAST> Parser::parseTerm(){
    //先解析左边的Factor
    auto node = parseFactor();
    while(m_currentToken.type==TokenType::TOKEN_OP&&(m_currentToken.op=='*'||m_currentToken.op=='/')){
        char op = m_currentToken.op;
        eat(TokenType::TOKEN_OP);
        //解析右边的factor
        auto right = parseTerm();
        node = std::make_unique<BinaryExprAST>(op,std::move(node),std::move(right));

    }
    return node;
}

std::unique_ptr<ExprAST> Parser::parseExpression(){
    auto node =parseTerm();
    while(m_currentToken.type==TokenType::TOKEN_OP&&(m_currentToken.op=='+'||m_currentToken.op=='-')){
        char op = m_currentToken.op;
        eat(TokenType::TOKEN_OP);
        auto right = parseTerm();
        node = std::make_unique<BinaryExprAST>(op,std::move(node),std::move(right));
    }
    return node;
}

std::unique_ptr<ExprAST> Parser::parse(){
    auto ast= parseExpression();
    if(m_currentToken.type !=TokenType::TOKEN_EOF){
        throw std::runtime_error("error!");
    }
    return ast;
}