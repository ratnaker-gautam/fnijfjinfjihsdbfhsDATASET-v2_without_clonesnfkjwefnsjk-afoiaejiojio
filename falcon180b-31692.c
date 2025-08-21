//Falcon-180B DATASET v1.0 Category: Sorting ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int value;
    int index;
} mydata_t;

void swap(mydata_t* a, mydata_t* b) {
    mydata_t temp = *a;
    *a = *b;
    *b = temp;
}

int partition(mydata_t arr[], int low, int high) {
    int pivot = rand() % (high - low + 1) + low;
    swap(&arr[pivot], &arr[high]);
    return partition(arr, low, high - 1);
}

void quicksort(mydata_t arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

void printarray(mydata_t arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    mydata_t arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i].value = rand() % 100;
        arr[i].index = i;
    }

    printf("Before sorting:\n");
    printarray(arr, SIZE);

    quicksort(arr, 0, SIZE - 1);

    printf("After sorting:\n");
    printarray(arr, SIZE);

    return 0;
}