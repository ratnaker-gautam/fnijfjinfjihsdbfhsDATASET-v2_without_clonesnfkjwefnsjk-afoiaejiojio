//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 25
#define MAX_GRADE_LENGTH 10

// Structure to hold student information
typedef struct {
    char name[MAX_NAME_LENGTH];
    int grade[MAX_GRADE_LENGTH];
} student_t;

// Function to print a message
void print_message(const char* message) {
    printf("%s\n", message);
}

// Function to get student information
student_t get_student_info() {
    char name[MAX_NAME_LENGTH];
    int grade[MAX_GRADE_LENGTH];

    printf("Enter your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);

    printf("Enter your grade: ");
    scanf("%d%*c", grade);

    return (student_t) {name, grade};
}

// Function to print student information
void print_student_info(student_t student) {
    printf("Name: %s\nGrade: %d\n", student.name, student.grade);
}

int main() {
    srand(time(NULL));

    // Create a list of students
    student_t students[5];

    for (int i = 0; i < 5; i++) {
        students[i] = get_student_info();
    }

    // Print the list of students
    for (int i = 0; i < 5; i++) {
        print_student_info(students[i]);
    }

    // Add some random grades
    for (int i = 0; i < 5; i++) {
        students[i].grade[rand() % 10] = rand() % 100;
    }

    // Print the updated list of students
    for (int i = 0; i < 5; i++) {
        print_student_info(students[i]);
    }

    return 0;
}