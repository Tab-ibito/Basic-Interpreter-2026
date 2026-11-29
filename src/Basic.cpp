#include <iostream>
#include <memory>
#include <string>

#include "Lexer.hpp"
#include "Parser.hpp"
#include "Program.hpp"
#include "Token.hpp"
#include "utils/Error.hpp"

int main() {
    Lexer lexer;
    Parser parser;
    Program program;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            continue;
        }
        try {
            // TODO: The main function.
            TokenStream tokens = lexer.tokenize(line);
            if (tokens.empty()) {
                // 排除空行
                throw BasicError("SYNTAX ERROR");
            }
            if (tokens.peek()->type == TokenType::QUIT) {
                program.programEnd();
                break;
            } else if (tokens.peek()->type == TokenType::LIST) {
                program.list();
            } else if (tokens.peek()->type == TokenType::CLEAR) {
                program.clear();
            } else if (tokens.peek()->type == TokenType::RUN) {
                program.run();
            } else {
                TokenType firstType = tokens.peek()->type;
                ParsedLine parsed = parser.parseLine(tokens, line);
                if (!parsed.getLine().has_value()) {
                    // 没有得到行号，直接执行
                    if (firstType == TokenType::LET || firstType == TokenType::PRINT || firstType == TokenType::INPUT)
                        program.execute(parsed.getStatement());
                    else throw BasicError("SYNTAX ERROR");
                } else {
                    Statement* stmt = parsed.fetchStatement();
                    int line = *(parsed.getLine());
                    if (line <= 0) throw BasicError("LINE NUMBER ERROR");
                    if (stmt == nullptr) {
                        // 只有行号，删除
                        program.removeStmt(line);
                    } else {
                        // 正常加入
                        program.addStmt(line, stmt);
                    }
                }
            }
        } catch (const BasicError& e) {
            std::cout << e.message() << "\n";
        }
    }
    return 0;
}