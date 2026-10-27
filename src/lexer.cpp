#include "../include/lexer.hpp"

bool isOperator(const std::string &word) {
  if (word == "+" || word == "-" || word == "*" || word == "/") {
    return true;
  }
  return false;
}

bool isNumber(const std::string &number) {
  if (number.empty())
    return false;
  try {
    size_t pos{};
    std::stoi(number, &pos);
    return pos == number.size();
  } catch (const std::invalid_argument &) {
    return false;
  } catch (const std::out_of_range &) {
    return false;
  }
}

TOKEN Lexer::lex_word(const std::string &word) {
  TOKEN res{};
  if (isNumber(word)) {
    res = NUMBER;
  } else if (isOperator(word)) {
    res = OPERATOR;
  } else {
    res = CONSTANT;
  }

  return res;
}

void Lexer::lex(const std::vector<std::string> &input) {
  std::vector<TOKEN> result{};
  for (std::string s : input) {
    TOKEN token = lex_word(s);
    result.push_back(token);
    // This map is created to store the Token with a value.

    std::pair<TOKEN, std::string> initial_pair{};
    initial_pair.first = token;
    initial_pair.second = s;
    TOKENS.push_back(initial_pair);
  }
}

std::vector<std::string> split(std::string input) {
  std::string temp{};
  std::vector<std::string> result{};
  for (char c : input) {
    if (c == ' ') {
      if (temp.empty())
        continue;
      result.push_back(temp);
      temp = "";
      continue;
    }
    if (c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')') {
      if (!temp.empty()) {
        result.push_back(temp);
        temp = "";
      }
      result.push_back(std::string(1, c));
    } else {
      temp += c;
    }
  }
  if (!temp.empty()) {
    result.push_back(temp);
  }
  return result;
}
void Lexer::show_tokens() {
  std::cout << "{\n";
  for (const auto &pair : TOKENS) {
    std::cout << "\t{ TOKEN: " << pair.first << ", VALUE: " << pair.second
              << " }\n";
  }
  std::cout << "}\n";
}
