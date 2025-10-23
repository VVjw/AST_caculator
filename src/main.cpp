#include <iostream>
#include <string>
#include <fstream>    // 包含文件流库
#include "Parser.h"  
#include "ExprAST.h" 

// main 函数现在接收命令行参数
int main(int argc, char* argv[]) {
    
    // 检查用户是否提供了文件名
    if (argc < 2) {
        std::cerr << "使用方法: " << argv[0] << " <文件名>" << std::endl;
        return 1;
    }

    std::string filename = argv[1];
    std::ifstream file_stream(filename); // 打开文件
    if (!file_stream.is_open()) {
        std::cerr << "错误: 无法打开文件 " << filename << std::endl;
        return 1;
    }

    std::string line;    // (新) 用来存储"每一行"的内容
    int line_number = 0; // (新) 行号计数器，方便报错

    std::cout << "--- 开始解析文件: " << filename << " ---" << std::endl;

    // (新) 核心修改：使用 while 循环逐行读取文件
    while (std::getline(file_stream, line)) {
        line_number++; // 行号+1

        // (新) 跳过空行，或者以 '#' 开头的注释行
        if (line.empty() || line[0] == '#') {
            continue;
        }

        // (新) 把 try-catch 块移到循环"内部"
        // 这样，一行解析失败，程序只会报错并继续解析下一行
        try {
            // 1. (新) 为 "这一行" 创建一个新的 Parser
            Parser parser(line);
            std::unique_ptr<ExprAST> ast = parser.parse();

            // 2. 求值
            double result = ast->evaluate();
            
            // (新) 打印更详细的结果
            std::cout << "[第 " << line_number << " 行]: " << line << " = " << result << std::endl;

        } catch (const std::exception& e) {
            // (新) 报错并指出是哪一行出错了
            std::cerr << "[第 " << line_number << " 行] 发生错误: " << e.what() 
                      << " (在表达式: '" << line << "')" << std::endl;
        }
    } // 循环结束，读取下一行

    std::cout << "--- 文件解析完毕 ---" << std::endl;
    return 0;
}