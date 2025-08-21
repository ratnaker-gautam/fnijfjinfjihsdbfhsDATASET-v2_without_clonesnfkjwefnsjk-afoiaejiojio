//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX 100

// Custom data type for structuring student records
typedef struct {
    char name[MAX];
    int roll_no;
    float cgpa;
} Student;

// Function to swap two elements
void swap(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

// Function to implement Bubble Sort on Student records
void bubbleSort(Student arr[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (strcmp(arr[j].name, arr[j + 1].name) > 0) {
                if (arr[j].cgpa > arr[j + 1].cgpa) {
                    // Swap only if name and cgpa are in wrong order
                    swap(&arr[j], &arr[j + 1]);
                }
            } else if (strcmp(arr[j].name, arr[j + 1].name) == 0 && arr[j].cgpa > arr[j + 1].cgpa) {
                // Swap only if names are same and cgpa is in wrong order
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// Function to print Student record
void printStudent(Student s) {
    printf("%d. %s %s (CGPA: %.2f)\n", s.roll_no, s.name, isalpha(s.name[0]) ? toupper(s.name[0]) : s.name[0], s.cgpa);
}

int main() {
    // Seed RNG for random number generation
    srand(time(NULL));

    // Initialize Student records array
    Student students[MAX];

    // Populate Student records array with random data
    for (int i = 0; i < 10; i++) {
        strcpy(students[i].name, "Student");
        students[i].roll_no = rand() % 100 + 1;
        students[i].cgpa = (float) rand() / RAND_MAX;
    }

    // Call bubbleSort function to sort Student records
    int n = 10;
    bubbleSort(students, n);

    // Print sorted Student records
    printf("Sorted Student Records:\n");
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }

    return 0;
}