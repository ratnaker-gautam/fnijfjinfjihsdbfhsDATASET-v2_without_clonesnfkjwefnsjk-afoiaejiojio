//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10

void generateRandomArray(int arr[], int size);
void printArray(int arr[], int size);
void bitwiseOperations(int arr[], int size);

int main() {
    int arr[SIZE];
    generateRandomArray(arr, SIZE);
    printArray(arr, SIZE);
    bitwiseOperations(arr, SIZE);
    return 0;
}

void generateRandomArray(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int size) {
    printf("Original array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bitwiseOperations(int arr[], int size) {
    printf("Bitwise operations:\n");
    printf("Bitwise AND:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i] & (arr[i] - 1));
    }
    printf("\n");

    printf("Bitwise OR:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i] | (arr[i] - 1));
    }
    printf("\n");

    printf("Bitwise XOR:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i] ^ (arr[i] - 1));
    }
    printf("\n");

    printf("Bitwise NOT:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", ~arr[i]);
    }
    printf("\n");

    printf("Bitwise left shift:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i] << 1);
    }
    printf("\n");

    printf("Bitwise right shift:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i] >> 1);
    }
    printf("\n");
}