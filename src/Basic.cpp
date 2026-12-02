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
        continue;
      }
      const Token* firstToken = tokens.peek();
      if (firstToken && firstToken->type != TokenType::NUMBER) {
        if (firstToken->type == TokenType::RUN) {
          tokens.get();
          if (!tokens.empty()) throw BasicError("SYNTAX ERROR"); // RUN 后面有多余参数报语法错误
          program.run();
          continue;
        } else if (firstToken->type == TokenType::LIST) {
          tokens.get();
          if (!tokens.empty()) throw BasicError("SYNTAX ERROR");
          program.list();
          continue;
        } else if (firstToken->type == TokenType::CLEAR) {
          tokens.get();
          if (!tokens.empty()) throw BasicError("SYNTAX ERROR");
          program.clear();
          continue;
        } else if (firstToken->type == TokenType::QUIT) {
          tokens.get();
          if (!tokens.empty()) throw BasicError("SYNTAX ERROR");
          std::exit(0); 
        } else if (firstToken->type == TokenType::HELP) {
          tokens.get();
          if (!tokens.empty()) throw BasicError("SYNTAX ERROR");
          printHelp();
          continue;
        } else if (firstToken->type == TokenType::GOTO ||
                   firstToken->type == TokenType::IF) {
          throw BasicError("LINE NUMBER ERROR");
        } else if (firstToken->type == TokenType::REM ||
                   firstToken->type == TokenType::END) {
          
          continue;
        }
      }

      ParsedLine parsed = parser.parseLine(tokens, line);
      if (parsed.getLine().has_value()) {
        int lineNum = parsed.getLine().value();
        if (parsed.getStatement() == nullptr) {
          program.removeStmt(lineNum);
        } else {
          program.addStmt(lineNum, parsed.fetchStatement());
        }
      } else { 
        Statement* stmt = parsed.fetchStatement();
        if (stmt) {
          try {
            program.execute(stmt);
            delete stmt; 
          } catch (...) {
            delete stmt; 
            throw;
          }
        }
      }
    } catch (const BasicError& e) {
      std::cout << e.message() << "\n";
    }
  }
  return 0;
}