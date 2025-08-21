//GEMINI-pro DATASET v1.0 Category: Educational ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 32
#define MAX_SUBJECTS 5

// Structure to store student information
typedef struct student {
    char name[MAX_NAME_LENGTH];
    int age;
    char gender;
    int subjects[MAX_SUBJECTS];
    float average;
} student_t;

// Function to create a new student record
student_t* create_student(char* name, int age, char gender, int* subjects, float average) {
    student_t* new_student = (student_t*) malloc(sizeof(student_t));
    strcpy(new_student->name, name);
    new_student->age = age;
    new_student->gender = gender;
    memcpy(new_student->subjects, subjects, MAX_SUBJECTS * sizeof(int));
    new_student->average = average;
    return new_student;
}

// Function to print student information
void print_student(student_t* student) {
    printf("Name: %s\n", student->name);
    printf("Age: %d\n", student->age);
    printf("Gender: %c\n", student->gender);
    printf("Subjects: ");
    for (int i = 0; i < MAX_SUBJECTS; i++) {
        printf("%d ", student->subjects[i]);
    }
    printf("\n");
    printf("Average: %.2f\n", student->average);
}

// Function to compare two students by their average
int compare_students(const void* a, const void* b) {
    student_t* student1 = (student_t*) a;
    student_t* student2 = (student_t*) b;
    return student1->average - student2->average;
}

// Function to sort an array of students by their average
void sort_students(student_t* students, int n) {
    qsort(students, n, sizeof(student_t), compare_students);
}

// Function to find the student with the highest average
student_t* find_top_student(student_t* students, int n) {
    student_t* top_student = NULL;
    float highest_average = 0.0f;
    for (int i = 0; i < n; i++) {
        if (students[i].average > highest_average) {
            top_student = &students[i];
            highest_average = students[i].average;
        }
    }
    return top_student;
}

// Function to get the average of a student's subjects
float calculate_average(int* subjects, int n) {
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += subjects[i];
    }
    return sum / n;
}

// Driver code
int main() {
    // Create an array of students
    student_t students[] = {
        {"John Doe", 18, 'M', {85, 90, 88, 92, 95}, 90.0f},
        {"Jane Doe", 19, 'F', {80, 85, 83, 88, 90}, 85.2f},
        {"Bob Smith", 20, 'M', {75, 80, 78, 83, 85}, 80.2f},
        {"Alice Johnson", 21, 'F', {90, 95, 92, 94, 96}, 93.4f},
        {"Tom Brown", 22, 'M', {82, 86, 84, 87, 89}, 85.8f}
    };

    // Sort the students by their average
    sort_students(students, 5);

    // Print the sorted list of students
    printf("Sorted list of students:\n");
    for (int i = 0; i < 5; i++) {
        print_student(&students[i]);
        printf("\n");
    }

    // Find the student with the highest average
    student_t* top_student = find_top_student(students, 5);

    // Print the top student's information
    printf("Top student:\n");
    print_student(top_student);

    return 0;
}