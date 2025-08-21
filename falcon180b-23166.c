//Falcon-180B DATASET v1.0 Category: Educational ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure for a student
typedef struct {
    char name[50];
    int age;
    float gpa;
} Student;

// Function to generate a random student
Student generateRandomStudent() {
    Student student;
    strcpy(student.name, "John Doe");
    student.age = rand() % 30 + 18;
    student.gpa = (float)rand() / RAND_MAX;
    return student;
}

// Function to print a student's information
void printStudentInfo(Student student) {
    printf("Name: %s\n", student.name);
    printf("Age: %d\n", student.age);
    printf("GPA: %.2f\n\n", student.gpa);
}

// Function to sort an array of students by GPA
void sortStudentsByGPA(Student students[], int numStudents) {
    for (int i = 0; i < numStudents - 1; i++) {
        for (int j = i + 1; j < numStudents; j++) {
            if (students[j].gpa < students[i].gpa) {
                Student temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
}

// Function to print the top 5 students by GPA
void printTopStudents(Student students[], int numStudents) {
    printf("Top 5 Students:\n");
    for (int i = 0; i < 5 && i < numStudents; i++) {
        printStudentInfo(students[i]);
    }
}

int main() {
    srand(time(NULL));

    // Generate 10 random students
    Student students[10];
    for (int i = 0; i < 10; i++) {
        students[i] = generateRandomStudent();
    }

    // Print the list of students
    printf("List of Students:\n");
    for (int i = 0; i < 10; i++) {
        printStudentInfo(students[i]);
    }

    // Sort the students by GPA
    sortStudentsByGPA(students, 10);

    // Print the top 5 students by GPA
    printf("\nTop 5 Students:\n");
    printTopStudents(students, 10);

    return 0;
}