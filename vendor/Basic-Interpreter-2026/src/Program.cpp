// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"

#include <iostream>

#include "Statement.hpp"
#include "utils/Error.hpp"

Program::Program() : programCounter_(0), programEnd_(false) {}

void Program::addStmt(int line, Statement* stmt) {
  recorder_.add(line, stmt);
}

void Program::removeStmt(int line) {
  recorder_.remove(line);
}

void Program::run() {
  programEnd_ = false;
  programCounter_ = recorder_.nextLine(0);

  while (!programEnd_ && programCounter_ != -1) {
    const Statement* stmt = recorder_.get(programCounter_);
    if (!stmt) {
      throw BasicError("LINE NUMBER ERROR");
    }

    int currentPC = programCounter_;
    int nextPC = recorder_.nextLine(currentPC);

    stmt->execute(vars_, *this);

    if (programCounter_ == currentPC) {
      programCounter_ = nextPC;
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
  resetAfterRun();
}

void Program::execute(Statement* stmt) {
  if (stmt) {
    stmt->execute(vars_, *this);
  }
}

int Program::getPC() const noexcept {
  return programCounter_;
}

void Program::changePC(int line) {
  if (!recorder_.hasLine(line)) {
    throw BasicError("LINE NUMBER ERROR");
  }
  programCounter_ = line;
}

void Program::programEnd() {
  programEnd_ = true;
}

void Program::resetAfterRun() noexcept {
  programCounter_ = 0;
  programEnd_ = false;
}