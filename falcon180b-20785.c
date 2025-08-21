//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

// Function to generate random numbers
int randNum(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to calculate the sum of all elements in an array
int sumArray(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// Function to calculate the average of all elements in an array
double avgArray(int arr[], int size) {
    return (double) sumArray(arr, size) / size;
}

// Function to sort an array in ascending order
void sortArray(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

int main() {
    int arr[MAX_SIZE];
    int size = randNum(1, MAX_SIZE);
    srand(time(NULL));

    // Generate random numbers and store them in the array
    for (int i = 0; i < size; i++) {
        arr[i] = randNum(1, 100);
    }

    // Sort the array in ascending order
    sortArray(arr, size);

    // Calculate the sum and average of all elements in the array
    int sum = sumArray(arr, size);
    double avg = avgArray(arr, size);

    // Print the sorted array, sum, and average
    printf("Sorted Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nSum: %d\nAverage: %.2f\n", sum, avg);

    return 0;
}