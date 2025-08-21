//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a student
typedef struct student {
    char name[50];
    int age;
    float gpa;
} student_t;

// Function to compare two students based on their names
int compare_students_by_name(const void *a, const void *b) {
    student_t *student1 = (student_t *)a;
    student_t *student2 = (student_t *)b;
    return strcmp(student1->name, student2->name);
}

// Function to compare two students based on their ages
int compare_students_by_age(const void *a, const void *b) {
    student_t *student1 = (student_t *)a;
    student_t *student2 = (student_t *)b;
    return student1->age - student2->age;
}

// Function to compare two students based on their GPAs
int compare_students_by_gpa(const void *a, const void *b) {
    student_t *student1 = (student_t *)a;
    student_t *student2 = (student_t *)b;
    return student1->gpa - student2->gpa;
}

// Function to print the details of a student
void print_student(student_t *student) {
    printf("Name: %s\n", student->name);
    printf("Age: %d\n", student->age);
    printf("GPA: %.2f\n", student->gpa);
}

// Main function
int main() {
    // Array of students
    student_t students[] = {
        {"Alice", 20, 3.8},
        {"Bob", 21, 3.5},
        {"Charlie", 22, 3.2},
        {"Dave", 23, 3.0},
        {"Eve", 24, 2.8},
    };

    // Number of students
    int num_students = sizeof(students) / sizeof(students[0]);

    // Sort the students by name
    qsort(students, num_students, sizeof(student_t), compare_students_by_name);

    // Print the sorted students
    printf("Students sorted by name:\n");
    for (int i = 0; i < num_students; i++) {
        print_student(&students[i]);
        printf("\n");
    }

    // Sort the students by age
    qsort(students, num_students, sizeof(student_t), compare_students_by_age);

    // Print the sorted students
    printf("Students sorted by age:\n");
    for (int i = 0; i < num_students; i++) {
        print_student(&students[i]);
        printf("\n");
    }

    // Sort the students by GPA
    qsort(students, num_students, sizeof(student_t), compare_students_by_gpa);

    // Print the sorted students
    printf("Students sorted by GPA:\n");
    for (int i = 0; i < num_students; i++) {
        print_student(&students[i]);
        printf("\n");
    }

    return 0;
}