//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define constants
#define MAX_STUDENTS 100
#define MAX_SUBJECTS 5
#define MAX_NAME_LENGTH 30

// Structures to hold student data
typedef struct {
    char name[MAX_NAME_LENGTH];
    int rollNumber;
    float marks[MAX_SUBJECTS];
    float average;
    char grade;
} Student;

// Function to calculate average and grade of a student
void calculateAverageAndGrade(Student *student) {
    float sum = 0;
    for(int i = 0; i < MAX_SUBJECTS; i++) {
        sum += student->marks[i];
    }
    student->average = sum / MAX_SUBJECTS;

    // Assigning grades based on average
    if (student->average >= 90) {
        student->grade = 'A';
    } else if (student->average >= 80) {
        student->grade = 'B';
    } else if (student->average >= 70) {
        student->grade = 'C';
    } else if (student->average >= 60) {
        student->grade = 'D';
    } else {
        student->grade = 'F';
    }
}

// Function to print student information
void printStudentInfo(const Student *student) {
    printf("Name: %s\n", student->name);
    printf("Roll Number: %d\n", student->rollNumber);
    printf("Marks: ");
    for(int i = 0; i < MAX_SUBJECTS; i++) {
        printf("%.2f ", student->marks[i]);
    }
    printf("\nAverage: %.2f\n", student->average);
    printf("Grade: %c\n", student->grade);
    printf("-----------------------------------\n");
}

int main() {
    Student students[MAX_STUDENTS];
    int studentCount = 0;
    srand(time(NULL)); // Seed for randomness

    // Loop for adding students
    while(studentCount < MAX_STUDENTS) {
        printf("Enter student %d name (or 'exit' to finish): ", studentCount + 1);
        fgets(students[studentCount].name, MAX_NAME_LENGTH, stdin);
        students[studentCount].name[strcspn(students[studentCount].name, "\n")] = '\0'; // Remove newline

        // Exit if user types 'exit'
        if (strcmp(students[studentCount].name, "exit") == 0) {
            break;
        }

        // Assign roll number
        students[studentCount].rollNumber = studentCount + 1;

        // Randomly assign marks to the student
        for(int i = 0; i < MAX_SUBJECTS; i++) {
            students[studentCount].marks[i] = (rand() % 101); // Marks from 0 to 100
        }

        // Calculate average and grade
        calculateAverageAndGrade(&students[studentCount]);

        // Increment student count
        studentCount++;
    }

    // Print all student information
    printf("\n\nStudent Information:\n");
    printf("-----------------------------------\n");
    for(int i = 0; i < studentCount; i++) {
        printStudentInfo(&students[i]);
    }

    // Extra: Finding Topper
    Student topStudent = students[0];
    for(int i = 1; i < studentCount; i++) {
        if (students[i].average > topStudent.average) {
            topStudent = students[i];
        }
    }

    //Print Topper Information
    printf("Topper Student's Information:\n");
    printStudentInfo(&topStudent);

    return 0;
}