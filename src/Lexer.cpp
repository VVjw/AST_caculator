#include"Lexer.h"
#include<cctype>
#include<stdexcept>

Lexer::Lexer(const std::string& text):m_text(text){}

Token Lexer::getNextToken(){
    while(m_pos<m_text.length()&&isspace(m_text[m_pos])){
        m_pos++;
    }//跳过所有空白符号

    //检查是否为到末尾
    if(m_pos>=m_text.length()){
        return {TokenType::TOKEN_EOF};
    }

    char currentChar = m_text[m_pos];

    //检查是否为数字,数字或者小数点
    if(isdigit(currentChar)||currentChar=='.'){
        std::string num_str;//把所有数字和小数点打包
        while (m_pos < m_text.length() && (isdigit(m_text[m_pos]) || m_text[m_pos] == '.')) {
            num_str += m_text[m_pos++];
        }
        return {TokenType::TOKEN_NUMBER,std::stod(num_str)};
    }

    if(currentChar=='+'||currentChar=='-'||currentChar=='*'||currentChar=='/'){
        m_pos++;
        return{TokenType::TOKEN_OP,0.0,currentChar};
    }
    //检查左右括号
    if(currentChar=='('){
        m_pos++;
        return {TokenType::TOKEN_LPAREN};

    }
    if(currentChar==')'){
        m_pos++;
        return {TokenType::TOKEN_RPAREN};

    }

    throw std::runtime_error(std::string ("错误：非法的字符 '") + currentChar + "'");

    

}

    