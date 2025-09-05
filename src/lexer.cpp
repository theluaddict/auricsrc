#include "auric/lexer.h"
#include <cctype>

using namespace auric;

Lexer::Lexer(const std::string &src_): src(src_), i(0) {}

char Lexer::peek() const { return i < src.size() ? src[i] : '\0'; }
char Lexer::get() { return i < src.size() ? src[i++] : '\0'; }

void Lexer::skip_ws() {
  while (true) {
    if (std::isspace(peek())) { get(); continue; }
    if (peek()=='/' && i+1<src.size() && src[i+1]=='/') {
      get(); get(); while (peek()!='\n' && peek()!='\0') get(); continue;
    }
    break;
  }
}

Token Lexer::next() {
  skip_ws(); size_t pos = i; char c = get();
  if (c=='\0') return {TokenKind::End, "", pos};
  if (std::isalpha(c) || c=='_') {
    std::string s; s.push_back(c);
    while (std::isalnum(peek()) || peek()=='_') s.push_back(get());
    if (s=="let") return {TokenKind::KwLet, s, pos};
    if (s=="fn") return {TokenKind::KwFn, s, pos};
    if (s=="return") return {TokenKind::KwReturn, s, pos};
    if (s=="if") return {TokenKind::KwIf, s, pos};
    if (s=="else") return {TokenKind::KwElse, s, pos};
    if (s=="while") return {TokenKind::KwWhile, s, pos};
    if (s=="true") return {TokenKind::KwTrue, s, pos};
    if (s=="false") return {TokenKind::KwFalse, s, pos};
    if (s=="null") return {TokenKind::KwNull, s, pos};
    return {TokenKind::Ident, s, pos};
  }
  if (std::isdigit(c)) {
    std::string s; s.push_back(c); bool is_float=false;
    while (std::isdigit(peek())) s.push_back(get());
    if (peek()=='.') { is_float=true; s.push_back(get()); while (std::isdigit(peek())) s.push_back(get()); }
    return {is_float?TokenKind::Float:TokenKind::Int, s, pos};
  }
  if (c=='"') {
    std::string s; while (peek()!='\0' && peek()!='"') {
      char ch = get(); if (ch=='\\') { char nxt = get(); if (nxt=='n') s.push_back('\n'); else if (nxt=='t') s.push_back('\t'); else s.push_back(nxt); }
      else s.push_back(ch);
    }
    if (peek()=='"') get(); return {TokenKind::String, s, pos};
  }
  switch (c) {
    case '+': return {TokenKind::Plus, "+", pos};
    case '-': return {TokenKind::Minus, "-", pos};
    case '*': return {TokenKind::Star, "*", pos};
    case '/': return {TokenKind::Slash, "/", pos};
    case '%': return {TokenKind::Percent, "%", pos};
    case '(' : return {TokenKind::LParen, "(", pos};
    case ')' : return {TokenKind::RParen, ")", pos};
    case '{' : return {TokenKind::LBrace, "{", pos};
    case '}' : return {TokenKind::RBrace, "}", pos};
    case ';' : return {TokenKind::Semicolon, ";", pos};
    case ',' : return {TokenKind::Comma, ",", pos};
    case '=' : if (peek()=='=') { get(); return {TokenKind::EqEq, "==", pos}; } return {TokenKind::Assign, "=", pos};
    case '!' : if (peek()=='=') { get(); return {TokenKind::BangEq, "!=", pos}; } break;
    case '<' : if (peek()=='=') { get(); return {TokenKind::Lte, "<=", pos}; } return {TokenKind::Lt, "<", pos};
    case '>' : if (peek()=='=') { get(); return {TokenKind::Gte, ">=", pos}; } return {TokenKind::Gt, ">", pos};
  }
  return {TokenKind::End, std::string(1,c), pos};
}
