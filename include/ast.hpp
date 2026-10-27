#pragma once

#include <memory>
#include <string>
#include <unordered_map>

// Basic ASTNode, we can create more using this one.
class ASTNode {
public:
  virtual ~ASTNode() = default;
  virtual void print(int depth = 0) const = 0;
  virtual double
  evaluate(std::unordered_map<std::string, double> &env) const = 0;
};

// Number Node, stores the numbers.
class NumberNode : public ASTNode {
public:
  std::string value;

  explicit NumberNode(std::string val) : value(val) {}
  void print(int depth = 0) const override;
  double evaluate(std::unordered_map<std::string, double> &env) const override;
};

class VariableNode : public ASTNode {
public:
  std::string name;
  explicit VariableNode(std::string var_name) : name(var_name) {}

  void print(int depth = 0) const override;
  double evaluate(std::unordered_map<std::string, double> &env) const override;
};

// Operator Node, stores + - / *
class BinaryOPNode : public ASTNode {
public:
  std::unique_ptr<ASTNode> left;
  std::string op;
  std::unique_ptr<ASTNode> right;

  BinaryOPNode(std::unique_ptr<ASTNode> l, std::string o,
               std::unique_ptr<ASTNode> r)
      : left(std::move(l)), op(o), right(std::move(r)) {}

  void print(int depth = 0) const override;
  double evaluate(std::unordered_map<std::string, double> &env) const override;
};

// Node for creating variables.
class VarDeclNode : public ASTNode {
public:
  std::string name;
  std::string type;
  std::unique_ptr<ASTNode> initializer;

  VarDeclNode(std::string var_name, std::string type_var,
              std::unique_ptr<ASTNode> init)
      : name(var_name), type(type_var), initializer(std::move(init)) {}

  void print(int depth = 0) const override;
  double evaluate(std::unordered_map<std::string, double> &env) const override;
};

// Print Node for printing variables.
class PrintNode : public ASTNode {
public:
  std::unique_ptr<ASTNode> expression;

  explicit PrintNode(std::unique_ptr<ASTNode> expr)
      : expression(std::move(expr)) {}

  void print(int depth = 0) const override;
  double evaluate(std::unordered_map<std::string, double> &env) const override;
};
