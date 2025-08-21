//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a student
typedef struct {
    char name[50];
    int age;
    float GPA;
} Student;

// Function to compare two students based on their GPA
int compare(const void *a, const void *b) {
    const Student *studentA = a;
    const Student *studentB = b;

    if (studentA->GPA > studentB->GPA) {
        return 1;
    } else if (studentA->GPA < studentB->GPA) {
        return -1;
    } else {
        return 0;
    }
}

// Function to print the list of students
void printList(Student *list, int size) {
    for (int i = 0; i < size; i++) {
        printf("%s (%d years old) - GPA: %.2f\n", list[i].name, list[i].age, list[i].GPA);
    }
}

int main() {
    // Initialize the list of students
    Student students[] = {{"Juliet", 18, 4.0},
                        {"Romeo", 19, 3.9},
                        {"Tybalt", 20, 3.7},
                        {"Mercutio", 21, 3.5},
                        {"Benvolio", 22, 3.9}};

    int numStudents = sizeof(students) / sizeof(students[0]);

    // Sort the list of students based on their GPA
    qsort(students, numStudents, sizeof(Student), compare);

    // Print the sorted list of students
    printf("Sorted list of students (by GPA):\n");
    printList(students, numStudents);

    return 0;
}