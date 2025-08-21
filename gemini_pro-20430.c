//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define the data structure for a student
struct Student {
    char name[50];
    int age;
    float gpa;
};

// Define a function to compare two students by their names
int compare_students_by_name(const void *a, const void *b) {
    const struct Student *student1 = a;
    const struct Student *student2 = b;

    return strcmp(student1->name, student2->name);
}

// Define a function to compare two students by their ages
int compare_students_by_age(const void *a, const void *b) {
    const struct Student *student1 = a;
    const struct Student *student2 = b;

    return student1->age - student2->age;
}

// Define a function to compare two students by their GPAs
int compare_students_by_gpa(const void *a, const void *b) {
    const struct Student *student1 = a;
    const struct Student *student2 = b;

    return student1->gpa - student2->gpa;
}

// Define a function to print a student
void print_student(const struct Student *student) {
    printf("Name: %s\n", student->name);
    printf("Age: %d\n", student->age);
    printf("GPA: %.2f\n", student->gpa);
}

int main() {
    // Create an array of students
    struct Student students[] = {
        {"Alice", 20, 3.5},
        {"Bob", 21, 3.8},
        {"Charlie", 22, 3.2},
        {"Dave", 23, 3.9},
        {"Eve", 24, 3.6},
    };

    // Sort the students by their names
    qsort(students, 5, sizeof(struct Student), compare_students_by_name);

    // Print the sorted students
    printf("Sorted by name:\n");
    for (int i = 0; i < 5; i++) {
        print_student(&students[i]);
        printf("\n");
    }

    // Sort the students by their ages
    qsort(students, 5, sizeof(struct Student), compare_students_by_age);

    // Print the sorted students
    printf("\nSorted by age:\n");
    for (int i = 0; i < 5; i++) {
        print_student(&students[i]);
        printf("\n");
    }

    // Sort the students by their GPAs
    qsort(students, 5, sizeof(struct Student), compare_students_by_gpa);

    // Print the sorted students
    printf("\nSorted by GPA:\n");
    for (int i = 0; i < 5; i++) {
        print_student(&students[i]);
        printf("\n");
    }

    return 0;
}