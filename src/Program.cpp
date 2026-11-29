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
    while (programCounter_ != -1) {
        const Statement* stmt = recorder_.get(programCounter_);
        stmt->execute(vars_, *this);
        programCounter_ = recorder_.nextLine(programCounter_);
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

void Program::changePC(int line) {
    programCounter_ = line;
}

void Program::programEnd() {
    programEnd_ = true;
}

void Program::setPC() noexcept {
    programCounter_ = recorder_.nextLine(programCounter_);
}

void Program::setPC(int line) noexcept {
    programCounter_ = line;
}

void Program::resetAfterRun() noexcept {
    vars_.clear();
}