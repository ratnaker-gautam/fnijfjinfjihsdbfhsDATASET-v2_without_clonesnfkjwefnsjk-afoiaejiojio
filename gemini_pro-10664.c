//GEMINI-pro DATASET v1.0 Category: Educational ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to represent a student
typedef struct student {
    char name[50];
    int age;
    float gpa;
} student;

// Define a function to print the details of a student
void print_student(student *s) {
    printf("Name: %s\n", s->name);
    printf("Age: %d\n", s->age);
    printf("GPA: %.2f\n", s->gpa);
}

// Define a function to compare two students by their GPA
int compare_students(const void *a, const void *b) {
    student *s1 = (student *)a;
    student *s2 = (student *)b;

    if (s1->gpa > s2->gpa) {
        return 1;
    } else if (s1->gpa < s2->gpa) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    // Create an array of students
    student students[] = {
        {"Alice", 20, 3.5},  // Initialize the first student
        {"Bob", 21, 3.8},   // Initialize the second student
        {"Carol", 22, 3.2},  // Initialize the third student
        {"Dave", 23, 3.9},   // Initialize the fourth student
        {"Eve", 24, 3.1}    // Initialize the fifth student
    };

    // Print the details of each student before sorting
    printf("Unsorted students:\n");
    for (int i = 0; i < sizeof(students) / sizeof(students[0]); i++) {
        print_student(&students[i]);
        printf("\n");
    }

    // Sort the array of students by their GPA in descending order
    qsort(students, sizeof(students) / sizeof(students[0]), sizeof(student), compare_students);

    // Print the details of each student after sorting
    printf("\nSorted students:\n");
    for (int i = 0; i < sizeof(students) / sizeof(students[0]); i++) {
        print_student(&students[i]);
        printf("\n");
    }

    return 0;
}