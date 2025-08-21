//Falcon-180B DATASET v1.0 Category: Database querying ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX 1000

typedef struct {
    int id;
    char name[20];
    float grade;
} Student;

Student students[MAX];

void init() {
    for (int i = 0; i < MAX; ++i) {
        students[i].id = i + 1;
        sprintf(students[i].name, "Student %d", i + 1);
        students[i].grade = rand() % 101;
    }
}

void sort(int (*compare)(const void *, const void *)) {
    qsort(students, MAX, sizeof(Student), compare);
}

int compare_id(const void *a, const void *b) {
    return (*(Student *)a).id - (*(Student *)b).id;
}

int compare_grade(const void *a, const void *b) {
    return (*(Student *)b).grade - (*(Student *)a).grade;
}

int main() {
    srand(time(NULL));
    init();

    printf("Initial data:\n");
    for (int i = 0; i < MAX; ++i) {
        printf("%d. %s - %.2f\n", students[i].id, students[i].name, students[i].grade);
    }

    sort(compare_id);
    printf("\nSorted by ID:\n");
    for (int i = 0; i < MAX; ++i) {
        printf("%d. %s - %.2f\n", students[i].id, students[i].name, students[i].grade);
    }

    sort(compare_grade);
    printf("\nSorted by Grade:\n");
    for (int i = 0; i < MAX; ++i) {
        printf("%d. %s - %.2f\n", students[i].id, students[i].name, students[i].grade);
    }

    return 0;
}