#pragma once

#include "auric/value.h"
#include <memory>
#include <string>
#include <unordered_map>

namespace auric {

struct Environment {
  using Ptr = std::shared_ptr<Environment>;
  explicit Environment(Ptr parent=nullptr);
  void set(const std::string &name, const Value &v);
  bool has(const std::string &name) const;
  Value get(const std::string &name) const;
private:
  std::unordered_map<std::string, Value> vals;
  Ptr parent;
};

} // namespace auric
