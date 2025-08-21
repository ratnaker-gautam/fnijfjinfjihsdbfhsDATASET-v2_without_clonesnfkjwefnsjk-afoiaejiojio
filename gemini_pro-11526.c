//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a student's information
typedef struct student {
    int roll_no;
    char name[50];
    float marks;
} student;

// Function to compare two students based on their roll numbers
int compare_roll_no(const void *a, const void *b) {
    const student *student1 = (const student *)a;
    const student *student2 = (const student *)b;
    return (student1->roll_no - student2->roll_no);
}

// Function to compare two students based on their names
int compare_name(const void *a, const void *b) {
    const student *student1 = (const student *)a;
    const student *student2 = (const student *)b;
    return strcmp(student1->name, student2->name);
}

// Function to compare two students based on their marks
int compare_marks(const void *a, const void *b) {
    const student *student1 = (const student *)a;
    const student *student2 = (const student *)b;
    return (student1->marks - student2->marks);
}

// Function to print the student's information
void print_student(const student *student) {
    printf("Roll No: %d\n", student->roll_no);
    printf("Name: %s\n", student->name);
    printf("Marks: %.2f\n\n", student->marks);
}

// Function to sort the students based on a given criteria
void sort_students(student *students, int num_students, int criteria) {
    // Sort the students based on the specified criteria
    switch (criteria) {
        case 1:
            qsort(students, num_students, sizeof(student), compare_roll_no);
            break;
        case 2:
            qsort(students, num_students, sizeof(student), compare_name);
            break;
        case 3:
            qsort(students, num_students, sizeof(student), compare_marks);
            break;
    }
}

// Function to print the sorted students
void print_sorted_students(const student *students, int num_students) {
    for (int i = 0; i < num_students; i++) {
        print_student(&students[i]);
    }
}

int main() {
    // Array of students
    student students[] = {
        {1, "John Doe", 85.0},
        {2, "Jane Smith", 90.0},
        {3, "Michael Jones", 88.0},
        {4, "Sarah Williams", 92.0},
        {5, "David Brown", 86.0}
    };

    // Number of students
    int num_students = sizeof(students) / sizeof(student);

    // Sort the students based on roll numbers
    sort_students(students, num_students, 1);

    // Print the sorted students
    printf("Students sorted by roll numbers:\n");
    print_sorted_students(students, num_students);

    // Sort the students based on names
    sort_students(students, num_students, 2);

    // Print the sorted students
    printf("Students sorted by names:\n");
    print_sorted_students(students, num_students);

    // Sort the students based on marks
    sort_students(students, num_students, 3);

    // Print the sorted students
    printf("Students sorted by marks:\n");
    print_sorted_students(students, num_students);

    return 0;
}