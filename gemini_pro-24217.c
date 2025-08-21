//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of characters in a string
#define MAX_STRING_LENGTH 100

// Define the structure of a student record
typedef struct {
    char name[MAX_STRING_LENGTH];
    int age;
} Student;

// Define the function to compare two students by name
int compare_students_by_name(const void *a, const void *b) {
    const Student *student1 = (const Student *)a;
    const Student *student2 = (const Student *)b;

    return strcmp(student1->name, student2->name);
}

// Define the function to compare two students by age
int compare_students_by_age(const void *a, const void *b) {
    const Student *student1 = (const Student *)a;
    const Student *student2 = (const Student *)b;

    return student1->age - student2->age;
}

// Define the main function
int main() {
    // Create an array of students
    Student students[] = {
        {"Alice", 20},
        {"Bob", 25},
        {"Carol", 30},
        {"Dave", 35},
        {"Eve", 40},
    };

    // Get the number of students
    int num_students = sizeof(students) / sizeof(students[0]);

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
    printf("Students sorted by age:\n");
    for (int i = 0; i < num_students; i++) {
        printf("%s (%d)\n", students[i].name, students[i].age);
    }

    return 0;
}