//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 100

// Define a struct to represent the elements in the array
struct Element {
    int value;
    int weight;
};

// Define a function to generate random integers and weights
void generateArray(struct Element arr[ARRAY_SIZE]) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i].value = (int)((double)i / 10.0) % 10 + 1;
        arr[i].weight = (int)((double)i / 10.0) % 10;
    }
}

// Define a function to sort the array using the bubble sort algorithm
void bubbleSort(struct Element arr[ARRAY_SIZE]) {
    int i, j;
    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        for (j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (arr[j].weight > arr[j + 1].weight) {
                struct Element temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Define a function to print the sorted array
void printArray(struct Element arr[ARRAY_SIZE]) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d (%d) ", arr[i].value, arr[i].weight);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    struct Element arr[ARRAY_SIZE];
    generateArray(arr);
    bubbleSort(arr);
    printArray(arr);
    return 0;
}