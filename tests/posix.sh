#!/usr/bin/env bash
set -u
ES="$(cd "$(dirname "$0")/.." && pwd)/build/evil-shell"
cases=(
'echo hello'
'x=hello; echo $x; echo "${x}"; echo $x-suffix'
'echo "a b" c; echo '\''a b'\'' c'
'x="a b"; for i in $x; do echo $i; done'
'x="a b"; for i in "$x"; do echo $i; done'
'set -- a b c; echo $#; echo $1; shift; echo $1'
'echo ${x:-default}; x=; echo ${x:-default}; x=v; echo ${x:-default}'
'x=; echo ${x:=assigned}; echo $x'
'x=abc; echo ${#x}; echo ${x#a}; echo ${x%c}'
'echo $(echo hi)'
'echo `echo hi`'
'echo $((2+3*4))'
'f() { echo $1; }; f x'
'f() { return 3; }; f; echo $?'
'if true; then echo y; fi'
'while false; do :; done; echo done'
'case x in x) echo x;; esac'
$'cat <<EOF\nhello\nEOF'
'echo hi | cat'
'echo hi > f; cat f'
'echo hi 2>&1'
'printf "%s\n" a b'
'true && echo yes || echo no'
'(exit 3); echo $?'
'echo ${undefined}'
'trap "echo bye" EXIT; echo hi'
'eval "echo eval"'
'for i in 1 2; do for j in a b; do echo $i$j; break 2; done; done'
'for i in 1 2; do for j in a b; do echo $i$j; continue 2; done; done'
'exit 3'
'echo a; false; echo $?'
'false | true; echo $?'
'! false; echo $?'
)
fail=0
for c in "${cases[@]}"; do
  d1=$(mktemp -d); d2=$(mktemp -d)
  o1=$(cd "$d1" && timeout 3 "${REF:-/bin/sh}" -c "$c" 2>/dev/null); r1=$?
  o2=$(cd "$d2" && timeout 3 "$ES" -c "$c" 2>/dev/null); r2=$?
  if [[ "$o1" != "$o2" || "$r1" != "$r2" ]]; then
    fail=$((fail+1))
    printf 'DIFF: %q\n  sh:   rc=%s out=%q\n  evil: rc=%s out=%q\n' "$c" "$r1" "$o1" "$r2" "$o2"
  fi
  rm -rf "$d1" "$d2"
done
echo "cases=${#cases[@]} differences=$fail"
