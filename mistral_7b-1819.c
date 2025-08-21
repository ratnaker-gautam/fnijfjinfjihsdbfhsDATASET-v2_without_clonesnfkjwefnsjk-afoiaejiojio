//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define N 100000
#define SIZE 1024
#define BLOCK_SIZE (SIZE / N)

typedef struct {
    int id;
    char name[50];
} Student;

void fillStudents(Student* students) {
    for (int i = 0; i < N; i++) {
        snprintf(students[i].name, sizeof(students[i].name), "Student %d", i + 1);
        students[i].id = i + 1;
    }
}

void printStudents(Student* students) {
    for (int i = 0; i < N; i++) {
        printf("Student %d: %s\n", students[i].id, students[i].name);
    }
}

void mergeStudents(Student* students, int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Student L[n1], R[n2];

    for (i = 0; i < n1; i++)
        L[i] = students[left + i];
    for (j = 0; j < n2; j++)
        R[j] = students[mid + 1 + j];

    i = 0;
    j = 0;
    k = left;
    while (i < n1 && j < n2) {
        if (strcmp(L[i].name, R[j].name) <= 0) {
            students[k] = L[i];
            i++;
        } else {
            students[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        students[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        students[k] = R[j];
        j++;
        k++;
    }
}

void mergeSortStudents(Student* students, int left, int right) {
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;
    mergeSortStudents(students, left, mid);
    mergeSortStudents(students, mid + 1, right);
    mergeStudents(students, left, mid, right);
}

int main() {
    Student* students = malloc(N * sizeof(Student));
    if (!students) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    fillStudents(students);

    clock_t start = clock();
    mergeSortStudents(students, 0, N - 1);
    clock_t end = clock();

    printf("Sorted students:\n");
    printStudents(students);

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("\nSorting time: %.6f seconds\n", time_taken);

    free(students);
    return 0;
}