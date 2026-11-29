#include "Statement.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <utility>

#include "Program.hpp"
#include "VarState.hpp"
#include "utils/Error.hpp"

Statement::Statement(std::string source) : source_(std::move(source)) {}

const std::string& Statement::text() const noexcept { return source_; }

// TODO: Imply interfaces declared in the Statement.hpp.

void LetStatement::execute(VarState& state, Program& program) const {
    state.setValue({varName_}, expr_->evaluate(state));
    program.setPC();
};

void PrintStatement::execute(VarState& state, Program& program) const {
    std::cout << expr_->evaluate(state) << std::endl;
    program.setPC();
};

void InputStatement::execute(VarState& state, Program& program) const {
    std::cout << "?" << std::endl;
    int val;
    std::cin >> val;
    state.setValue({varName_}, val);
    program.setPC();
};

void GotoStatement::execute(VarState& state, Program& program) const {
    program.setPC(targetLine_);
}

void IfStatement::execute(VarState& state, Program& program) const {
    bool f;
    int lhs = leftExpr_->evaluate(state);
    int rhs = rightExpr_->evaluate(state);
    if (op == '>') f = lhs > rhs;
    else if (op == '=') f = lhs == rhs;
    else if (op == '<') f = lhs < rhs;
    if (f) program.setPC(targetLine_);
    else program.setPC();
}

void RemStatement::execute(VarState& state, Program& program) const {
    program.setPC();
}

void EndStatement::execute(VarState& state, Program& program) const {
    program.setPC(-1);
}