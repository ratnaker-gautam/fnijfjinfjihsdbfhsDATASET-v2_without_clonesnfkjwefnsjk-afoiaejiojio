//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 10

typedef struct {
    int id;
    char name[30];
    float gpa;
} Student;

void createStudents(Student students[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        students[i].id = i + 1;
        strcpy(students[i].name, "Student");
        students[i].gpa = rand() % 5 + 2.5;
    }
}

int main() {
    srand(time(NULL));
    Student students[SIZE];

    printf("Welcome to the Surprising C Course!\n");
    printf("In this lesson, we will create a list of students with random GPAs and surprise you with their grades!\n");

    createStudents(students, SIZE);

    printf("\nList of students before surprise:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d. %s\tGPA: %.1f\n", students[i].id, students[i].name, students[i].gpa);
    }

    printf("\nGet ready for a surprise!\n");

    for (int i = 0; i < SIZE; i++) {
        if (students[i].gpa > 3.5) {
            float delta = rand() % 1 + 0.5;
            students[i].gpa += delta;
        }
    }

    printf("\nList of students after surprise:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d. %s\tGPA: %.1f\n", students[i].id, students[i].name, students[i].gpa);
    }

    return 0;
}