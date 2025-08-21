//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

typedef struct {
    int id;
    char name[20];
    float grade;
} Student;

void swap(Student* a, Student* b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

int compare(const void* a, const void* b) {
    const Student* studentA = (const Student*)a;
    const Student* studentB = (const Student*)b;

    if (studentA->grade > studentB->grade) {
        return 1;
    } else if (studentA->grade < studentB->grade) {
        return -1;
    } else {
        return 0;
    }
}

void printStudents(Student students[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d %s %.2f\n", students[i].id, students[i].name, students[i].grade);
    }
}

int main() {
    srand(time(NULL));

    Student students[MAX_SIZE];

    for (int i = 0; i < MAX_SIZE; i++) {
        students[i].id = i;
        sprintf(students[i].name, "Student %d", i);
        students[i].grade = rand() % 101;
    }

    qsort(students, MAX_SIZE, sizeof(Student), compare);

    printf("Sorted by Grade:\n");
    printStudents(students, MAX_SIZE);

    return 0;
}