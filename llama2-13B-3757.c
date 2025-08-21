//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 100
#define P 10

// Structure to hold the names and grades of students
typedef struct {
    char name[50];
    double grade;
} student_t;

// Array to store the names and grades of students
student_t students[N];

// Function to generate random grades for students
void random_grades(student_t *students) {
    int i;
    for (i = 0; i < N; i++) {
        students[i].grade = (double)rand() / RAND_MAX;
    }
}

// Function to sort students based on their grades
void sort_students(student_t *students) {
    int i, j, k;
    double temp;
    for (i = 0; i < N - 1; i++) {
        for (j = i + 1; j < N; j++) {
            if (students[i].grade < students[j].grade) {
                // swap elements
                temp = students[i].grade;
                students[i].grade = students[j].grade;
                students[j].grade = temp;

                // update positions
                i++;
                j--;
            }
        }
    }
}

// Function to print the sorted list of students
void print_students(student_t *students) {
    int i;
    for (i = 0; i < N; i++) {
        printf("%s %f\n", students[i].name, students[i].grade);
    }
}

int main() {
    srand(time(NULL));

    // Initialize the array of students
    for (int i = 0; i < N; i++) {
        strcpy(students[i].name, "Student ");
        students[i].grade = 0;
    }

    // Generate random grades for the students
    random_grades(students);

    // Sort the students based on their grades
    sort_students(students);

    // Print the sorted list of students
    print_students(students);

    return 0;
}