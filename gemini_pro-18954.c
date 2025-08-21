//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

// Define a custom data structure to represent a student
typedef struct Student {
    char *name;
    int age;
    float gpa;
} Student;

// Create a function to allocate memory for a new student
Student *create_student(char *name, int age, float gpa) {
    // Allocate memory for the student struct
    Student *student = malloc(sizeof(Student));

    // Check if memory allocation was successful
    if (student == NULL) {
        printf("Error: Could not allocate memory for student.\n");
        return NULL;
    }

    // Allocate memory for the student's name
    student->name = malloc(strlen(name) + 1);

    // Check if memory allocation was successful
    if (student->name == NULL) {
        printf("Error: Could not allocate memory for student's name.\n");
        free(student);
        return NULL;
    }

    // Copy the student's name into the allocated memory
    strcpy(student->name, name);

    // Store the student's age and GPA
    student->age = age;
    student->gpa = gpa;

    // Return the pointer to the newly created student
    return student;
}

// Create a function to print the details of a student
void print_student(Student *student) {
    printf("Name: %s\n", student->name);
    printf("Age: %d\n", student->age);
    printf("GPA: %.2f\n", student->gpa);
}

// Create a function to free the memory allocated for a student
void destroy_student(Student *student) {
    // Free the memory allocated for the student's name
    free(student->name);

    // Free the memory allocated for the student struct
    free(student);
}

int main() {
    // Create a new student using the create_student function
    Student *student1 = create_student("John Doe", 20, 3.5);

    // Check if the student was created successfully
    if (student1 == NULL) {
        printf("Error: Could not create student.\n");
        return EXIT_FAILURE;
    }

    // Print the details of the student
    printf("Student 1:\n");
    print_student(student1);

    // Free the memory allocated for the student using the destroy_student function
    destroy_student(student1);

    // Create a new student using the create_student function
    Student *student2 = create_student("Jane Smith", 21, 3.8);

    // Check if the student was created successfully
    if (student2 == NULL) {
        printf("Error: Could not create student.\n");
        return EXIT_FAILURE;
    }

    // Print the details of the student
    printf("\nStudent 2:\n");
    print_student(student2);

    // Free the memory allocated for the student using the destroy_student function
    destroy_student(student2);

    return EXIT_SUCCESS;
}