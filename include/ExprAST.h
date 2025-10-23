#ifndef EXPRAST_H
#define EXPRAST_H

#include<memory>
#include<stdexcept>

class ExprAST{

public:
    virtual ~ExprAST()=default;

    virtual double evaluate() const =0;


};

class NumberExprAST:public ExprAST{
    double m_value;
    public:
    NumberExprAST(double value);
    double evaluate() const override;
};

class BinaryExprAST:public ExprAST{
    char m_op;//存储操作符
    std::unique_ptr<ExprAST> m_left;//存储左右节点，main后释放
    std::unique_ptr<ExprAST> m_right;

    public:
    BinaryExprAST(char op,std::unique_ptr<ExprAST> left,std::unique_ptr<ExprAST> right);
    double evaluate() const override;


};
#endif