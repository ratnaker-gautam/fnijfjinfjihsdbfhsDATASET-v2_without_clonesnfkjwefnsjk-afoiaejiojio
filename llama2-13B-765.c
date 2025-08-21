//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define THANK_COUNT 5

// Definition of a struct to hold the names and grades
struct student {
    char name[MAX_LEN];
    int grade;
};

// Function to print a thank you message
void thank(const char* name, int grade) {
    printf("Thank you, %s, for your hard work! You got a grade of %d.\n", name, grade);
}

// Function to sort the students in descending order based on their grades
void sort_students(struct student* students, int count) {
    int i, j, min_index;
    struct student temp;

    // Loop through the students and find the smallest grade
    for (i = 0; i < count - 1; i++) {
        min_index = i;
        for (j = i + 1; j < count; j++) {
            if (students[j].grade < students[min_index].grade) {
                min_index = j;
            }
        }
        // If the current index is not the smallest, exchange the elements
        if (min_index != i) {
            temp = students[i];
            students[i] = students[min_index];
            students[min_index] = temp;
        }
    }
}

// Main function to test the sort_students function
int main() {
    struct student students[5] = {
        {"Alice", 90},
        {"Bob", 80},
        {"Charlie", 70},
        {"David", 60},
        {"Eve", 50}
    };
    int count = sizeof(students) / sizeof(students[0]);

    // Call the sort_students function to sort the students in descending order
    sort_students(students, count);

    // Print the sorted list of students
    for (int i = 0; i < count; i++) {
        thank(students[i].name, students[i].grade);
    }

    return 0;
}