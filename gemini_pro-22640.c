//GEMINI-pro DATASET v1.0 Category: Educational ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a custom data type for a student
typedef struct student {
    char name[50];
    int age;
    float gpa;
} student_t;

// Declare an array of students
student_t students[10];

// Define a function to print the details of a student
void print_student(student_t student) {
    printf("Name: %s\n", student.name);
    printf("Age: %d\n", student.age);
    printf("GPA: %.2f\n", student.gpa);
}

// Define a function to compare two students by their GPA
int compare_students(const void *a, const void *b) {
    student_t *student1 = (student_t *)a;
    student_t *student2 = (student_t *)b;

    if (student1->gpa > student2->gpa) {
        return 1;
    } else if (student1->gpa < student2->gpa) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    // Initialize the array of students
    strcpy(students[0].name, "John Doe");
    students[0].age = 20;
    students[0].gpa = 3.5;

    strcpy(students[1].name, "Jane Smith");
    students[1].age = 21;
    students[1].gpa = 3.8;

    strcpy(students[2].name, "Bob Jones");
    students[2].age = 22;
    students[2].gpa = 3.2;

    // Print the details of each student
    for (int i = 0; i < 3; i++) {
        print_student(students[i]);
        printf("\n");
    }

    // Sort the students by their GPA in descending order
    qsort(students, 3, sizeof(student_t), compare_students);

    // Print the details of the students after sorting
    printf("Students sorted by GPA in descending order:\n");
    for (int i = 0; i < 3; i++) {
        print_student(students[i]);
        printf("\n");
    }

    return 0;
}