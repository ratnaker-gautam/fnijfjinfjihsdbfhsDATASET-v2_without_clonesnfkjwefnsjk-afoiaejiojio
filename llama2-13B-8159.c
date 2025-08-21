//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

// Structure to store the names and their corresponding ranks
typedef struct {
    char name[MAX_LENGTH];
    int rank;
} student;

// Function to sort the students in descending order of their ranks
void sort_students(student *students, int size) {
    int i, j, min_index;

    // Base case: If there is only one student, do nothing
    if (size == 1) return;

    // Partition the students into two groups: those with higher ranks and those with lower ranks
    for (i = 0; i < size - 1; i++) {
        min_index = i;
        for (j = i + 1; j < size; j++) {
            if (students[j].rank < students[min_index].rank) {
                min_index = j;
            }
        }
        if (min_index != i) {
            // Swap the two students
            student temp = students[min_index];
            students[min_index] = students[i];
            students[i] = temp;
        }
    }

    // Recursively sort the two partitions
    sort_students(students, size - 1);
}

int main() {
    // Define the students
    student students[] = {
        {"Alice", 90},
        {"Bob", 80},
        {"Charlie", 70},
        {"David", 60},
        {"Eve", 50},
        {"Frank", 40},
        {"Grace", 30},
        {"Helen", 20},
        {"Ivy", 10}
    };

    // Sort the students in descending order of their ranks
    int size = sizeof(students) / sizeof(students[0]);
    sort_students(students, size);

    // Print the sorted students
    for (int i = 0; i < size; i++) {
        printf("%d. %s (%d)\n", i + 1, students[i].name, students[i].rank);
    }

    return 0;
}