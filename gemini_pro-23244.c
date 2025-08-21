//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// A simple data structure representing a student
typedef struct Student {
    char name[50];
    int age;
    float gpa;
} Student;

// A function to create a new student struct and allocate memory for it
Student* create_student(char* name, int age, float gpa) {
    // Allocate memory for the new student struct
    Student* student = (Student*)malloc(sizeof(Student));

    // Check if memory allocation was successful
    if (student == NULL) {
        printf("Error: Could not allocate memory for student!\n");
        exit(1);
    }

    // Populate the student struct with the provided data
    strcpy(student->name, name);
    student->age = age;
    student->gpa = gpa;

    // Return the pointer to the new student struct
    return student;
}

// A function to print the data of a student struct
void print_student(Student* student) {
    printf("Name: %s\n", student->name);
    printf("Age: %d\n", student->age);
    printf("GPA: %.2f\n", student->gpa);
}

// A function to free the memory allocated for a student struct
void free_student(Student* student) {
    // Free the memory allocated for the student struct
    free(student);
}

int main() {
    // Create a new student
    Student* student = create_student("John Doe", 20, 3.5);

    // Print the student's data
    print_student(student);

    // Free the memory allocated for the student
    free_student(student);

    return 0;
}