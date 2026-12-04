/*
 * 学生成绩管理系统（学习脚手架）
 *
 * 已实现：菜单主循环、文件加载/保存、添加成绩、列出成绩。
 * 待完成：查询（精确/模糊）、修改、删除、排序、统计。
 * 每个待完成函数里都有 TODO 提示，按 docs/learning-plan.md 的顺序补。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 500
#define DATA_FILE "data.txt"

typedef struct {
    char id[20];      /* 学号 */
    char name[30];    /* 姓名 */
    int chinese;      /* 语文 */
    int math;         /* 数学 */
    int english;      /* 英语 */
} Student;

static Student students[MAX_STUDENTS];
static int count = 0;

static int total_score(const Student *s) {
    return s->chinese + s->math + s->english;
}

/* 从文件加载数据。文件不存在时从空数据开始，不报错。 */
static void load_data(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        return;
    }
    Student s;
    while (count < MAX_STUDENTS &&
           fscanf(fp, "%19s %29s %d %d %d", s.id, s.name,
                  &s.chinese, &s.math, &s.english) == 5) {
        students[count++] = s;
    }
    fclose(fp);
}

/* 把全部数据写回文件。 */
static void save_data(void) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("无法打开数据文件保存。\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s %s %d %d %d\n", students[i].id, students[i].name,
                students[i].chinese, students[i].math, students[i].english);
    }
    fclose(fp);
}

/* 校验分数是否在 0-100 之间。 */
static int valid_score(int score) {
    return score >= 0 && score <= 100;
}

static void add_student(void) {
    if (count >= MAX_STUDENTS) {
        printf("学生人数已达上限。\n");
        return;
    }
    Student s;
    printf("学号：");
    if (scanf("%19s", s.id) != 1) return;
    printf("姓名：");
    if (scanf("%29s", s.name) != 1) return;
    printf("语文 数学 英语（空格分隔）：");
    if (scanf("%d %d %d", &s.chinese, &s.math, &s.english) != 3) {
        printf("输入格式不对，已取消。\n");
        return;
    }
    if (!valid_score(s.chinese) || !valid_score(s.math) || !valid_score(s.english)) {
        printf("分数必须在 0-100 之间，已取消。\n");
        return;
    }
    /* 检查学号是否重复：遍历已有学生，学号相同则提示并取消添加。 */
    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].id, s.id) == 0) {
            printf("学号已存在，添加取消。\n");
            return;
        }
    }
    students[count++] = s;
    save_data();
    printf("添加成功。\n");
}

static void list_students(void) {
    if (count == 0) {
        printf("暂无数据。\n");
        return;
    }
    printf("%-12s %-10s %6s %6s %6s %6s\n", "学号", "姓名", "语文", "数学", "英语", "总分");
    for (int i = 0; i < count; i++) {
        printf("%-12s %-10s %6d %6d %6d %6d\n", students[i].id, students[i].name,
               students[i].chinese, students[i].math, students[i].english,
               total_score(&students[i]));
    }
}

/* 按学号精确查询：遍历数组用 strcmp 比较 id，找到打印完整信息，找不到给出提示。 */
static void search_by_id(void) {
    char id[20];
    printf("要查询的学号：");
    if (scanf("%19s", id) != 1) return;
    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].id, id) == 0) {
            printf("%-12s %-10s %6s %6s %6s %6s\n", "学号", "姓名", "语文", "数学", "英语", "总分");
            printf("%-12s %-10s %6d %6d %6d %6d\n", students[i].id, students[i].name,
                   students[i].chinese, students[i].math, students[i].english,
                   total_score(&students[i]));
            return;
        }
    }
    printf("未找到学号为 %s 的学生。\n", id);
}

/* 按姓名模糊查询：用 strstr 判断姓名是否包含关键词，打印所有匹配结果。 */
static void search_by_name(void) {
    char keyword[30];
    printf("姓名关键词：");
    if (scanf("%29s", keyword) != 1) return;
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strstr(students[i].name, keyword) != NULL) {
            if (found == 0) {
                printf("%-12s %-10s %6s %6s %6s %6s\n", "学号", "姓名", "语文", "数学", "英语", "总分");
            }
            printf("%-12s %-10s %6d %6d %6d %6d\n", students[i].id, students[i].name,
                   students[i].chinese, students[i].math, students[i].english,
                   total_score(&students[i]));
            found++;
        }
    }
    if (found == 0) {
        printf("未找到姓名包含“%s”的学生。\n", keyword);
    } else {
        printf("共找到 %d 名学生。\n", found);
    }
}

