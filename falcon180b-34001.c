//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_VALUE 1000000

typedef struct {
    int value;
    int index;
} element_t;

void swap(element_t* a, element_t* b) {
    element_t temp = *a;
    *a = *b;
    *b = temp;
}

int partition(element_t* arr, int low, int high) {
    int pivot = arr[high].value;
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j].value < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quick_sort(element_t* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));

    element_t arr[MAX_SIZE];

    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].value = rand() % MAX_VALUE;
        arr[i].index = i;
    }

    quick_sort(arr, 0, MAX_SIZE - 1);

    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i].value);
    }

    return 0;
}