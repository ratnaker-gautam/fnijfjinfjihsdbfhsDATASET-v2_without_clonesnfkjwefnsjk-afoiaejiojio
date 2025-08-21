//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_STUDENTS 100

// Structure to hold student details
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    float grade;
} Student;

// Structure to represent a list of students
typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} StudentList;

// Function to initialize the student list
void initStudentList(StudentList* list) {
    list->count = 0;
}

// Function to add a student to the list
bool addStudent(StudentList* list, int id, const char* name, float grade) {
    if (list->count >= MAX_STUDENTS) {
        printf("Cannot add more students. List is full.\n");
        return false;
    }

    list->students[list->count].id = id;
    strncpy(list->students[list->count].name, name, MAX_NAME_LENGTH);
    list->students[list->count].grade = grade;
    list->count++;

    return true;
}

// Function to display all students in the list
void displayStudents(const StudentList* list) {
    printf("\nStudent List:\n");
    printf("%-5s %-20s %-5s\n", "ID", "Name", "Grade");
    printf("-----------------------------------\n");
    
    for (int i = 0; i < list->count; i++) {
        printf("%-5d %-20s %.2f\n", list->students[i].id, list->students[i].name, list->students[i].grade);
    }
}

// Function to find a student by ID
Student* findStudentById(StudentList* list, int id) {
    for (int i = 0; i < list->count; i++) {
        if (list->students[i].id == id) {
            return &list->students[i];
        }
    }
    return NULL;
}

// Function to delete a student by ID
bool deleteStudentById(StudentList* list, int id) {
    for (int i = 0; i < list->count; i++) {
        if (list->students[i].id == id) {
            for (int j = i; j < list->count - 1; j++) {
                list->students[j] = list->students[j + 1]; // Shift left
            }
            list->count--;
            return true; // Deletion successful
        }
    }
    return false; // Student not found
}

int main() {
    StudentList class;
    initStudentList(&class);

    // Adding some students
    addStudent(&class, 1, "Alice", 90.5);
    addStudent(&class, 2, "Bob", 85.0);
    addStudent(&class, 3, "Charlie", 92.0);

    // Display everything
    displayStudents(&class);

    // Find a student
    int searchId = 2;
    Student* student = findStudentById(&class, searchId);
    if (student) {
        printf("\nFound student ID %d: %s with grade %.2f\n", student->id, student->name, student->grade);
    } else {
        printf("\nStudent with ID %d not found.\n", searchId);
    }

    // Delete a student
    int deleteId = 1;
    if (deleteStudentById(&class, deleteId)) {
        printf("\nStudent with ID %d has been deleted.\n", deleteId);
    } else {
        printf("\nStudent with ID %d not found for deletion.\n", deleteId);
    }

    displayStudents(&class);

    // Try to delete a non-existing student
    if (!deleteStudentById(&class, 5)) {
        printf("\nStudent with ID 5 not found for deletion.\n");
    }

    return 0;
}