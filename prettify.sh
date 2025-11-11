#!/bin/sh

set -x
find ./source -iname '*.h' -o -iname '*.c' | xargs clang-format --verbose  -i -style=llvm
