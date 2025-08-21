//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LEN 25
#define MAX_AGE 100
#define MAX_GPA 4.0

// Structure to hold student data
typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    double gpa;
} student_t;

// Function to print a student's information in a satisfied style
void print_student(student_t *stud);

int main() {
    // Create an array of student structures
    student_t students[5] = {
        {"Alice", 25, 3.8},
        {"Bob", 30, 4.2},
        {"Charlie", 20, 3.5},
        {"David", 35, 4.0},
        {"Eve", 28, 3.9}
    };

    // Print each student's information in a satisfied style
    for (int i = 0; i < 5; i++) {
        print_student(students + i);
    }

    return 0;
}

// Function to print a student's information in a satisfied style
void print_student(student_t *stud) {
    // Print the student's name in bold
    printf("{\033[32m%s\033[0m} ", stud->name);

    // Print the student's age in a happy font
    printf("{\033[33m%d\033[0m} years young!", stud->age);

    // Print the student's GPA in a satisfied font
    printf("{\033[34m%.2f\033[0m} GPA!", stud->gpa);

    // Print a satisfied message
    printf("{\033[35mWay to go, %s! You're doing great!\033[0m}\n", stud->name);
}