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
            if (tokens.peek()->type == TokenType::QUIT) {
                break;
            } else if (tokens.peek()->type == TokenType::LIST) {
                program.list();
            } else if (tokens.peek()->type == TokenType::CLEAR) {
                program.clear();
            } else if (tokens.peek()->type == TokenType::RUN) {
                program.run();
            }
            ParsedLine parsed = parser.parseLine(tokens, line);
            program.addStmt(*(parsed.getLine()), parsed.getStatement());
        } catch (const BasicError& e) {
            std::cout << e.message() << "\n";
        }
    }
    return 0;
}