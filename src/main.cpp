#include "auric/lexer.h"
#include "auric/parser.h"
#include "auric/eval.h"
#include <fstream>
#include <iostream>

using namespace auric;

static std::string read_file(const std::string &path) {
  std::ifstream in(path);
  if (!in) return std::string(); std::ostringstream ss; ss<<in.rdbuf(); return ss.str();
}

int main(int argc, char **argv) {
  if (argc==1) return repl_loop();
  std::string path = argv[1];
  std::string src = read_file(path);
  if (src.empty()) { std::cerr<<"Failed to read "<<path<<"\n"; return 1; }
  // lex
  Lexer lx(src);
  std::vector<Token> toks;
  while (true) { auto t = lx.next(); toks.push_back(t); if (t.kind==TokenKind::End) break; }
  Parser p(std::move(toks)); auto prog = p.parse_toplevel(); auto env = make_global_env(); run_program(prog, env);
  return 0;
}
