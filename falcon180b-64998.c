//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 100

// Function to find the maximum value in an array
int findMax(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to find the minimum value in an array
int findMin(int arr[], int size) {
    int min = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
}

// Function to generate random integers
void generateRandomArray(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_SIZE;
    }
}

// Function to print an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform the greedy algorithm
void greedyAlgorithm(int arr[], int size) {
    int max = findMax(arr, size);
    int min = findMin(arr, size);
    printf("The maximum value in the array is %d\n", max);
    printf("The minimum value in the array is %d\n", min);
}

int main() {
    int arr[MAX_SIZE];
    int size = 10;

    // Generate random integers
    generateRandomArray(arr, size);

    // Print the array
    printf("The original array is:\n");
    printArray(arr, size);

    // Perform the greedy algorithm
    printf("The result of the greedy algorithm is:\n");
    greedyAlgorithm(arr, size);

    return 0;
}