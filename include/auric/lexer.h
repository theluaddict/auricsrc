#pragma once

#include <string>
#include <vector>

namespace auric {

enum class TokenKind {
  End,
  Ident,
  Int,
  Float,
  String,
  KwLet, KwFn, KwReturn, KwIf, KwElse, KwWhile, KwTrue, KwFalse, KwNull,
  Plus, Minus, Star, Slash, Percent,
  EqEq, BangEq, Lt, Lte, Gt, Gte,
  Assign, Semicolon, Comma,
  LParen, RParen, LBrace, RBrace,
};

struct Token { TokenKind kind; std::string text; size_t pos; };

struct Lexer {
  explicit Lexer(const std::string &src);
  Token next();
private:
  std::string src; size_t i=0;
  char peek() const; char get(); void skip_ws();
};

} // namespace auric
