#pragma once

#include <memory>

#include "Recorder.hpp"
#include "VarState.hpp"

class Statement;

class Program {
  public:
    Program() = default;
    ~Program() = default;

    void addStmt(int line, Statement* stmt);
    void removeStmt(int line);

    void run();
    void list() const;
    void clear();

    void execute(Statement* stmt);

    int getPC() const noexcept;
    void changePC(int line);
    void programEnd();

    void setPC() noexcept;
    void setPC(int line) noexcept;

  private:
    Recorder recorder_;
    VarState vars_;
    int programCounter_ = 0;
    bool programEnd_ = false;

    void resetAfterRun() noexcept;
};
