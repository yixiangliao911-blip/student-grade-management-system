# 分步完成计划

目标：把脚手架补成一个完整、能讲清原理的课程项目。一次只做一步，做完就提交。

## 第 1 步：学号查重（已完成）

在 `add_student` 里补上学号重复检查。遍历已有学生，学号相同就提示并取消。
提交信息：`feat: reject duplicate student id`

## 第 2 步：按学号精确查询（已完成）

实现 `search_by_id`：输入学号，遍历比较，找到打印完整信息，找不到给出提示。
提交信息：`feat: add exact search by student id`

## 第 3 步：按姓名模糊查询（已完成）

实现 `search_by_name`：用 `strstr` 判断姓名是否包含关键词，打印所有匹配结果。
提交信息：`feat: add fuzzy search by name`

## 第 4 步：修改与删除（已完成）

实现 `modify_student` 和 `delete_student`。修改后校验分数范围；删除时把后面的元素前移。两个操作结束都要 `save_data()`。
提交信息：`feat: add modify and delete`

## 第 5 步：选择排序（已完成）

实现 `sort_by_total`：选择排序按总分从高到低排，排完调用 `list_students` 展示。
提交信息：`feat: sort students by total score`

## 第 6 步：统计（已完成）

实现 `show_statistics`：平均总分、最高分、最低分、及格率（总分 >= 180）。
提交信息：`feat: add score statistics`

## 第 7 步：测试与文档（已完成）

给每个功能准备 2-3 组测试输入（正常、边界、非法输入），把结果写进 README 的功能清单，全部打勾。
提交信息：`test: add manual test cases and finish README`

## 完成标准

- 能向别人讲清：数据怎么存、排序怎么排、查询怎么查、非法输入怎么处理。
- README 功能清单全部勾选，编译运行步骤在自己电脑上验证过。
