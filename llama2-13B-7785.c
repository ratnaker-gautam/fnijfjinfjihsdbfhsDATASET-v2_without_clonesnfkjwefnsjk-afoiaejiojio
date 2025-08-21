//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 256
#define MAX_GRADE_LENGTH 10

// Structure to store student information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char grade[MAX_GRADE_LENGTH];
} student_t;

// Function to get student information
void get_student_info(student_t *student) {
    printf("What is your name? ");
    fgets(student->name, MAX_NAME_LENGTH, stdin);
    printf("What is your grade? ");
    fgets(student->grade, MAX_GRADE_LENGTH, stdin);
}

// Function to print student information
void print_student_info(student_t *student) {
    printf("Name: %s\nGrade: %s\n", student->name, student->grade);
}

// Function to calculate the average grade
double calculate_average(student_t *student) {
    double grade = atof(student->grade);
    return grade / 10;
}

int main() {
    student_t student;

    // Get student information
    get_student_info(&student);

    // Print student information
    print_student_info(&student);

    // Calculate the average grade
    double average = calculate_average(&student);

    // Print the average grade
    printf("Average grade: %f\n", average);

    return 0;
}