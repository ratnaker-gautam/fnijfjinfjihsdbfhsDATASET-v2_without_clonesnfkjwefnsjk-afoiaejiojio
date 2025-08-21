//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

struct data {
    int value;
    int index;
};

void swap(struct data* a, struct data* b) {
    struct data temp = *a;
    *a = *b;
    *b = temp;
}

int partition(struct data arr[], int low, int high) {
    struct data pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j].value < pivot.value) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(struct data arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0));

    struct data arr[SIZE];

    for (int i = 0; i < SIZE; i++) {
        arr[i].value = rand() % 100;
        arr[i].index = i;
    }

    quickSort(arr, 0, SIZE - 1);

    printf("Sorted array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i].value);
    }

    return 0;
}