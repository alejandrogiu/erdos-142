#!/bin/sh
# Published small cases (Elsholtz-Roth, arXiv:2611.40206, Prop. 7.2) recomputed with bfs.
set -e
B=./reducible/bfs
expect() { # description, expected substring, command...
  d=$1; want=$2; shift 2
  out=$("$@")
  case "$out" in *"$want"*) echo "OK  $d";; *) echo "FAIL $d"; echo "$out" | tail -n 3; exit 1;; esac
}
expect "M(5,2) <= 10, third point off the line"   "NONE" $B 5,5 11 0 5 1
expect "M(5,2) <= 10, third point (2,0)"          "NONE" $B 5,5 11 0 5 10
expect "88000 reducible 10-point sets in (Z/5)^2" "level 10: 88000 sets" $B 5,5 10
expect "M(3,3) >= 9"                              "FOUND size 9" $B 3,3,3 9 0
expect "M(3,3) <= 9"                              "NONE" $B 3,3,3 10 0
expect "M(5,1) = 3"                               "NONE" $B 5 4 0
expect "M(Z/35) <= 18"                            "NONE" $B 35 19 0
expect "M(Z/5 x Z/7) <= 18 (same group)"          "NONE" $B 5,7 19 0
expect "M(4,2) >= 9"                              "FOUND size 9" $B 4,4 9 0
expect "M(4,2) <= 9"                              "NONE" $B 4,4 10 0
expect "M(Z/3 x Z/9) >= 12"                       "FOUND size 12" $B 3,9 12 0
expect "M(Z/3 x Z/9) <= 12"                       "NONE" $B 3,9 13 0
