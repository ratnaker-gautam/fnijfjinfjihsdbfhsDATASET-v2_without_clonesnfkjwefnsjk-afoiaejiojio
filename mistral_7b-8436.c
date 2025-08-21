//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 100000

typedef struct {
    int id;
    char name[50];
} Student;

void strcpy_func(char *dest, const char *src) {
    int i;
    for (i = 0; i < 50 && src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    dest[i] = '\0';
}

void print_students(Student students[]) {
    int i;
    for (i = 0; i < N; i++) {
        printf("Student %d: %s\n", students[i].id, students[i].name);
    }
}

int main() {
    clock_t start, end;
    double elapsed_time;

    Student students[N];

    start = clock();

    for (int i = 0; i < N; i++) {
        students[i].id = i + 1;
        strcpy_func(students[i].name, "Student");
        strcat_func(students[i].name, IntToStr(i + 1));
    }

    end = clock();

    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken: %.6f seconds\n", elapsed_time);

    print_students(students);

    return 0;
}

int IntToStr(int number) {
    int i, sign, len;
    char str[50];

    sign = number < 0 ? -1 : 1;
    number = number * sign;
    len = 1;

    str[0] = '0' + number % 10;
    number /= 10;

    while (number > 0) {
        str[len++] = '0' + number % 10;
        number /= 10;
    }

    if (sign < 0) {
        str[len++] = '-';
    }

    str[len] = '\0';

    for (i = 0; i < (len / 2); i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }

    return len;
}

void strcat_func(char *dest, const char *src) {
    int src_len = strlen(src);
    int dest_len = strlen(dest);

    for (int i = 0; i < src_len; i++) {
        dest[dest_len + i] = src[i];
    }

    dest[dest_len + src_len] = '\0';
}