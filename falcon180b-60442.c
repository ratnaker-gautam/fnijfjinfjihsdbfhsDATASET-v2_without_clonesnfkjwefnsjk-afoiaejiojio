//Falcon-180B DATASET v1.0 Category: Sorting ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the structure for a student
typedef struct {
    char name[50];
    int age;
    float grade;
} Student;

// Function to compare two students based on their age
int compareStudents(const void* a, const void* b) {
    Student* studentA = (Student*)a;
    Student* studentB = (Student*)b;

    if (studentA->age < studentB->age) {
        return -1;
    } else if (studentA->age > studentB->age) {
        return 1;
    } else {
        return 0;
    }
}

// Function to compare two students based on their grade
int compareStudentsByGrade(const void* a, const void* b) {
    Student* studentA = (Student*)a;
    Student* studentB = (Student*)b;

    if (studentA->grade < studentB->grade) {
        return -1;
    } else if (studentA->grade > studentB->grade) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the students in the array
void printStudents(Student* students, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s %d %.2f\n", students[i].name, students[i].age, students[i].grade);
    }
}

int main() {
    // Initialize the students array
    Student students[] = {{"Alice", 20, 90.5}, {"Bob", 21, 85.3}, {"Charlie", 19, 92.7}, {"David", 22, 88.1}};
    int count = sizeof(students) / sizeof(Student);

    // Sort the students by age
    qsort(students, count, sizeof(Student), compareStudents);
    printf("Students sorted by age:\n");
    printStudents(students, count);

    // Sort the students by grade
    qsort(students, count, sizeof(Student), compareStudentsByGrade);
    printf("\nStudents sorted by grade:\n");
    printStudents(students, count);

    return 0;
}