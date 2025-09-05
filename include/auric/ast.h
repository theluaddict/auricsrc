#pragma once

#include <memory>
#include <string>
#include <vector>

namespace auric {

struct Node { virtual ~Node() = default; };
using NodePtr = std::shared_ptr<Node>;

struct Expr : Node {};
struct Stmt : Node {};
using ExprPtr = std::shared_ptr<Expr>;
using StmtPtr = std::shared_ptr<Stmt>;

// Expressions
struct NumberExpr : Expr { bool is_float; double value; };
struct StringExpr : Expr { std::string value; };
struct BoolExpr : Expr { bool value; };
struct NullExpr : Expr {};
struct IdentExpr : Expr { std::string name; };
struct UnaryExpr : Expr { std::string op; ExprPtr rhs; };
struct BinaryExpr : Expr { std::string op; ExprPtr lhs, rhs; };
struct CallExpr : Expr { ExprPtr callee; std::vector<ExprPtr> args; };

// Statements
struct ExprStmt : Stmt { ExprPtr expr; };
struct LetStmt  : Stmt { std::string name; ExprPtr init; };
struct ReturnStmt : Stmt { ExprPtr value; };
struct BlockStmt : Stmt { std::vector<StmtPtr> stmts; };
struct IfStmt : Stmt { ExprPtr cond; StmtPtr then_branch; StmtPtr else_branch; };
struct WhileStmt : Stmt { ExprPtr cond; StmtPtr body; };
struct FnStmt : Stmt { std::string name; std::vector<std::string> params; StmtPtr body; };

} // namespace auric
