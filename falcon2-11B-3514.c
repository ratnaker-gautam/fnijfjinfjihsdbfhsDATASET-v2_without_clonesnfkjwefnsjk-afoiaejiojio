//Falcon2-11B DATASET v1.0 Category: Memory management ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print an array
void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to find the maximum element in an array
int findMax(int arr[], int size) {
    int max = arr[0];
    int i;
    for (i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to reverse an array
void reverseArray(int arr[], int size) {
    int temp;
    for (int i = 0; i < size / 2; i++) {
        temp = arr[i];
        arr[i] = arr[size - i - 1];
        arr[size - i - 1] = temp;
    }
}

// Function to find the sum of an array
int sumArray(int arr[], int size) {
    int sum = 0;
    int i;
    for (i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// Function to find the average of an array
double averageArray(int arr[], int size) {
    double sum = sumArray(arr, size);
    double avg = sum / (double) size;
    return avg;
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Original Array: ");
    printArray(arr, size);

    int max = findMax(arr, size);
    printf("Maximum Element: %d\n", max);

    reverseArray(arr, size);
    printf("Reversed Array: ");
    printArray(arr, size);

    int sum = sumArray(arr, size);
    printf("Sum of Array: %d\n", sum);

    double avg = averageArray(arr, size);
    printf("Average of Array: %.2lf\n", avg);

    return 0;
}