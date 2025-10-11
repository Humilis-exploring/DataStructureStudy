#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LEN     50

typedef struct {
    char name[NAME_LEN];
    int score;
} Student;

Student students[MAX_STUDENTS];

void quick_sort(int left, int right) {
    if (left >= right) return;
    Student flag = students[left];   // 以第一个元素为基准
    int l = left, r = right;
    int flag_index = left;
    while(l <= r){
        while(l <= r){
            if(students[r].score <= flag.score){
                r--;
            }else{
                students[flag_index] = students[r];
                flag_index = r--;
                break;
            }    
        }    
        while(l <= r){
            if(students[l].score >= flag.score){
                l++;
            }else{
                students[flag_index] = students[l];
                flag_index = l++;
                break;
            }
        }
    }
    students[flag_index] = flag;
    quick_sort(left, flag_index - 1);
    quick_sort(flag_index + 1, right);
}

int main(void) {
    FILE *file = fopen("02_students.txt", "r");
    if (!file) {
        printf("错误：无法打开文件 02_students.txt\n");
        return 1;
    }

    int n;
    fscanf(file, "%d", &n);

    if (n <= 0 || n > MAX_STUDENTS) {
        printf("学生人数无效：%d（应为 1-%d）\n", n, MAX_STUDENTS);
        fclose(file);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        fscanf(file, "%s %d", students[i].name, &students[i].score);
    }
    fclose(file);

    quick_sort(0, n - 1);

    // 输出结果
    printf("\n快速排序后按成绩从高到低排序的学生名单：\n");
    for (int i = 0; i < n; i++) {
        printf("%s %d\n", students[i].name, students[i].score);
    }

    return 0;
}