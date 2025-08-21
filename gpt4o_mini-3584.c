//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold a student record
typedef struct {
    int id;
    char name[100];
    float grade;
} Student;

// Function to print the student records
void printStudents(Student *students, int count) {
    printf("\n--- Student Records ---\n");
    printf("ID\tName\t\tGrade\n");
    printf("-------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%-15s\t%.2f\n", students[i].id, students[i].name, students[i].grade);
    }
    printf("-------------------------------\n");
}

// Comparison function for sorting by grade
int compareByGrade(const void *a, const void *b) {
    Student *studentA = (Student *)a;
    Student *studentB = (Student *)b;
    return (studentA->grade < studentB->grade) ? -1 : (studentA->grade > studentB->grade) ? 1 : 0;
}

// Comparison function for sorting by name
int compareByName(const void *a, const void *b) {
    Student *studentA = (Student *)a;
    Student *studentB = (Student *)b;
    return strcmp(studentA->name, studentB->name);
}

// Comparison function for sorting by ID
int compareByID(const void *a, const void *b) {
    Student *studentA = (Student *)a;
    Student *studentB = (Student *)b;
    return (studentA->id - studentB->id);
}

// Function to sort the student records
void sortStudents(Student *students, int count, int (*compare)(const void *, const void *)) {
    qsort(students, count, sizeof(Student), compare);
}

int main() {
    int studentCount = 5;
    Student students[5] = {
        {101, "Alice", 88.5},
        {102, "Charlie", 91.2},
        {103, "Bob", 78.9},
        {104, "David", 85.3},
        {105, "Eve", 92.1}
    };

    // Print original records
    printStudents(students, studentCount);

    // Sort by grade
    printf("Sorting by Grade...\n");
    sortStudents(students, studentCount, compareByGrade);
    printStudents(students, studentCount);

    // Sort by name
    printf("Sorting by Name...\n");
    sortStudents(students, studentCount, compareByName);
    printStudents(students, studentCount);

    // Sort by ID
    printf("Sorting by ID...\n");
    sortStudents(students, studentCount, compareByID);
    printStudents(students, studentCount);

    return 0;
}