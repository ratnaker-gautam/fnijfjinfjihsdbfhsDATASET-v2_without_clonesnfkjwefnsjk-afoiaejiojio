//Falcon-180B DATASET v1.0 Category: Memory management ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for student
typedef struct {
    char name[50];
    int age;
    float grade;
} Student;

// Function to create a new student
Student* createStudent(char* name, int age, float grade) {
    Student* newStudent = (Student*) malloc(sizeof(Student)); // Allocate memory for new student
    
    if(newStudent!= NULL) { // Check if memory allocation was successful
        strcpy(newStudent->name, name); // Copy name to new student
        newStudent->age = age; // Set age for new student
        newStudent->grade = grade; // Set grade for new student
    }
    
    return newStudent; // Return pointer to new student
}

// Function to delete a student
void deleteStudent(Student* student) {
    if(student!= NULL) { // Check if student exists
        free(student); // Free memory allocated for student
    }
}

// Function to print student information
void printStudentInfo(Student* student) {
    if(student!= NULL) { // Check if student exists
        printf("Name: %s\n", student->name);
        printf("Age: %d\n", student->age);
        printf("Grade: %.2f\n", student->grade);
    } else {
        printf("Student does not exist.\n");
    }
}

int main() {
    Student* student1 = createStudent("John Doe", 18, 85.5); // Create new student
    Student* student2 = createStudent("Jane Smith", 19, 90.0); // Create another new student
    
    printStudentInfo(student1); // Print information for student1
    printStudentInfo(student2); // Print information for student2
    
    deleteStudent(student1); // Delete student1
    deleteStudent(student2); // Delete student2
    
    return 0;
}