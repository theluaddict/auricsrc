#include "auric/parser.h"
#include <iostream>

using namespace auric;

Parser::Parser(std::vector<Token> toks): tokens(std::move(toks)), p(0) {}

Token Parser::peek() const { return tokens[p]; }
Token Parser::get() { return tokens[p++]; }
bool Parser::match(TokenKind k) { if (peek().kind==k) { get(); return true; } return false; }

int Parser::precedence(const std::string &op) const {
  if (op=="=="||op=="!=") return 5;
  if (op=="<"||op=="<="||op==">"||op==">=") return 6;
  if (op=="+"||op=="-") return 10;
  if (op=="*"||op=="/"||op=="%") return 20;
  return 0;
}

ExprPtr Parser::parse_primary() {
  Token t = peek();
  if (t.kind==TokenKind::Int) { get(); auto e = std::make_shared<NumberExpr>(); e->is_float=false; e->value = stoll(t.text); return e; }
  if (t.kind==TokenKind::Float) { get(); auto e = std::make_shared<NumberExpr>(); e->is_float=true; e->value = stod(t.text); return e; }
  if (t.kind==TokenKind::String) { get(); auto e = std::make_shared<StringExpr>(); e->value = t.text; return e; }
  if (t.kind==TokenKind::KwTrue) { get(); auto e = std::make_shared<BoolExpr>(); e->value=true; return e; }
  if (t.kind==TokenKind::KwFalse) { get(); auto e = std::make_shared<BoolExpr>(); e->value=false; return e; }
  if (t.kind==TokenKind::KwNull) { get(); return std::make_shared<NullExpr>(); }
  if (t.kind==TokenKind::Ident) { get(); auto e = std::make_shared<IdentExpr>(); e->name=t.text; return e; }
  if (t.kind==TokenKind::LParen) { get(); auto e = parse_expression(); if (peek().kind==TokenKind::RParen) get(); return e; }
  return nullptr;
}

ExprPtr Parser::parse_unary() {
  if (peek().kind==TokenKind::Minus) { get(); auto e = std::make_shared<UnaryExpr>(); e->op = "-"; e->rhs = parse_unary(); return e; }
  return parse_primary();
}

ExprPtr Parser::parse_bin_rhs(int expr_prec, ExprPtr lhs) {
  while (true) {
    Token t = peek(); std::string op;
    if (t.kind==TokenKind::Plus) op = "+";
    else if (t.kind==TokenKind::Minus) op = "-";
    else if (t.kind==TokenKind::Star) op = "*";
    else if (t.kind==TokenKind::Slash) op = "/";
    else if (t.kind==TokenKind::Percent) op = "%";
    else if (t.kind==TokenKind::EqEq) op = "==";
    else if (t.kind==TokenKind::BangEq) op = "!=";
    else if (t.kind==TokenKind::Lt) op = "<";
    else if (t.kind==TokenKind::Lte) op = "<=";
    else if (t.kind==TokenKind::Gt) op = ">";
    else if (t.kind==TokenKind::Gte) op = ">=";
    else break;

    int tok_prec = precedence(op);
    if (tok_prec < expr_prec) break;
    get(); // consume op
    ExprPtr rhs = parse_unary();
    Token next = peek(); int next_prec = 0;
    if (next.kind==TokenKind::Plus) next_prec = precedence("+");
    else if (next.kind==TokenKind::Minus) next_prec = precedence("-");
    else if (next.kind==TokenKind::Star) next_prec = precedence("*");
    else if (next.kind==TokenKind::Slash) next_prec = precedence("/");
    else if (next.kind==TokenKind::Percent) next_prec = precedence("%");
    else if (next.kind==TokenKind::EqEq) next_prec = precedence("==");
    else if (next.kind==TokenKind::BangEq) next_prec = precedence("!=");
    else if (next.kind==TokenKind::Lt) next_prec = precedence("<");
    else if (next.kind==TokenKind::Lte) next_prec = precedence("<=");
    else if (next.kind==TokenKind::Gt) next_prec = precedence(">");
    else if (next.kind==TokenKind::Gte) next_prec = precedence(">=");

    if (tok_prec < next_prec) rhs = parse_bin_rhs(tok_prec + 1, rhs);
    auto be = std::make_shared<BinaryExpr>(); be->op = op; be->lhs = lhs; be->rhs = rhs; lhs = be;
  }
  return lhs;
}

