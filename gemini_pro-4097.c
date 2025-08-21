//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Define a custom data type to represent a student's information
typedef struct {
    char name[30];
    int age;
    double gpa;
} student_t;

// Define a comparison function for sorting students by age
int compare_by_age(const void *a, const void *b) {
    const student_t *student1 = (const student_t *)a;
    const student_t *student2 = (const student_t *)b;

    return student1->age - student2->age;
}

// Define a comparison function for sorting students by GPA
int compare_by_gpa(const void *a, const void *b) {
    const student_t *student1 = (const student_t *)a;
    const student_t *student2 = (const student_t *)b;

    return student1->gpa - student2->gpa;
}

// Main program
int main() {
    // Initialize an array of students
    student_t students[] = {
        {"Alice", 20, 3.8},
        {"Bob", 22, 3.5},
        {"Carol", 21, 3.9},
        {"Dave", 19, 3.7},
    };

    // Get the number of students
    int num_students = sizeof(students) / sizeof(student_t);

    // Sort the students by age
    qsort(students, num_students, sizeof(student_t), compare_by_age);

    // Print the sorted students by age
    printf("Students sorted by age:\n");
    for (int i = 0; i < num_students; i++) {
        printf("%s (%d, %.2f)\n", students[i].name, students[i].age, students[i].gpa);
    }

    // Sort the students by GPA
    qsort(students, num_students, sizeof(student_t), compare_by_gpa);

    // Print the sorted students by GPA
    printf("\nStudents sorted by GPA:\n");
    for (int i = 0; i < num_students; i++) {
        printf("%s (%d, %.2f)\n", students[i].name, students[i].age, students[i].gpa);
    }

    return 0;
}