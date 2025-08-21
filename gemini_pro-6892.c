//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom type to represent a student record
typedef struct {
    char name[50];
    int age;
    float gpa;
} Student;

// Function to compare two students by name
int compare_students_by_name(const void *a, const void *b) {
    const Student *student_a = (const Student *)a;
    const Student *student_b = (const Student *)b;
    return strcmp(student_a->name, student_b->name);
}

// Function to compare two students by age
int compare_students_by_age(const void *a, const void *b) {
    const Student *student_a = (const Student *)a;
    const Student *student_b = (const Student *)b;
    return student_a->age - student_b->age;
}

// Function to compare two students by GPA
int compare_students_by_gpa(const void *a, const void *b) {
    const Student *student_a = (const Student *)a;
    const Student *student_b = (const Student *)b;
    return student_b->gpa - student_a->gpa; // Descending order
}

int main() {
    // Create an array of students
    Student students[] = {
        {"John Doe", 20, 3.5},
        {"Jane Smith", 21, 3.7},
        {"Michael Jones", 19, 3.2},
        {"Sarah Miller", 22, 3.9},
        {"David Brown", 20, 3.6}
    };
    const int num_students = sizeof(students) / sizeof(Student);

    // Sort the students by name
    qsort(students, num_students, sizeof(Student), compare_students_by_name);

    // Print the sorted students by name
    printf("Students sorted by name:\n");
    for (int i = 0; i < num_students; i++) {
        printf("%s\n", students[i].name);
    }

    // Sort the students by age
    qsort(students, num_students, sizeof(Student), compare_students_by_age);

    // Print the sorted students by age
    printf("\nStudents sorted by age:\n");
    for (int i = 0; i < num_students; i++) {
        printf("%s (%d)\n", students[i].name, students[i].age);
    }

    // Sort the students by GPA (descending order)
    qsort(students, num_students, sizeof(Student), compare_students_by_gpa);

    // Print the sorted students by GPA (descending order)
    printf("\nStudents sorted by GPA (descending order):\n");
    for (int i = 0; i < num_students; i++) {
        printf("%s (%.2f)\n", students[i].name, students[i].gpa);
    }

    return 0;
}