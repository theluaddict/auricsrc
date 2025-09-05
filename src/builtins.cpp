#include "auric/eval.h"
#include "auric/value.h"
#include "auric/env.h"
#include <iostream>
#include <fstream>

using namespace auric;

namespace {
  Value wrap_native_print(const std::vector<Value> &args) {
    for (size_t i=0;i<args.size();++i) {
      if (i) std::cout<<" "; std::cout<<args[i].repr();
    }
    std::cout<<"\n";
    return Value::make_null();
  }
  Value wrap_native_readfile(const std::vector<Value> &args) {
    if (args.empty()) return Value::make_null();
    auto path = args[0].repr(); std::ifstream in(path);
    if (!in) return Value::make_null(); std::ostringstream ss; ss<<in.rdbuf(); return Value::make_string(ss.str());
  }
}

extern Environment::Ptr make_global_env();

Environment::Ptr make_global_env() {
  auto e = std::make_shared<Environment>(nullptr);
  // print
  auto printf = std::make_shared<Function>(); printf->is_native = true; printf->native_impl = wrap_native_print; e->set("print", Value::make_fn(printf));
  // repr
  auto reprf = std::make_shared<Function>(); reprf->is_native = true; reprf->native_impl = [](const std::vector<Value>& args)->Value { if (args.size()>0) return Value::make_string(args[0].repr()); return Value::make_string(std::string()); };
  e->set("repr", Value::make_fn(reprf));
  // fs.read
  auto readf = std::make_shared<Function>(); readf->is_native = true; readf->native_impl = wrap_native_readfile; e->set("fs_read", Value::make_fn(readf));

  // small helpers
  auto arr_new = std::make_shared<Function>(); arr_new->is_native = true; arr_new->native_impl = [](const std::vector<Value>& args)->Value { Value v = Value::make_array(); for (auto &a: args) v.arr.push_back(a); return v; };
  e->set("array", Value::make_fn(arr_new));

  return e;
}
