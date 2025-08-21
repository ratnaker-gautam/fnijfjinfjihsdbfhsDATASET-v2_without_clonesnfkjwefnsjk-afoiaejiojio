//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int arr1[SIZE], arr2[SIZE];

void generateRandomArray(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void addArrays(int arr1[], int arr2[], int size) {
    for (int i = 0; i < size; i++) {
        arr1[i] += arr2[i];
    }
}

void subtractArrays(int arr1[], int arr2[], int size) {
    for (int i = 0; i < size; i++) {
        arr1[i] -= arr2[i];
    }
}

void multiplyArrays(int arr1[], int arr2[], int size) {
    for (int i = 0; i < size; i++) {
        arr1[i] *= arr2[i];
    }
}

void divideArrays(int arr1[], int arr2[], int size) {
    for (int i = 0; i < size; i++) {
        if (arr2[i] == 0) {
            printf("Division by zero error at index %d\n", i);
            exit(1);
        }
        arr1[i] /= arr2[i];
    }
}

int main() {
    generateRandomArray(arr1, SIZE);
    generateRandomArray(arr2, SIZE);

    printf("Array 1:\n");
    printArray(arr1, SIZE);

    printf("Array 2:\n");
    printArray(arr2, SIZE);

    addArrays(arr1, arr2, SIZE);
    printf("Sum:\n");
    printArray(arr1, SIZE);

    subtractArrays(arr1, arr2, SIZE);
    printf("Difference:\n");
    printArray(arr1, SIZE);

    multiplyArrays(arr1, arr2, SIZE);
    printf("Product:\n");
    printArray(arr1, SIZE);

    divideArrays(arr1, arr2, SIZE);
    printf("Quotient:\n");
    printArray(arr1, SIZE);

    return 0;
}