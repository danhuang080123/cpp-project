Build instructions

This project separates sources and binaries:
- Sources: `src/` (C++ source files)
- Binaries: `bin/` (created by Makefile)

To build all examples using `g++-15` and C++20 standard, run in project root:

```bash
cd cpp-basic-usage
make
```

This will compile each `src/*.cpp` into `bin/<name>` using `g++-15 -std=c++20 -O2`.

To clean binaries:

```bash
make clean
```

If you don't have `g++-15` installed, either install it (e.g. `sudo apt install g++-15`) or edit the `Makefile` to point `CXX` to your desired compiler (e.g. `g++` or `clang++`).
