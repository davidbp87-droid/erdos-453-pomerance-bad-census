#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o census453 census453.c
nice -n 10 ./census453 1000000
gcc -O2 -o verify2 verify2.c
nice -n 10 ./verify2
python3 verify.py
