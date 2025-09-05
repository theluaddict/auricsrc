#include "auric/lexer.h"
#include "auric/parser.h"
#include "auric/eval.h"
#include <iostream>

using namespace auric;

int repl_loop() {
  auto env = make_global_env();
  std::cout<<"Auric REPL (type 'exit' to quit)\n";
  std::string line;
  while (true) {
    std::cout<<"> ";
    if (!std::getline(std::cin, line)) break;
    if (line=="exit") break;
    try {
      auto toks = [&]() {
        Lexer lx(line+";\n"); std::vector<Token> out; while (true) { auto t = lx.next(); out.push_back(t); if (t.kind==TokenKind::End) break; } return out;
      }();
      Parser p(std::move(toks)); auto stmts = p.parse_toplevel(); run_program(stmts, env);
    } catch (std::exception &ex) { std::cerr<<"Error: "<<ex.what()<<"\n"; }
  }
  return 0;
}
