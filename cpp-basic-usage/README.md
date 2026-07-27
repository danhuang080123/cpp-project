# cpp-basic-usage

This directory contains several C++ basic feature examples. All source files include line-by-line Chinese comments for learning, and English translations are appended at the end of each file.

Files:
- `templates.cpp`: templates, alias templates, variadic templates, concepts
- `overloads.cpp`: function overloads, operator overloads, template vs non-template resolution
- `inheritance.cpp`: inheritance, name hiding, using to import base overloads, virtual override, inheriting constructors
- `using_and_alias.cpp`: using-declaration, type aliases, and class-level using

Build and run (from project root):

```bash
g++ -std=c++20 -O2 -o templates cpp-basic-usage/templates.cpp
g++ -std=c++20 -O2 -o overloads cpp-basic-usage/overloads.cpp
g++ -std=c++20 -O2 -o inheritance cpp-basic-usage/inheritance.cpp
g++ -std=c++20 -O2 -o using_alias cpp-basic-usage/using_and_alias.cpp

./templates
./overloads
./inheritance
./using_alias
```

Note: The original folder `cpp基本用法学习` was renamed to `cpp-basic-usage`. If you want to keep the original folder as a backup instead of deleting it, tell me and I will restore it.
