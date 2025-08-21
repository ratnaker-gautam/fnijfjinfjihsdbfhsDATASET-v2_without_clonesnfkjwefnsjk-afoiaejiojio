//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    float gpa;
} Student;

void addStudent(Student **students, int *count) {
    // Allocate memory for one more student
    *students = realloc(*students, (*count + 1) * sizeof(Student));
    if (*students == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    // Gather student information
    Student *newStudent = &(*students)[*count];
    printf("Enter student's name: ");
    scanf("%49s", newStudent->name);
    printf("Enter student's age: ");
    scanf("%d", &newStudent->age);
    printf("Enter student's GPA: ");
    scanf("%f", &newStudent->gpa);

    (*count)++;
    printf("Student added successfully!\n");
}

void displayStudents(Student *students, int count) {
    if (count == 0) {
        printf("No students to display.\n");
        return;
    }
    printf("\nStudent Records:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Age: %d, GPA: %.2f\n", students[i].name, students[i].age, students[i].gpa);
    }
}

void freeMemory(Student *students) {
    free(students);
}

int main() {
    Student *students = NULL;
    int studentCount = 0;
    int choice;

    while (1) {
        printf("\n--- Student Record System ---\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent(&students, &studentCount);
                break;
            case 2:
                displayStudents(students, studentCount);
                break;
            case 3:
                freeMemory(students);
                printf("Exiting the system. Memory freed. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}