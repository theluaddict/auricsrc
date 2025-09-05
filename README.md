# Auric — C++ Interpreter Scaffold

Build:

```bash
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

Run REPL:
```
./auric
```

Run script:
```
./auric examples/hello.auric
```

Files are in `include/auric` and `src/` — edit aggressively. The interpreter is AST-based to make extension easy. Next steps: add bytecode compiler, optimize (escape hatches), add package registry.
