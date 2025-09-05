#include "auric/eval.h"
#include "auric/value.h"
#include <iostream>

using namespace auric;

// Value helpers
Value Value::make_int(long long v) { Value x; x.kind = Kind::Int; x.i = v; return x; }
Value Value::make_float(double v) { Value x; x.kind = Kind::Float; x.f = v; return x; }
Value Value::make_bool(bool v) { Value x; x.kind = Kind::Bool; x.b = v; return x; }
Value Value::make_string(const std::string &v) { Value x; x.kind = Kind::String; x.s = v; return x; }
Value Value::make_null() { return Value(); }
Value Value::make_array() { Value x; x.kind = Kind::Array; x.arr = {}; return x; }
Value Value::make_map() { Value x; x.kind = Kind::Map; x.map = {}; return x; }
Value Value::make_fn(std::shared_ptr<Function> f) { Value x; x.kind = Kind::Func; x.fn = f; return x; }

std::string Value::repr() const {
  switch (kind) {
    case Kind::Int: return std::to_string(i);
    case Kind::Float: { std::ostringstream ss; ss<<f; return ss.str(); }
    case Kind::Bool: return b?"true":"false";
    case Kind::String: return s;
    case Kind::Null: return "null";
    case Kind::Array: {
      std::string out = "["; for (size_t i=0;i<arr.size();++i) { out += arr[i].repr(); if (i+1<arr.size()) out += ", "; } out += "]"; return out;
    }
    case Kind::Map: {
      std::string out = "{"; size_t c=0; for (auto &kv : map) { out += kv.first + ":" + kv.second.repr(); if (++c < map.size()) out += ", "; } out += "}"; return out;
    }
    case Kind::Func: return "<fn>";
  }
  return "<val>";
}

// forward declar
Value eval_expr(ExprPtr e, Environment::Ptr env);

struct ReturnException { Value v; };

Value call_function(Value callee, const std::vector<Value> &args) {
  if (callee.kind != Value::Kind::Func) {
    std::cerr<<"Runtime error: attempted to call non-function\n";
    return Value::make_null();
  }
  auto f = callee.fn;
  if (f->is_native) return f->native_impl(args);
  if (args.size() != f->params.size()) {
    std::cerr<<"Runtime error: expected "<<f->params.size()<<" args, got "<<args.size()<<"\n";
    return Value::make_null();
  }
  Environment::Ptr e = std::make_shared<Environment>(f->closure);
  for (size_t i=0;i<args.size();++i) e->set(f->params[i], args[i]);

  auto bs = std::dynamic_pointer_cast<BlockStmt>(f->body);
  if (!bs) return Value::make_null();
  try {
    for (auto &st : bs->stmts) {
      eval_stmt(st, e);
    }
  } catch (ReturnException &r) {
    return r.v;
  }
  return Value::make_null();
}

