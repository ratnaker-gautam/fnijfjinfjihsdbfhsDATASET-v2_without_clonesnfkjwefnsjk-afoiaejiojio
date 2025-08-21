//Falcon-180B DATASET v1.0 Category: Sorting ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
    int index;
} Pair;

void swap(Pair* a, Pair* b) {
    Pair temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Pair* arr, int low, int high) {
    int pivot = arr[(int) rand() % MAX_SIZE].value;
    swap(&arr[pivot], &arr[high]);
    return partitionHelper(arr, low, high);
}

int partitionHelper(Pair* arr, int low, int high) {
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (arr[j].value <= arr[high].value) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(Pair* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(Pair* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("(%d, %d)\n", arr[i].value, arr[i].index);
    }
}

int main() {
    srand(time(NULL));
    Pair arr[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].value = rand() % 100;
        arr[i].index = i;
    }
    quickSort(arr, 0, MAX_SIZE - 1);
    printArray(arr, MAX_SIZE);
    return 0;
}