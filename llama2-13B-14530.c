//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100

// Define a structure to hold the names and grades of students
typedef struct {
    char name[20];
    int grade;
} student_t;

// Function to sort an array of students by grade
void sort_students(student_t arr[], int size) {
    int i, j, temp;

    // Check if the array is empty
    if (size == 0) {
        return;
    }

    // Sort the array in ascending order
    for (i = 0; i < size - 1; i++) {
        // Find the smallest element in the unsorted portion of the array
        for (j = i + 1; j < size; j++) {
            if (arr[i].grade > arr[j].grade) {
                // Swap the two elements
                temp = arr[i].grade;
                arr[i].grade = arr[j].grade;
                arr[j].grade = temp;

                // Update the index of the smallest element
                i = j;
            }
        }
    }
}

// Function to print the sorted array of students
void print_students(student_t arr[], int size) {
    int i;

    // Print the sorted array
    for (i = 0; i < size; i++) {
        printf("%s %d\n", arr[i].name, arr[i].grade);
    }
}

int main() {
    // Define an array of students
    student_t students[MAX_ARRAY_SIZE] = {
        {"Alice", 90},
        {"Bob", 80},
        {"Charlie", 70},
        {"David", 95},
        {"Eve", 85},
        {"Frank", 75}
    };

    // Sort the array of students by grade
    sort_students(students, sizeof(students) / sizeof(students[0]));

    // Print the sorted array of students
    print_students(students, sizeof(students) / sizeof(students[0]));

    return 0;
}