#pragma once

#include <memory>
#include <string>

#include "Expression.hpp"

class Program;
class VarState;

class Statement {
  public:
    explicit Statement(std::string source);
    virtual ~Statement() = default;

    virtual void execute(VarState& state, Program& program) const = 0;

    const std::string& text() const noexcept;

  private:
    std::string source_;
};

// TODO: Other statement types derived from Statement, e.g., GOTOStatement,
// LetStatement, etc.

class LetStatement : public Statement {
  public:
    explicit LetStatement(std::string source, std::string varName, Expression* expr);
    ~LetStatement() = default;

    void execute(VarState& state, Program& program) const override;

    const std::string& text() const noexcept;

  private:
    std::string source_;
    std::string varName_;
    Expression* expr_;
};

class PrintStatement : public Statement {
  public:
    explicit PrintStatement(std::string source, Expression* expr);
    ~PrintStatement() = default;

    void execute(VarState& state, Program& program) const override;

    const std::string& text() const noexcept;

  private:
    std::string source_;
    Expression* expr_;
};

class InputStatement : public Statement {
  public:
    explicit InputStatement(std::string source, std::string varName);
    ~InputStatement() = default;

    void execute(VarState& state, Program& program) const override;

    const std::string& text() const noexcept;

  private:
    std::string source_;
    std::string varName_;
};

class GotoStatement : public Statement {
  public:
    explicit GotoStatement(std::string source, int targetLine);
    ~GotoStatement() = default;

    void execute(VarState& state, Program& program) const override;

    const std::string& text() const noexcept;

  private:
    std::string source_;
    int targetLine_;
};

class IfStatement : public Statement {
  public:
    explicit IfStatement(std::string source, Expression* leftExpr, char op, Expression* rightExpr, int targetLine);
    ~IfStatement() = default;

    void execute(VarState& state, Program& program) const override;

    const std::string& text() const noexcept;

  private:
    std::string source_;
    Expression* leftExpr_;
    char op_;
    Expression* rightExpr_;
    int targetLine_;
};

class RemStatement : public Statement {
  public:
    explicit RemStatement(std::string source);
    ~RemStatement() = default;

    void execute(VarState& state, Program& program) const override;

    const std::string& text() const noexcept;

  private:
    std::string source_;
};

class EndStatement : public Statement {
    public:
      explicit EndStatement(std::string source);
      ~EndStatement() = default;
  
      void execute(VarState& state, Program& program) const override;
  
      const std::string& text() const noexcept;
  
    private:
      std::string source_;
  };