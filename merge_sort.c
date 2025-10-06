#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LEN 50

typedef struct {
    char name[NAME_LEN];
    int score;
} Student;

Student students[MAX_STUDENTS];
Student temp[MAX_STUDENTS];

void merge_sort(int left, int right) {
    Student *a = students;
    for(int size = 1; size <= right - left; size *= 2) {    // 归并分为2个部分排序再合并，size表示每个部分的大小
        for(int i = left; i <= right; i += 2 * size) {
            int mid = i + size - 1;
            int end = (i + 2 * size - 1 < right) ? (i + 2 * size - 1) : right;
            if(mid >= right) {
                mid = right;
            }
            int left_start = i;
            int right_start = mid + 1;
            int k = left_start;

            while(left_start <= mid && right_start <= end) {
                if(a[left_start].score >= a[right_start].score) {
                    temp[k++] = a[left_start++];
                } else {
                    temp[k++] = a[right_start++];
                }
            }
            while(left_start <= mid) {
                temp[k++] = a[left_start++];
            }
            while(right_start <= end) {
                temp[k++] = a[right_start++];
            }
            for(int j = i; j <= end; j++) {
                a[j] = temp[j];
            }
        }
    }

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
        printf("学生人数无效：%d\n", n);
        fclose(file);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        fscanf(file, "%s %d", students[i].name, &students[i].score);
    }
    fclose(file);

    merge_sort(0, n - 1);

    printf("\n归并排序后按成绩从高到低排序的学生名单：\n");
    for (int i = 0; i < n; i++) {
        printf("%s %d\n", students[i].name, students[i].score);
    }

    return 0;
}
