#!/bin/bash
# Fast verification: witnesses, negative controls, independent checks,
# and exact-solver controls. Plateau upper bounds are in logs/ and can be
# rerun with the commands in README.md (minutes each).
set -e
cd "$(dirname "$0")"
nice -n 10 python3 code/verify.py
nice -n 10 python3 code/verify2.py
gcc -O3 -march=native -o /tmp/mis327 code/mis.c
ulimit -s unlimited
for t in "64 49" "64 50" "100 73" "100 74" "500 350" "500 351"; do
  echo "control $t"
  nice -n 10 /tmp/mis327 $t
done
echo "RUN PASS"
