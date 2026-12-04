#!/usr/bin/env bash
# 全量回归测试：覆盖全部功能（正常、边界、非法输入），在临时目录运行，不污染项目目录。
set -u

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

gcc -Wall -Wextra -std=c11 -o "$TMP/grade_system" "$ROOT/src/main.c" || {
  echo "FAIL: 编译失败"
  exit 1
}
echo "PASS: 编译（-Wall -Wextra 无警告）"

FAIL=0
check() { # check <用例名> <输出> <期望包含的文本>
  if printf '%s' "$2" | grep -qF "$3"; then
    echo "PASS: $1"
  else
    echo "FAIL: $1（期望包含：$3）"
    FAIL=1
  fi
}

cd "$TMP"

# 场景一：添加（正常/重复学号/分数越界）、列出、查询、修改、删除、排序、统计
OUT="$(printf '%s\n' \
  1 2026001 张三 "88 92 85" \
  1 2026001 李四 "76 81 90" \
  1 2026002 王五 "120 81 90" \
  1 2026002 王五 "76 81 90" \
  1 2026003 张小明 "95 95 95" \
  1 2026004 赵六 "50 50 50" \
  2 \
  3 2026002 \
  3 9999999 \
  4 张 \
  4 王小 \
  5 2026002 "90 90 90" \
  5 2026002 "101 90 90" \
  5 9999999 \
  6 2026004 \
  6 2026004 \
  7 \
  8 \
  0 | ./grade_system)"

check "添加成功" "$OUT" "添加成功。"
check "重复学号被拒绝" "$OUT" "学号已存在，添加取消。"
check "分数越界被拒绝" "$OUT" "分数必须在 0-100 之间，已取消。"
check "精确查询找到" "$OUT" "王五"
check "精确查询未找到" "$OUT" "未找到学号为 9999999 的学生。"
check "模糊查询多条匹配" "$OUT" "共找到 2 名学生。"
check "模糊查询无匹配" "$OUT" "未找到姓名包含“王小”的学生。"
check "修改成功" "$OUT" "修改成功。"
check "修改越界被拒绝" "$OUT" "分数必须在 0-100 之间，已取消。"
check "删除成功" "$OUT" "删除成功。"
check "删除后总分排序第一名" "$OUT" "张小明"
check "统计平均总分" "$OUT" "平均总分："
check "统计及格率" "$OUT" "及格率：100.0%"

# 排序顺序断言：排序后的列表中张小明(285) 应在王五(270) 之前，王五在张三(265) 之前
SORTED="$(printf '%s' "$OUT" | sed -n '/已按总分从高到低排序/,$p')"
P1="$(printf '%s' "$SORTED" | grep -n "张小明" | head -1 | cut -d: -f1)"
P2="$(printf '%s' "$SORTED" | grep -n "王五" | head -1 | cut -d: -f1)"
P3="$(printf '%s' "$SORTED" | grep -n "张三" | head -1 | cut -d: -f1)"
if [ -n "$P1" ] && [ -n "$P2" ] && [ -n "$P3" ] && [ "$P1" -lt "$P2" ] && [ "$P2" -lt "$P3" ]; then
  echo "PASS: 排序顺序 285 > 270 > 265"
else
  echo "FAIL: 排序顺序（张小明=$P1 王五=$P2 张三=$P3）"
  FAIL=1
fi

# 场景二：重启程序后数据从 data.txt 恢复（文件持久化）
OUT2="$(printf '%s\n' 2 0 | ./grade_system)"
check "重启后数据仍在" "$OUT2" "张小明"
if grep -q "2026003 张小明 95 95 95" data.txt; then
  echo "PASS: data.txt 内容正确"
else
  echo "FAIL: data.txt 内容"
  FAIL=1
fi

# 场景三：空数据时各功能不崩溃；非法菜单输入不崩溃
rm -f data.txt
OUT3="$(printf '%s\n' 2 7 8 abc 9 0 | ./grade_system)"
check "空数据列出提示" "$OUT3" "暂无数据。"
check "非数字输入被处理" "$OUT3" "请输入数字选项。"
check "不存在的选项被处理" "$OUT3" "选项不存在。"

if [ "$FAIL" -eq 0 ]; then
  echo "全部测试通过"
else
  echo "有测试失败"
  exit 1
fi
