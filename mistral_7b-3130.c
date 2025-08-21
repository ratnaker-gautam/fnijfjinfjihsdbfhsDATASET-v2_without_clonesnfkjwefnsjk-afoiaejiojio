//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SIZE 100
#define TRUE 1
#define FALSE 0

typedef struct {
    int id;
    char name[MAX_SIZE];
} Student;

void swap(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

bool is_valid_id(int id) {
    if (id < 0 || id > MAX_SIZE) {
        return FALSE;
    }
    return TRUE;
}

void print_student(Student student) {
    printf("ID: %d, Name: %s\n", student.id, student.name);
}

void read_student(Student *student) {
    printf("Enter ID: ");
    scanf("%d", &student->id);
    if (!is_valid_id(student->id)) {
        printf("Invalid ID. Please try again.\n");
        exit(EXIT_FAILURE);
    }

    printf("Enter Name: ");
    fgets(student->name, MAX_SIZE, stdin);
    student->name[strcspn(student->name, "\n")] = '\0';
}

void sort_students(Student students[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (students[i].id > students[j].id) {
                swap(&students[i], &students[j]);
            }
        }
    }
}

int main() {
    int size;
    printf("Enter number of students: ");
    scanf("%d", &size);

    if (size > MAX_SIZE) {
        printf("Invalid number of students. Please try again.\n");
        exit(EXIT_FAILURE);
    }

    Student students[size];

    for (int i = 0; i < size; i++) {
        read_student(&students[i]);
    }

    sort_students(students, size);

    printf("\nSorted Students:\n");
    for (int i = 0; i < size; i++) {
        print_student(students[i]);
    }

    return EXIT_SUCCESS;
}