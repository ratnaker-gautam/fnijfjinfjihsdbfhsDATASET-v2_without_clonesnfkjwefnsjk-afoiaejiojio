//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Define the data structure for a student
typedef struct {
    char name[50];
    int age;
    float gpa;
} Student;

// Define the comparison function for sorting students by name
int compare_students_by_name(const void *a, const void *b) {
    const Student *student1 = (const Student *)a;
    const Student *student2 = (const Student *)b;

    return strcmp(student1->name, student2->name);
}

// Define the comparison function for sorting students by age
int compare_students_by_age(const void *a, const void *b) {
    const Student *student1 = (const Student *)a;
    const Student *student2 = (const Student *)b;

    return student1->age - student2->age;
}

// Define the comparison function for sorting students by GPA
int compare_students_by_gpa(const void *a, const void *b) {
    const Student *student1 = (const Student *)a;
    const Student *student2 = (const Student *)b;

    return student1->gpa - student2->gpa;
}

// Generate a random student
Student generate_random_student() {
    Student student;

    // Generate a random name
    for (int i = 0; i < 50; i++) {
        student.name[i] = (char)('a' + rand() % 26);
    }
    student.name[49] = '\0';

    // Generate a random age
    student.age = rand() % 100;

    // Generate a random GPA
    student.gpa = (float)(rand() % 100) / 100;

    return student;
}

// Print a student
void print_student(const Student *student) {
    printf("Name: %s\n", student->name);
    printf("Age: %d\n", student->age);
    printf("GPA: %.2f\n", student->gpa);
}

// Sort an array of students using the specified comparison function
void sort_students(Student *students, int size, int (*compare)(const void *, const void *)) {
    qsort(students, size, sizeof(Student), compare);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of students
    Student students[MAX_SIZE];

    // Generate random students
    for (int i = 0; i < MAX_SIZE; i++) {
        students[i] = generate_random_student();
    }

    // Print the original array of students
    printf("Original array of students:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        print_student(&students[i]);
        printf("\n");
    }

    // Sort the array of students by name
    sort_students(students, MAX_SIZE, compare_students_by_name);

    // Print thesorted array of students by name
    printf("Sorted array of students by name:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        print_student(&students[i]);
        printf("\n");
    }

    // Sort the array of students by age
    sort_students(students, MAX_SIZE, compare_students_by_age);

    // Print thesorted array of students by age
    printf("Sorted array of students by age:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        print_student(&students[i]);
        printf("\n");
    }

    // Sort the array of students by GPA
    sort_students(students, MAX_SIZE, compare_students_by_gpa);

    // Print thesorted array of students by GPA
    printf("Sorted array of students by GPA:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        print_student(&students[i]);
        printf("\n");
    }

    return 0;
}