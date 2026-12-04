# 学生成绩管理系统（C 语言课程项目）

一个用 C 语言实现的学生成绩管理小程序，用来练习结构体数组、文件读写、排序与查找。

## 功能清单

- [x] 程序菜单与主循环
- [x] 从文件加载成绩数据（`data.txt`）
- [x] 添加学生成绩
- [x] 学号重复检查（重复学号拒绝添加）
- [x] 列出全部成绩
- [x] 按学号精确查询
- [x] 按姓名模糊查询
- [x] 修改成绩
- [x] 删除成绩
- [x] 按总分排序（选择排序）
- [x] 统计平均分与及格率

全部功能已完成，开发过程按 `docs/learning-plan.md` 分七步推进，每步一次提交，可在提交历史中查看。

## 编译与运行

```bash
gcc -Wall -Wextra -std=c11 -o grade_system src/main.c
./grade_system
```

Windows 下可用 MinGW 或 Visual Studio 打开 `src/main.c` 编译运行。

## 数据格式

`data.txt` 每行一条记录：`学号 姓名 语文 数学 英语`，例如：

```text
2026001 张三 88 92 85
2026002 李四 76 81 90
```

## 目录结构

```text
src/main.c              主程序
tests/smoke_test.sh     编译与冒烟测试脚本
tests/run_all_tests.sh  全量回归测试（20 项检查）
docs/learning-plan.md   分步完成计划
docs/test-cases.md      测试用例与结果
```

## 测试

```bash
bash tests/run_all_tests.sh   # 全量回归测试：正常、边界、非法输入
bash tests/smoke_test.sh      # 冒烟测试：编译 + 添加 + 列出
```

## 学习记录

每完成一个功能就提交一次代码，提交信息写清做了什么，例如 `feat: add exact search by student id`。
