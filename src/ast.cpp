#include "../include/ast.hpp"
#include <iostream>
#include <stdexcept>

void NumberNode::print(int depth) const {
  std::cout << std::string(depth * 2, ' ') << "Number: " << value << "\n";
}

double
NumberNode::evaluate(std::unordered_map<std::string, double> &env) const {
  return std::stod(value);
}

void VariableNode::print(int depth) const {
  std::cout << std::string(depth * 2, ' ') << "Variable: " << name << "\n";
}

double
VariableNode::evaluate(std::unordered_map<std::string, double> &env) const {
  if (env.find(name) == env.end()) {
    throw std::runtime_error("Runtime Error: Undefined Variable: '" + name +
                             "'\n");
  }
  return env[name];
}

void BinaryOPNode::print(int depth) const {
  std::cout << std::string(depth * 2, ' ') << "Operator: " << op << "\n";
  left->print(depth + 1);
  right->print(depth + 1);
}

double
BinaryOPNode::evaluate(std::unordered_map<std::string, double> &env) const {
  double left_val = left->evaluate(env);
  double right_val = right->evaluate(env);

  if (op == "+")
    return left_val + right_val;
  if (op == "-")
    return left_val - right_val;
  if (op == "*")
    return left_val * right_val;
  if (op == "/") {
    if (right_val == 0.0) {
      throw std::runtime_error("Error: Division by 0\n");
    }
    return left_val / right_val;
  }
  throw std::runtime_error("Error: Unknown operator: " + op + "\n");
}

void VarDeclNode::print(int depth) const {
  std::cout << std::string(depth * 2, ' ') << "VarDecl: " << name << " : "
            << type << " =\n";
  initializer->print(depth + 1);
}

double
VarDeclNode::evaluate(std::unordered_map<std::string, double> &env) const {
  double value = initializer->evaluate(env);
  env[name] = value;
  return value;
}

void PrintNode::print(int depth) const {
  std::cout << std::string(depth * 2, ' ') << "Print:\n";
  expression->print(depth + 1);
}

double PrintNode::evaluate(std::unordered_map<std::string, double> &env) const {
  double value = expression->evaluate(env);
  std::cout << value << "\n";
  return value;
}
