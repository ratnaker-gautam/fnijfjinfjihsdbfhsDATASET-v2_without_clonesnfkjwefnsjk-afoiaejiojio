//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 100

// Structure to hold the student records
typedef struct {
    int roll_no;
    char name[20];
    int age;
} student_record_t;

// Function to sort the student records based on age
void sort_by_age(student_record_t arr[], int size) {
    int i, j, min_idx;

    // Loop until the array is sorted
    for (i = 0; i < size - 1; i++) {
        min_idx = i;

        // Find the smallest element in the unsorted portion of the array
        for (j = i + 1; j < size; j++) {
            if (arr[j].age < arr[min_idx].age) {
                min_idx = j;
            }
        }

        // Swap the smallest element with the first element of the unsorted portion
        student_record_t temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

int main() {
    // Create an array of student records
    student_record_t arr[ARRAY_SIZE] = {
        {1, "Alice", 18},
        {2, "Bob", 20},
        {3, "Charlie", 22},
        {4, "David", 16},
        {5, "Eve", 25},
        {6, "Frank", 21},
        {7, "Grace", 19},
        {8, "Helen", 23},
        {9, "Ivan", 24},
        {10, "Jessica", 20}
    };

    // Sort the array based on age
    sort_by_age(arr, ARRAY_SIZE);

    // Print the sorted array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d. %s (%d years old)\n", i + 1, arr[i].name, arr[i].age);
    }

    return 0;
}