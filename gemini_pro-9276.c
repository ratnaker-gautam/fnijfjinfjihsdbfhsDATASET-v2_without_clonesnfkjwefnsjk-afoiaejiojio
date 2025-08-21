//GEMINI-pro DATASET v1.0 Category: Educational ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 32
#define MAX_NUM_STUDENTS 100

// Define the student structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    int marks;
} Student;

// Function to print the student details
void printStudentDetails(Student s) {
    printf("Name: %s\n", s.name);
    printf("Age: %d\n", s.age);
    printf("Marks: %d\n", s.marks);
}

// Function to compare two students by their marks
int compareStudentsByMarks(const void *a, const void *b) {
    Student *s1 = (Student *)a;
    Student *s2 = (Student *)b;
    return s1->marks - s2->marks;
}

// Function to find the student with the highest marks
Student findStudentWithHighestMarks(Student students[], int numStudents) {
    // Sort the students by their marks
    qsort(students, numStudents, sizeof(Student), compareStudentsByMarks);

    // Return the student with the highest marks
    return students[numStudents - 1];
}

// Function to find the average marks of the students
float findAverageMarks(Student students[], int numStudents) {
    int totalMarks = 0;
    for (int i = 0; i < numStudents; i++) {
        totalMarks += students[i].marks;
    }
    return (float)totalMarks / numStudents;
}

// Function to print the details of all the students
void printAllStudentDetails(Student students[], int numStudents) {
    for (int i = 0; i < numStudents; i++) {
        printStudentDetails(students[i]);
        printf("\n");
    }
}

// Main function
int main() {
    // Create an array of students
    Student students[] = {
        {"Alice", 20, 90},
        {"Bob", 21, 85},
        {"Carol", 22, 95},
        {"Dave", 23, 80},
        {"Eve", 24, 92},
    };

    // Get the number of students
    int numStudents = sizeof(students) / sizeof(Student);

    // Print the details of all the students
    printf("All student details:\n");
    printAllStudentDetails(students, numStudents);

    // Find the student with the highest marks
    Student highestMarksStudent = findStudentWithHighestMarks(students, numStudents);

    // Print the details of the student with the highest marks
    printf("\nStudent with the highest marks:\n");
    printStudentDetails(highestMarksStudent);

    // Find the average marks of the students
    float averageMarks = findAverageMarks(students, numStudents);

    // Print the average marks
    printf("\nAverage marks: %.2f\n", averageMarks);

    return 0;
}