#!/usr/bin/env bash
# 冒烟测试：编译程序，添加一条成绩，列出成绩，退出。
set -euo pipefail
cd "$(dirname "$0")/.."
rm -f data.txt grade_system
gcc -Wall -Wextra -std=c11 -o grade_system src/main.c
printf '1\n2026001\nZhangSan\n88 92 85\n2\n0\n' | ./grade_system > /tmp/grade_smoke_out.txt
grep -q "添加成功" /tmp/grade_smoke_out.txt
grep -q "2026001" /tmp/grade_smoke_out.txt
grep -q "265" /tmp/grade_smoke_out.txt
echo "smoke test passed"
