#include "../include/ast.hpp"
#include "../include/lexer.hpp"
#include "../include/parser.hpp"
#include <exception>
#include <iostream>
#include <unordered_map>

// Finall committed to GITHUB.

int main() {

  std::unordered_map<std::string, double> env;

  std::vector<std::string> script = {"let x : float = 10",
                                     "let y : float = x * 5", "print y + 5"};

  for (size_t i = 0; i < script.size(); i++) {
    const auto &line = script[i];
    if (line.empty())
      continue;

    auto words = split(line);

    Lexer lexer;
    lexer.lex(words);

    Parser parser(lexer.TOKENS);
    auto ast_root = parser.parse();

    if (ast_root) {
      // ast_root->print();
      // std::cout << "\n";
      try {
        double result = ast_root->evaluate(env);
        // std::cout << "[" << i + 1 << "] " << line << "\nResult: " << result
        //          << "\n\n";
      } catch (const std::exception &e) {
        std::cout << "[" << i + 1 << "] Error: " << e.what() << "\n\n";
        return 1;
      }
    }
  }
  return 0;
}