ExprPtr Parser::parse_expression() {
  ExprPtr lhs = parse_unary(); if (!lhs) return nullptr; return parse_bin_rhs(0, lhs);
}

std::vector<StmtPtr> Parser::parse_block_stmts() {
  std::vector<StmtPtr> out;
  if (peek().kind==TokenKind::LBrace) get();
  while (peek().kind!=TokenKind::RBrace && peek().kind!=TokenKind::End) {
    out.push_back(parse_statement());
  }
  if (peek().kind==TokenKind::RBrace) get();
  return out;
}

StmtPtr Parser::parse_statement() {
  Token t = peek();
  if (t.kind==TokenKind::KwLet) {
    get(); Token id = get(); if (id.kind!=TokenKind::Ident) { return nullptr; }
    std::string name = id.text; if (peek().kind==TokenKind::Assign) get(); ExprPtr init = parse_expression(); if (peek().kind==TokenKind::Semicolon) get(); auto ls = std::make_shared<LetStmt>(); ls->name = name; ls->init = init; return ls;
  }
  if (t.kind==TokenKind::KwFn) {
    get(); Token id = get(); std::string name = (id.kind==TokenKind::Ident)?id.text:string();
    if (peek().kind==TokenKind::LParen) get(); std::vector<std::string> params; if (peek().kind!=TokenKind::RParen) {
      do { Token p = get(); if (p.kind==TokenKind::Ident) params.push_back(p.text); } while (match(TokenKind::Comma));
    }
    if (peek().kind==TokenKind::RParen) get(); StmtPtr body = std::make_shared<BlockStmt>(); auto stmts = parse_block_stmts(); std::static_pointer_cast<BlockStmt>(body)->stmts = std::move(stmts);
    auto fs = std::make_shared<FnStmt>(); fs->name = name; fs->params = params; fs->body = body; return fs;
  }
  if (t.kind==TokenKind::KwReturn) { get(); ExprPtr val = parse_expression(); if (peek().kind==TokenKind::Semicolon) get(); auto rs = std::make_shared<ReturnStmt>(); rs->value = val; return rs; }
  if (t.kind==TokenKind::KwIf) {
    get(); if (peek().kind==TokenKind::LParen) get(); ExprPtr cond = parse_expression(); if (peek().kind==TokenKind::RParen) get(); StmtPtr thenb; if (peek().kind==TokenKind::LBrace) { auto stmts = parse_block_stmts(); thenb = std::make_shared<BlockStmt>(); std::static_pointer_cast<BlockStmt>(thenb)->stmts = std::move(stmts);} else thenb = parse_statement(); StmtPtr elseb=nullptr; if (peek().kind==TokenKind::KwElse) { get(); if (peek().kind==TokenKind::LBrace) { auto stmts = parse_block_stmts(); elseb = std::make_shared<BlockStmt>(); std::static_pointer_cast<BlockStmt>(elseb)->stmts = std::move(stmts);} else elseb = parse_statement(); }
    auto is = std::make_shared<IfStmt>(); is->cond = cond; is->then_branch = thenb; is->else_branch = elseb; return is;
  }
  if (t.kind==TokenKind::KwWhile) { get(); if (peek().kind==TokenKind::LParen) get(); ExprPtr cond = parse_expression(); if (peek().kind==TokenKind::RParen) get(); StmtPtr body; if (peek().kind==TokenKind::LBrace) { auto stmts = parse_block_stmts(); body = std::make_shared<BlockStmt>(); std::static_pointer_cast<BlockStmt>(body)->stmts = std::move(stmts);} else body = parse_statement(); auto ws = std::make_shared<WhileStmt>(); ws->cond = cond; ws->body = body; return ws; }
  if (t.kind==TokenKind::LBrace) { auto stmts = parse_block_stmts(); auto bs = std::make_shared<BlockStmt>(); bs->stmts = std::move(stmts); return bs; }
  ExprPtr e = parse_expression(); if (peek().kind==TokenKind::Semicolon) get(); auto es = std::make_shared<ExprStmt>(); es->expr = e; return es;
}

std::vector<StmtPtr> Parser::parse_toplevel() {
  std::vector<StmtPtr> out;
  while (peek().kind!=TokenKind::End) out.push_back(parse_statement());
  return out;
}
