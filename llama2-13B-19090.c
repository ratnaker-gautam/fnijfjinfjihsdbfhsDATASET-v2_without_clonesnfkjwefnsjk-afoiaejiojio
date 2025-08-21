//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 20
#define MAX_GRADE_LENGTH 5
#define MAX_STUDENT_COUNT 10

// Structure to store student information
typedef struct {
    char name[MAX_NAME_LENGTH];
    int grade[MAX_GRADE_LENGTH];
} Student;

// Function to print student information
void print_student(Student *student) {
    printf("Name: %s\nGrade: ", student->name);
    for (int i = 0; i < MAX_GRADE_LENGTH; i++) {
        printf("%d ", student->grade[i]);
    }
    printf("\n");
}

// Function to calculate the average grade
double calculate_average(Student *students, int student_count) {
    double total_grade = 0;
    for (int i = 0; i < student_count; i++) {
        total_grade += students[i].grade[0];
    }
    return total_grade / student_count;
}

// Function to display the average grade
void display_average(double average) {
    printf("Average grade: %f\n", average);
}

int main() {
    // Create an array of Student structures
    Student students[MAX_STUDENT_COUNT] = {
        {"Alice", {90, 85, 76}},
        {"Bob", {80, 95, 88}},
        {"Charlie", {70, 60, 80}},
        {"David", {90, 80, 85}},
        {"Eve", {85, 75, 90}},
    };

    // Print the student information
    for (int i = 0; i < MAX_STUDENT_COUNT; i++) {
        print_student(&students[i]);
    }

    // Calculate the average grade
    double average = calculate_average(students, MAX_STUDENT_COUNT);

    // Display the average grade
    display_average(average);

    return 0;
}