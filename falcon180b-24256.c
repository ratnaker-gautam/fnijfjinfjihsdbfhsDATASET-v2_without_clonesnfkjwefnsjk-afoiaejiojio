//Falcon-180B DATASET v1.0 Category: Sorting ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define a struct to store student data
typedef struct student {
    char name[50];
    int age;
    float gpa;
} Student;

// Function to compare two students based on their GPA, in descending order
int compare_gpa(const void *a, const void *b) {
    const Student *student_a = a;
    const Student *student_b = b;

    if (student_a->gpa > student_b->gpa) {
        return -1;
    } else if (student_a->gpa < student_b->gpa) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the name and GPA of a student
void print_student(const Student *student) {
    printf("%s: %.2f\n", student->name, student->gpa);
}

int main() {
    // Initialize an array of students
    Student students[] = {
        {"Alice", 20, 3.8},
        {"Bob", 22, 3.6},
        {"Charlie", 21, 4.0},
        {"David", 19, 3.9},
        {"Eve", 23, 3.5}
    };

    // Sort the students by GPA in descending order
    qsort(students, sizeof(students) / sizeof(Student), sizeof(Student), compare_gpa);

    // Print the sorted list of students
    printf("Sorted by GPA in descending order:\n");
    for (int i = 0; i < sizeof(students) / sizeof(Student); i++) {
        print_student(&students[i]);
    }

    return 0;
}