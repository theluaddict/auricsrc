#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

namespace auric {

struct Function; // forward

struct Value {
  enum class Kind { Int, Float, Bool, String, Null, Array, Map, Func } kind = Kind::Null;
  long long i = 0; double f = 0.0; bool b = false; std::string s;
  std::vector<Value> arr; std::unordered_map<std::string, Value> map;
  std::shared_ptr<Function> fn;

  Value() = default;
  static Value make_int(long long v); static Value make_float(double v); static Value make_bool(bool v);
  static Value make_string(const std::string &v); static Value make_null(); static Value make_array(); static Value make_map();
  static Value make_fn(std::shared_ptr<Function> f);
  std::string repr() const;
};

} // namespace auric
