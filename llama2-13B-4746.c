//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

// Structure to hold the name and score of a student
typedef struct {
    char name[MAX_LENGTH];
    int score;
} student_t;

// Function to swap two elements in an array
void swap(student_t *arr, int i, int j) {
    student_t temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort the array using quicksort
void quicksort(student_t *arr, int low, int high) {
    if (low < high) {
        int pivot = partition(arr, low, high);
        quicksort(arr, low, pivot - 1);
        quicksort(arr, pivot + 1, high);
    }
}

// Function to partition the array around a given element
int partition(student_t *arr, int low, int high) {
    int pivot = arr[low].score;
    int i = low + 1;
    int j = high - 1;

    // Move elements less than pivot to the left
    while (i <= j) {
        while (arr[i].score < pivot) {
            i++;
        }
        while (arr[j].score >= pivot) {
            j--;
        }
        if (i <= j) {
            swap(arr, i, j);
            i++;
            j--;
        }
    }
    return i;
}

int main() {
    srand(time(NULL));

    // Create an array of student_t structures
    student_t arr[10] = {
        {"Alice", 85},
        {"Bob", 92},
        {"Charlie", 78},
        {"David", 89},
        {"Eve", 95},
        {"Frank", 82},
        {"Gina", 90},
        {"Helen", 87},
        {"Ivy", 75}
    };

    // Sort the array using quicksort
    quicksort(arr, 0, 9);

    // Print the sorted array
    for (int i = 0; i < 10; i++) {
        printf("%s scored %d\n", arr[i].name, arr[i].score);
    }

    return 0;
}