/* 按学号找下标：找到返回下标，找不到返回 -1。修改和删除共用。 */
static int find_by_id(const char *id) {
    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

/* 修改成绩：先按学号找到学生，再重新输入三科分数并校验范围，最后 save_data()。 */
static void modify_student(void) {
    char id[20];
    printf("要修改的学号：");
    if (scanf("%19s", id) != 1) return;
    int idx = find_by_id(id);
    if (idx < 0) {
        printf("未找到学号为 %s 的学生。\n", id);
        return;
    }
    printf("当前成绩：语文 %d 数学 %d 英语 %d\n",
           students[idx].chinese, students[idx].math, students[idx].english);
    int chinese, math, english;
    printf("新的语文 数学 英语（空格分隔）：");
    if (scanf("%d %d %d", &chinese, &math, &english) != 3) {
        printf("输入格式不对，已取消。\n");
        return;
    }
    if (!valid_score(chinese) || !valid_score(math) || !valid_score(english)) {
        printf("分数必须在 0-100 之间，已取消。\n");
        return;
    }
    students[idx].chinese = chinese;
    students[idx].math = math;
    students[idx].english = english;
    save_data();
    printf("修改成功。\n");
}

/* 删除成绩：找到下标后，把后面的元素依次前移覆盖，count--，最后 save_data()。 */
static void delete_student(void) {
    char id[20];
    printf("要删除的学号：");
    if (scanf("%19s", id) != 1) return;
    int idx = find_by_id(id);
    if (idx < 0) {
        printf("未找到学号为 %s 的学生。\n", id);
        return;
    }
    for (int i = idx; i < count - 1; i++) {
        students[i] = students[i + 1];
    }
    count--;
    save_data();
    printf("删除成功。\n");
}

/* 按总分从高到低排序（选择排序）：每轮找出剩余元素中总分最高者，与本轮位置交换。 */
static void sort_by_total(void) {
    if (count == 0) {
        printf("暂无数据。\n");
        return;
    }
    for (int i = 0; i < count - 1; i++) {
        int max_idx = i;
        for (int j = i + 1; j < count; j++) {
            if (total_score(&students[j]) > total_score(&students[max_idx])) {
                max_idx = j;
            }
        }
        if (max_idx != i) {
            Student tmp = students[i];
            students[i] = students[max_idx];
            students[max_idx] = tmp;
        }
    }
    save_data();
    printf("已按总分从高到低排序：\n");
    list_students();
}

/* 统计：平均总分、各科平均分、最高/最低总分（及对应学生）、及格率（总分 >= 180）。 */
static void show_statistics(void) {
    if (count == 0) {
        printf("暂无数据。\n");
        return;
    }
    int sum_total = 0, sum_chinese = 0, sum_math = 0, sum_english = 0;
    int max_idx = 0, min_idx = 0, pass_count = 0;
    for (int i = 0; i < count; i++) {
        int total = total_score(&students[i]);
        sum_total += total;
        sum_chinese += students[i].chinese;
        sum_math += students[i].math;
        sum_english += students[i].english;
        if (total > total_score(&students[max_idx])) max_idx = i;
        if (total < total_score(&students[min_idx])) min_idx = i;
        if (total >= 180) pass_count++;
    }
    printf("学生人数：%d\n", count);
    printf("平均总分：%.2f\n", (double)sum_total / count);
    printf("各科平均分：语文 %.2f 数学 %.2f 英语 %.2f\n",
           (double)sum_chinese / count, (double)sum_math / count,
           (double)sum_english / count);
    printf("最高总分：%d（%s %s）\n", total_score(&students[max_idx]),
           students[max_idx].id, students[max_idx].name);
    printf("最低总分：%d（%s %s）\n", total_score(&students[min_idx]),
           students[min_idx].id, students[min_idx].name);
    printf("及格人数（总分 >= 180）：%d，及格率：%.1f%%\n",
           pass_count, 100.0 * pass_count / count);
}

static void print_menu(void) {
    printf("\n===== 学生成绩管理系统 =====\n");
    printf("1. 添加成绩\n");
    printf("2. 列出全部成绩\n");
    printf("3. 按学号查询\n");
    printf("4. 按姓名模糊查询\n");
    printf("5. 修改成绩\n");
    printf("6. 删除成绩\n");
    printf("7. 按总分排序\n");
    printf("8. 成绩统计\n");
    printf("0. 退出\n");
    printf("请选择：");
}

int main(void) {
    load_data();
    int choice;
    for (;;) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            /* 输入了非数字：清掉这一行，重新显示菜单。 */
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("请输入数字选项。\n");
            continue;
        }
        switch (choice) {
            case 1: add_student(); break;
            case 2: list_students(); break;
            case 3: search_by_id(); break;
            case 4: search_by_name(); break;
            case 5: modify_student(); break;
            case 6: delete_student(); break;
            case 7: sort_by_total(); break;
            case 8: show_statistics(); break;
            case 0:
                save_data();
                printf("已保存，再见。\n");
                return 0;
            default:
                printf("选项不存在。\n");
                break;
        }
    }
}
