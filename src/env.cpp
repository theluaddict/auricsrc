#include "auric/env.h"
#include <iostream>

using namespace auric;

Environment::Environment(Ptr parent_): parent(parent_) {}

void Environment::set(const std::string &name, const Value &v) { vals[name] = v; }

bool Environment::has(const std::string &name) const {
  if (vals.count(name)) return true; if (parent) return parent->has(name); return false;
}

Value Environment::get(const std::string &name) const {
  if (vals.count(name)) return vals.at(name);
  if (parent) return parent->get(name);
  std::cerr<<"Runtime error: undefined identifier '"<<name<<"'\n";
  return Value::make_null();
}
