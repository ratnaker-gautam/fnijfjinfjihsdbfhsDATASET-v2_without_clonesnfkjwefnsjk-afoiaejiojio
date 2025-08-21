//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: automated
#include <stdio.h>
#include <stdlib.h>

// Structure to store a student's data
typedef struct student {
    char name[50];
    int roll_no;
    float marks;
} student;

// Function to compare two students based on their marks
int compare_marks(const void *a, const void *b) {
    student *student1 = (student *)a;
    student *student2 = (student *)b;
    return (int)(student1->marks - student2->marks);
}

// Function to compare two students based on their roll numbers
int compare_roll_no(const void *a, const void *b) {
    student *student1 = (student *)a;
    student *student2 = (student *)b;
    return student1->roll_no - student2->roll_no;
}

// Function to print the data of a student
void print_student(student *student) {
    printf("%s %d %.2f\n", student->name, student->roll_no, student->marks);
}

// Main function
int main() {
    // Create an array of students
    student students[] = {
        {"Alice", 1, 85.0},
        {"Bob", 2, 90.0},
        {"Carol", 3, 75.0},
        {"Dave", 4, 80.0},
        {"Eve", 5, 95.0},
    };

    // Get the number of students
    int num_students = sizeof(students) / sizeof(students[0]);

    // Sort the students based on their marks
    qsort(students, num_students, sizeof(student), compare_marks);

    // Print the sorted students
    printf("Students sorted by marks:\n");
    for (int i = 0; i < num_students; i++) {
        print_student(&students[i]);
    }

    // Sort the students based on their roll numbers
    qsort(students, num_students, sizeof(student), compare_roll_no);

    // Print the sorted students
    printf("Students sorted by roll numbers:\n");
    for (int i = 0; i < num_students; i++) {
        print_student(&students[i]);
    }

    return 0;
}