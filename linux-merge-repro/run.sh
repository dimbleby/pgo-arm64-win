#!/usr/bin/env bash
# Expect: run1 succeeds, later runs segfault while merging into the existing profile.
set -u
cd "$(dirname "$0")"
rm -f t_*.profraw t
clang -O0 -fprofile-instr-generate -fcoverage-mapping -fcoverage-mcdc \
  -mllvm -enable-value-profiling t.c -o t
export LLVM_PROFILE_FILE="$PWD/t_%m.profraw"
for i in 1 2 3; do ./t >/dev/null; echo "run$i exit=$?"; done
