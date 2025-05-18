#!/bin/sh

set -x
find ./source -iname '*.h' -o -iname '*.cc' | xargs clang-format --verbose  -i -style=llvm