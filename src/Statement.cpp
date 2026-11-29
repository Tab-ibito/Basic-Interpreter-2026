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

LetStatement::LetStatement(std::string source, std::string varName, Expression* expr) : Statement(source) {
    this->source_ = source;
    this->varName_ = varName;
    this->expr_ = expr;
}

LetStatement::~LetStatement() {
    delete this->expr_;
}

void LetStatement::execute(VarState& state, Program& program) const {
    state.setValue({varName_}, expr_->evaluate(state));
    program.setPC();
};

PrintStatement::PrintStatement(std::string source, Expression* expr) : Statement(source) {
    this->source_ = source;
    this->expr_ = expr;
}

void PrintStatement::execute(VarState& state, Program& program) const {
    std::cout << expr_->evaluate(state) << std::endl;
    program.setPC();
};

PrintStatement::~PrintStatement() {
    delete this->expr_;
}

InputStatement::InputStatement(std::string source, std::string varName) : Statement(source) {
    this->source_ = source;
    this->varName_ = varName;
}

void InputStatement::execute(VarState& state, Program& program) const {
    std::cout << " ? ";
    int val;
    std::cin >> val;
    state.setValue({varName_}, val);
    program.setPC();
};

GotoStatement::GotoStatement(std::string source, int targetLine) : Statement(source) {
    this->source_ = source;
    this->targetLine_ = targetLine;
}

void GotoStatement::execute(VarState& state, Program& program) const {
    program.setPC(targetLine_);
}

IfStatement::IfStatement(std::string source, Expression* leftExpr, char op, Expression* rightExpr, int targetLine) : Statement(source) {
    this->source_ = source;
    this->leftExpr_ = leftExpr;
    this->op_ = op;
    this->rightExpr_ = rightExpr;
    this->targetLine_ = targetLine;
}

void IfStatement::execute(VarState& state, Program& program) const {
    bool f;
    int lhs = leftExpr_->evaluate(state);
    int rhs = rightExpr_->evaluate(state);
    if (op_ == '>') f = lhs > rhs;
    else if (op_ == '=') f = lhs == rhs;
    else if (op_ == '<') f = lhs < rhs;
    if (f) program.setPC(targetLine_);
    else program.setPC();
}

IfStatement::~IfStatement() {
    delete this->leftExpr_;
    delete this->rightExpr_;
}

RemStatement::RemStatement(std::string source) : Statement(source) {
    this->source_ = source;
}

void RemStatement::execute(VarState& state, Program& program) const {
    program.setPC();
}

EndStatement::EndStatement(std::string source) : Statement(source) {
    this->source_ = source;
}

void EndStatement::execute(VarState& state, Program& program) const {
    program.setPC(-1);
}