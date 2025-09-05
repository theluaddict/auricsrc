#pragma once

#include "auric/lexer.h"
#include "auric/ast.h"
#include <vector>

namespace auric {

struct Parser {
  explicit Parser(std::vector<Token> toks);
  std::vector<StmtPtr> parse_toplevel();
private:
  std::vector<Token> tokens; size_t p=0;
  Token peek() const; Token get(); bool match(TokenKind k);
  ExprPtr parse_expression(); ExprPtr parse_primary(); ExprPtr parse_unary(); ExprPtr parse_bin_rhs(int prec, ExprPtr lhs);
  StmtPtr parse_statement(); std::vector<StmtPtr> parse_block_stmts();
  int precedence(const std::string &op) const;
};

} // namespace auric
