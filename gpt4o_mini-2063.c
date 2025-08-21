//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants for max sizes
#define MAX_NAME_LENGTH 50
#define MAX_STUDENTS 100

// Structure to hold student information
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    float grade;
} Student;

// Structure to hold a classroom
typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} Classroom;

// Function prototypes
void initializeClassroom(Classroom *classroom);
void addStudent(Classroom *classroom, int id, const char *name, float grade);
void printStudent(const Student *student);
void printClassroom(const Classroom *classroom);
float calculateAverageGrade(const Classroom *classroom);

// Main function
int main() {
    Classroom classroom;

    initializeClassroom(&classroom);
    
    addStudent(&classroom, 1, "Alice", 85.5);
    addStudent(&classroom, 2, "Bob", 78.0);
    addStudent(&classroom, 3, "Charlie", 92.3);
    addStudent(&classroom, 4, "Diana", 88.5);

    printClassroom(&classroom);
    
    float average_grade = calculateAverageGrade(&classroom);
    printf("\nAverage Grade: %.2f\n", average_grade);

    return 0;
}

// Function to initialize the classroom
void initializeClassroom(Classroom *classroom) {
    classroom->count = 0;
}

// Function to add a student to the classroom
void addStudent(Classroom *classroom, int id, const char *name, float grade) {
    if (classroom->count < MAX_STUDENTS) {
        classroom->students[classroom->count].id = id;
        strncpy(classroom->students[classroom->count].name, name, MAX_NAME_LENGTH);
        classroom->students[classroom->count].grade = grade;
        classroom->count++;
    } else {
        printf("Classroom is full! Cannot add more students.\n");
    }
}

// Function to print a student's information
void printStudent(const Student *student) {
    printf("ID: %d, Name: %s, Grade: %.2f\n", student->id, student->name, student->grade);
}

// Function to print all students in the classroom
void printClassroom(const Classroom *classroom) {
    printf("\nClassroom Students:\n");
    for (int i = 0; i < classroom->count; i++) {
        printStudent(&classroom->students[i]);
    }
}

// Function to calculate the average grade of the classroom
float calculateAverageGrade(const Classroom *classroom) {
    if (classroom->count == 0) return 0.0;

    float total = 0.0;
    for (int i = 0; i < classroom->count; i++) {
        total += classroom->students[i].grade;
    }
    return total / classroom->count;
}