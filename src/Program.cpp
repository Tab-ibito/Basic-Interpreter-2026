#include "Program.hpp"
#include <iostream>

// TODO: Imply interfaces declared in the Program.hpp.

void Program::addStmt(int line, Statement* stmt) {
    recorder_.add(line, stmt);
}

void Program::removeStmt(int line) {
    recorder_.remove(line);
}

void Program::run() {
    programCounter_ = recorder_.startLine();
    // 空程序跳过
    if (programCounter_ == -1) return;
    int endLine = programCounter_;
    while (recorder_.nextLine(endLine) != -1) {
        endLine = recorder_.nextLine(endLine);
    }
    while (programCounter_ != -1 && programCounter_ <= endLine) {
        const Statement* stmt = recorder_.get(programCounter_);
        stmt->execute(vars_, *this);
        if (programCounter_ != -1 && !recorder_.hasLine(programCounter_)) {
            std::cout << "LINE NUMBER ERROR" << std::endl;
            return;
        }
    }
    resetAfterRun();
}

void Program::list() const {
    recorder_.printLines();
}

void Program::clear() {
    recorder_.clear();
    vars_.clear();
}

void Program::execute(Statement* stmt) {
    stmt->execute(vars_, *this);
}

int Program::getPC() const noexcept {
    return programCounter_;
}

void Program::changePC (int line) {
    programCounter_ = line;
}

void Program::programEnd() {
    programEnd_ = true;
    recorder_.clear();
    vars_.clear();
}

void Program::setPC() noexcept {
    programCounter_ = recorder_.nextLine(programCounter_);
}

void Program::setPC(int line) noexcept {
    programCounter_ = line;
}

void Program::resetAfterRun() noexcept {
    // vars_.clear();
}