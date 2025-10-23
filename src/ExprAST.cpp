#include"ExprAST.h"

NumberExprAST::NumberExprAST(double value):m_value(value){}

double NumberExprAST::evaluate() const {
    return m_value;
    }


BinaryExprAST::BinaryExprAST(char op,std::unique_ptr<ExprAST> left,std::unique_ptr<ExprAST> right)
    :m_op(op),m_left(std::move(left)),m_right(std::move(right)){}


double BinaryExprAST::evaluate() const{
    double left_val =m_left->evaluate();
    double right_val = m_right->evaluate();

    switch(m_op){
        case'+':return left_val + right_val;
        case'-':return left_val - right_val;
        case'*':return left_val * right_val;
        case'/':
            if(right_val==0)
            {
            throw std::runtime_error("error!");
            }
            return left_val / right_val;
        default:
            throw std::runtime_error("error!");

    }
}
    
