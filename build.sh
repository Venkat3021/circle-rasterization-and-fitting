#!/bin/bash
set -e
cd "$(dirname "$0")"
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wno-deprecated-declarations src/main.cpp -framework OpenGL -framework GLUT -o build/ArticulusCircle
printf '\nBuild successful. Run:\n  ./build/ArticulusCircle          # Problem 1\n  ./build/ArticulusCircle --fit    # Problem 2\n'
