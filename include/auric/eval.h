#pragma once

#include "auric/ast.h"
#include "auric/env.h"
#include <functional>

namespace auric {

struct Function {
  std::vector<std::string> params;
  StmtPtr body;
  Environment::Ptr closure;
  bool is_native = false;
  std::function<Value(const std::vector<Value>&)> native_impl;
};

Value eval_expr(ExprPtr e, Environment::Ptr env);
Value eval_stmt(StmtPtr s, Environment::Ptr env);

// entrypoints
Environment::Ptr make_global_env();
void run_program(const std::vector<StmtPtr>& prog, Environment::Ptr env);

} // namespace auric
