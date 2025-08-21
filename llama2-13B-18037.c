//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LEN 20
#define MAX_GRADE_LEN 10

// Structure to store student information
typedef struct {
    char name[MAX_NAME_LEN];
    int grade[MAX_GRADE_LEN];
} student_t;

// Function to print a menu for the user to choose an option
void print_menu() {
    printf("Welcome to the student grade book!\n");
    printf("Select an option from the following menu:\n");
    printf("1. Add a new student\n");
    printf("2. View all students\n");
    printf("3. Add a new grade\n");
    printf("4. View all grades\n");
    printf("5. Calculate the average grade\n");
    printf("6. Exit\n");
}

// Function to add a new student
void add_student(student_t *student) {
    printf("Enter the student's name: ");
    fgets(student->name, MAX_NAME_LEN, stdin);
    printf("Enter the student's grade: ");
    scanf("%d", &student->grade[0]);
    student->grade[1] = 0; // Initialize the second grade to 0
}

// Function to view all students
void view_students(student_t *students) {
    int i;
    for (i = 0; i < MAX_GRADE_LEN; i++) {
        printf("%d. %s\n", i + 1, students->name);
    }
}

// Function to add a new grade
void add_grade(student_t *student, int grade) {
    int i;
    for (i = 0; i < MAX_GRADE_LEN; i++) {
        if (student->grade[i] == 0) {
            student->grade[i] = grade;
            break;
        }
    }
}

// Function to view all grades
void view_grades(student_t *students) {
    int i;
    for (i = 0; i < MAX_GRADE_LEN; i++) {
        printf("%d. %d\n", i + 1, students->grade[i]);
    }
}

// Function to calculate the average grade
double calculate_average(student_t *students) {
    int i;
    double sum = 0;
    for (i = 0; i < MAX_GRADE_LEN; i++) {
        sum += students->grade[i];
    }
    return sum / MAX_GRADE_LEN;
}

int main() {
    student_t students[5];
    int choice;

    // Initialize the students array
    for (int i = 0; i < 5; i++) {
        students[i].name[0] = '\0';
        students[i].grade[0] = 0;
    }

    // Loop until the user exits
    while (1) {
        print_menu();
        scanf("%d", &choice);

        // Handle user input
        switch (choice) {
            case 1:
                add_student(students);
                break;
            case 2:
                view_students(students);
                break;
            case 3:
                add_grade(students, 10); // Initialize the first grade to 10
                break;
            case 4:
                view_grades(students);
                break;
            case 5:
                double average = calculate_average(students);
                printf("The average grade is: %f\n", average);
                break;
            case 6:
                exit(0);
                break;
            default:
                printf("Invalid input. Try again.\n");
                break;
        }
    }

    return 0;
}