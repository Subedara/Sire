#include "../include/parser.hpp"
#include <memory>

Parser::Parser(const std::vector<std::pair<TOKEN, std::string>> &tokens)
    : tokens(tokens), curr(0) {
  binding_powers["+"] = 2.2;
  binding_powers["-"] = 2.1;
  binding_powers["*"] = 3.1;
  binding_powers["/"] = 3.2;
}

float Parser::get_binding_power(const std::string &op) const {
  auto it = binding_powers.find(op);
  if (it != binding_powers.end()) {
    return it->second;
  }
  return -1.0f;
}

std::pair<TOKEN, std::string> Parser::peek() const {
  if (is_end()) {
    return {TOKEN_EOF, ""};
  }
  return tokens[curr];
}

std::pair<TOKEN, std::string> Parser::advance() {
  if (!is_end()) {
    curr++;
  }
  return tokens[curr - 1];
}

bool Parser::is_end() const { return curr >= tokens.size(); }

bool Parser::match(TOKEN token_type) {
  if (is_end())
    return false;

  if (peek().first == token_type) {
    advance();
    return true;
  }
  return false;
}

std::unique_ptr<ASTNode> Parser::parse_statement() {
  if (is_end())
    return nullptr;

  auto curr = peek();

  if (curr.second == "print") {
    advance();

    std::unique_ptr<ASTNode> expr = parse_expression(0.0f);
    return std::make_unique<PrintNode>(std::move(expr));
  }

  if (curr.second == "let") {
    advance();

    auto name_token = peek();
    if (name_token.first != CONSTANT) {
      std::cerr << "Syntax Error: Variable name should be a constant.\n GET "
                   "BETTER.\n";
      return nullptr;
    }
    std::string var_name = name_token.second;
    advance();

    auto colon_token = peek();
    if (colon_token.second != ":") {
      std::cerr << "Syntax Error: Expected a ':' after variable name\n GET "
                   "BETTER YOU STUPID\n";
      return nullptr;
    }
    advance();

    auto type_token = peek();
    if (type_token.first != CONSTANT) {
      std::cerr
          << "Syntax Error: Expected a type after ':'\n GET BETTER, STUPID\n";
      return nullptr;
    }
    std::string var_type = type_token.second;
    advance();

    auto eq_token = peek();
    if (eq_token.second != "=") {
      std::cerr << "Syntax Error: Expected an '=' after type\n GET STUPIDER\n";
      return nullptr;
    }
    advance();

    std::unique_ptr<ASTNode> initializer = parse_expression(0.0f);

    return std::make_unique<VarDeclNode>(var_name, var_type,
                                         std::move(initializer));
  }

  return parse_expression(0.0f);
}

std::unique_ptr<ASTNode> Parser::parse_expression(float min_power) {
  if (is_end())
    return nullptr;
  std::unique_ptr<ASTNode> left;
  auto current = peek();
  if (current.second == "(") {
    advance();

    left = parse_expression(0.0f);
    auto close_token = peek();

    if (close_token.second != ")") {
      std::cerr << "Syntax Error: No closing parenthesis after opening one.\n";
      return nullptr;
    }
    advance();
  } else if (current.first == NUMBER) {
    advance();
    left = std::make_unique<NumberNode>(current.second);
  } else if (current.first == CONSTANT) {
    advance();
    left = std::make_unique<VariableNode>(current.second);
  } else {
    std::cerr << "Error: Parsing, First token isn't a number or a constant. "
                 "Get better noob.\n";
    return nullptr;
  }

  while (true) {
    if (is_end())
      break;

    auto next_current = peek();

    float bp = get_binding_power(next_current.second);

    if (bp < 0 || bp < min_power) {
      break;
    }
    std::string op = next_current.second;
    advance();

    std::unique_ptr<ASTNode> right = parse_expression(bp);

    left =
        std::make_unique<BinaryOPNode>(std::move(left), op, std::move(right));
  }
  return left;
}

std::unique_ptr<ASTNode> Parser::parse() {
  while (is_end())
    return nullptr;
  return parse_statement();
}
