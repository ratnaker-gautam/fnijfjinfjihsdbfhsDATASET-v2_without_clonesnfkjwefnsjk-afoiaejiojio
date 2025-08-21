//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

typedef struct {
    int size;
    int data[MAX_SIZE];
} IntArray;

IntArray createArray(int size) {
    IntArray arr;
    arr.size = size;
    for (int i = 0; i < size; i++) {
        arr.data[i] = rand() % 100;
    }
    return arr;
}

void printArray(IntArray arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

int calculateSum(IntArray arr) {
    int sum = 0;
    for (int i = 0; i < arr.size; i++) {
        sum += arr.data[i];
    }
    return sum;
}

int calculateAverage(IntArray arr) {
    int sum = calculateSum(arr);
    return sum / arr.size;
}

int calculateMin(IntArray arr) {
    int min = arr.data[0];
    for (int i = 1; i < arr.size; i++) {
        if (arr.data[i] < min) {
            min = arr.data[i];
        }
    }
    return min;
}

int calculateMax(IntArray arr) {
    int max = arr.data[0];
    for (int i = 1; i < arr.size; i++) {
        if (arr.data[i] > max) {
            max = arr.data[i];
        }
    }
    return max;
}

void main() {
    IntArray arr = createArray(10);
    printArray(arr);
    int sum = calculateSum(arr);
    printf("Sum: %d\n", sum);
    int avg = calculateAverage(arr);
    printf("Average: %d\n", avg);
    int min = calculateMin(arr);
    printf("Minimum: %d\n", min);
    int max = calculateMax(arr);
    printf("Maximum: %d\n", max);
}