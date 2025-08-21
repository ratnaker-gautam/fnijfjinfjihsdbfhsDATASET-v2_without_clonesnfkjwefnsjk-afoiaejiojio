//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[20];
} Student;

void swap(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

void print_students(Student students[MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("Student %d: %s (ID: %d)\n", i + 1, students[i].name, students[i].id);
    }
}

void quick_sort_students(Student students[MAX_SIZE], int left, int right) {
    int i = left, j = right;
    Student pivot = students[(left + right) / 2];

    while (i <= j) {
        while (strcmp(students[i].name, pivot.name) < 0) {
            i++;
        }

        while (strcmp(students[j].name, pivot.name) > 0) {
            j--;
        }

        if (i <= j) {
            swap(&students[i], &students[j]);
            i++;
            j--;
        }
    }

    if (left < j) {
        quick_sort_students(students, left, j);
    }

    if (i < right) {
        quick_sort_students(students, i, right);
    }
}

int main() {
    srand(time(NULL));

    Student students[MAX_SIZE];

    printf("Welcome to the Exciting Student Sorting Adventure!\n");

    for (int i = 0; i < MAX_SIZE; i++) {
        students[i].id = rand() % 100 + 1;
        int len = rand() % 15 + 5;
        students[i].name[len] = '\0';

        for (int j = 0; j < len; j++) {
            students[i].name[j] = 'A' + (rand() % 26);
        }

        printf("Student %d: %s (ID: %d) added to the list!\n", i + 1, students[i].name, students[i].id);
    }

    printf("Before sorting:\n");
    print_students(students);

    quick_sort_students(students, 0, MAX_SIZE - 1);

    printf("\nAfter sorting:\n");
    print_students(students);

    return 0;
}