Value eval_expr(ExprPtr e, Environment::Ptr env) {
  if (!e) return Value::make_null();
  if (auto n = std::dynamic_pointer_cast<NumberExpr>(e)) { if (n->is_float) return Value::make_float(n->value); return Value::make_int((long long)n->value); }
  if (auto s = std::dynamic_pointer_cast<StringExpr>(e)) return Value::make_string(s->value);
  if (auto b = std::dynamic_pointer_cast<BoolExpr>(e)) return Value::make_bool(b->value);
  if (std::dynamic_pointer_cast<NullExpr>(e)) return Value::make_null();
  if (auto id = std::dynamic_pointer_cast<IdentExpr>(e)) return env->get(id->name);
  if (auto u = std::dynamic_pointer_cast<UnaryExpr>(e)) {
    Value rv = eval_expr(u->rhs, env);
    if (u->op=="-") { if (rv.kind==Value::Kind::Int) return Value::make_int(-rv.i); if (rv.kind==Value::Kind::Float) return Value::make_float(-rv.f); }
  }
  if (auto b = std::dynamic_pointer_cast<BinaryExpr>(e)) {
    Value L = eval_expr(b->lhs, env);
    Value R = eval_expr(b->rhs, env);
    auto to_double = [](const Value &v)->double { if (v.kind==Value::Kind::Int) return (double)v.i; if (v.kind==Value::Kind::Float) return v.f; return 0.0; };
    if (b->op=="+") {
      if (L.kind==Value::Kind::String || R.kind==Value::Kind::String) return Value::make_string(L.repr() + R.repr());
      if (L.kind==Value::Kind::Float || R.kind==Value::Kind::Float) return Value::make_float(to_double(L)+to_double(R));
      return Value::make_int(L.i + R.i);
    }
    if (b->op=="-") { if (L.kind==Value::Kind::Float || R.kind==Value::Kind::Float) return Value::make_float(to_double(L)-to_double(R)); return Value::make_int(L.i - R.i); }
    if (b->op=="*") { if (L.kind==Value::Kind::Float || R.kind==Value::Kind::Float) return Value::make_float(to_double(L)*to_double(R)); return Value::make_int(L.i * R.i); }
    if (b->op=="/") { return Value::make_float(to_double(L)/to_double(R)); }
    if (b->op=="%") { return Value::make_int(L.i % R.i); }
    if (b->op=="==") return Value::make_bool(L.repr()==R.repr());
    if (b->op=="!=") return Value::make_bool(L.repr()!=R.repr());
    if (b->op=="<") return Value::make_bool(L.repr()<R.repr());
    if (b->op==">") return Value::make_bool(L.repr()>R.repr());
    if (b->op=="<=") return Value::make_bool(L.repr()<=R.repr());
    if (b->op==">=") return Value::make_bool(L.repr()>=R.repr());
  }
  if (auto ce = std::dynamic_pointer_cast<CallExpr>(e)) {
    Value callee = eval_expr(ce->callee, env);
    std::vector<Value> args;
    for (auto &a : ce->args) args.push_back(eval_expr(a, env));
    return call_function(callee, args);
  }
  return Value::make_null();
}

Value eval_stmt(StmtPtr s, Environment::Ptr env) {
  if (!s) return Value::make_null();
  if (auto ls = std::dynamic_pointer_cast<LetStmt>(s)) { Value v = eval_expr(ls->init, env); env->set(ls->name, v); return Value::make_null(); }
  if (auto es = std::dynamic_pointer_cast<ExprStmt>(s)) { eval_expr(es->expr, env); return Value::make_null(); }
  if (auto bs = std::dynamic_pointer_cast<BlockStmt>(s)) {
    Environment::Ptr e = std::make_shared<Environment>(env);
    for (auto &st : bs->stmts) eval_stmt(st, e);
    return Value::make_null();
  }
  if (auto rs = std::dynamic_pointer_cast<ReturnStmt>(s)) {
    Value v = rs->value ? eval_expr(rs->value, env) : Value::make_null(); throw ReturnException{v};
  }
  if (auto is = std::dynamic_pointer_cast<IfStmt>(s)) {
    Value c = eval_expr(is->cond, env);
    bool truth = false;
    if (c.kind==Value::Kind::Bool) truth = c.b; else if (c.kind==Value::Kind::Int) truth = (c.i!=0);
    else if (c.kind==Value::Kind::Float) truth = (c.f!=0.0); else if (c.kind==Value::Kind::String) truth = !c.s.empty();
    if (truth) return eval_stmt(is->then_branch, env);
    if (is->else_branch) return eval_stmt(is->else_branch, env);
    return Value::make_null();
  }
  if (auto ws = std::dynamic_pointer_cast<WhileStmt>(s)) {
    while (true) {
      Value c = eval_expr(ws->cond, env);
      bool truth = false;
      if (c.kind==Value::Kind::Bool) truth = c.b; else if (c.kind==Value::Kind::Int) truth = (c.i!=0);
      else if (c.kind==Value::Kind::Float) truth = (c.f!=0.0); else if (c.kind==Value::Kind::String) truth = !c.s.empty();
      if (!truth) break; eval_stmt(ws->body, env);
    }
    return Value::make_null();
  }
  if (auto fs = std::dynamic_pointer_cast<FnStmt>(s)) {
    auto f = std::make_shared<Function>(); f->params = fs->params; f->body = fs->body; f->closure = env; f->is_native = false; env->set(fs->name, Value::make_fn(f)); return Value::make_null();
  }
  return Value::make_null();
}

Environment::Ptr make_global_env() {
  Environment::Ptr e = std::make_shared<Environment>(nullptr);
  // register builtins in builtins.cpp (they call env->set)
  return e;
}

void run_program(const std::vector<StmtPtr>& prog, Environment::Ptr env) {
  for (auto &s : prog) eval_stmt(s, env);
}
