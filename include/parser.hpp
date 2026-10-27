#pragma once
#include "../include/ast.hpp"
#include "../include/lexer.hpp"
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class Parser {
private:
  std::vector<std::pair<TOKEN, std::string>> tokens;
  size_t curr;

  std::unordered_map<std::string, float> binding_powers;

  std::pair<TOKEN, std::string> peek() const;
  std::pair<TOKEN, std::string> advance();
  bool is_end() const;
  bool match(TOKEN token_type);

  float get_binding_power(const std::string &op) const;

public:
  explicit Parser(const std::vector<std::pair<TOKEN, std::string>> &tokens);
  std::unique_ptr<ASTNode> parse_expression(float min_power = 0.0f);
  std::unique_ptr<ASTNode> parse();
  std::unique_ptr<ASTNode> parse_statement();
};
