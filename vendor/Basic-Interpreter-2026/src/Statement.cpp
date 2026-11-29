#include "Statement.hpp"

#include <cctype>
#include <iostream>
#include <limits>
#include <sstream>
#include <utility>

#include "Program.hpp"
#include "VarState.hpp"
#include "utils/Error.hpp"

Statement::Statement(std::string source) : source_(std::move(source)) {}

const std::string& Statement::text() const noexcept { return source_; }

LetStatement::LetStatement(std::string source, std::string varName,
                           Expression* expr)
    : Statement(std::move(source)),
      varName_(std::move(varName)),
      expr_(expr) {}

LetStatement::~LetStatement() { delete expr_; }

void LetStatement::execute(VarState& state, Program&) const {
  int val = expr_->evaluate(state);
  state.setValue(varName_, val);
}

PrintStatement::PrintStatement(std::string source, Expression* expr)
    : Statement(std::move(source)), expr_(expr) {}

PrintStatement::~PrintStatement() { delete expr_; }

void PrintStatement::execute(VarState& state, Program&) const {
  int val = expr_->evaluate(state);
  std::cout << val << "\n";
}

InputStatement::InputStatement(std::string source, std::string varName)
    : Statement(std::move(source)), varName_(std::move(varName)) {}

void InputStatement::execute(VarState& state, Program&) const {
  while (true) {
    std::cout << " ? ";
    std::cout.flush();

    std::string inputLine;
    if (!std::getline(std::cin, inputLine)) {
      return;
    }

    size_t start = 0;
    while (start < inputLine.size() &&
           std::isspace(static_cast<unsigned char>(inputLine[start]))) {
      ++start;
    }
    size_t end = inputLine.size();
    while (end > start &&
           std::isspace(static_cast<unsigned char>(inputLine[end - 1]))) {
      --end;
    }

    if (start >= end) {
      std::cout << "INVALID NUMBER\n";
      continue;
    }

    std::string trimmed = inputLine.substr(start, end - start);

    size_t idx = 0;
    if (trimmed[0] == '+' || trimmed[0] == '-') {
      idx = 1;
    }
    if (idx >= trimmed.size()) {
      std::cout << "INVALID NUMBER\n";
      continue;
    }
    bool allDigits = true;
    for (size_t i = idx; i < trimmed.size(); ++i) {
      if (!std::isdigit(static_cast<unsigned char>(trimmed[i]))) {
        allDigits = false;
        break;
      }
    }
    if (!allDigits) {
      std::cout << "INVALID NUMBER\n";
      continue;
    }

    try {
      size_t pos = 0;
      int val = std::stoi(trimmed, &pos);
      if (pos != trimmed.size()) {
        std::cout << "INVALID NUMBER\n";
        continue;
      }
      state.setValue(varName_, val);
      return;
    } catch (...) {
      std::cout << "INVALID NUMBER\n";
    }
  }
}

GotoStatement::GotoStatement(std::string source, int targetLine)
    : Statement(std::move(source)), targetLine_(targetLine) {}

void GotoStatement::execute(VarState&, Program& program) const {
  program.changePC(targetLine_);
}

IfStatement::IfStatement(std::string source, Expression* left, char op,
                         Expression* right, int targetLine)
    : Statement(std::move(source)),
      left_(left),
      op_(op),
      right_(right),
      targetLine_(targetLine) {}

IfStatement::~IfStatement() {
  delete left_;
  delete right_;
}

void IfStatement::execute(VarState& state, Program& program) const {
  int lhs = left_->evaluate(state);
  int rhs = right_->evaluate(state);

  bool conditionMet = false;
  switch (op_) {
    case '=':
      conditionMet = (lhs == rhs);
      break;
    case '<':
      conditionMet = (lhs < rhs);
      break;
    case '>':
      conditionMet = (lhs > rhs);
      break;
    default:
      throw BasicError("SYNTAX ERROR");
  }

  if (conditionMet) {
    program.changePC(targetLine_);
  }
}

RemStatement::RemStatement(std::string source, std::string comment)
    : Statement(std::move(source)), comment_(std::move(comment)) {}

void RemStatement::execute(VarState&, Program&) const {}

EndStatement::EndStatement(std::string source) : Statement(std::move(source)) {}

void EndStatement::execute(VarState&, Program& program) const {
  program.programEnd();
}