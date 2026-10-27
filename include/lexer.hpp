#pragma once
#include <iostream>
#include <utility>
#include <vector>

bool isNumber(const std::string &number);
bool isOperator(const std::string &word);

std::vector<std::string> split(std::string input);

enum TOKEN { NUMBER = 1, OPERATOR, CONSTANT, TOKEN_EOF };

class Lexer {
public:
  TOKEN lex_word(const std::string &word);
  void lex(const std::vector<std::string> &input);
  void show_tokens();
  std::vector<std::pair<TOKEN, std::string>> TOKENS;
};
