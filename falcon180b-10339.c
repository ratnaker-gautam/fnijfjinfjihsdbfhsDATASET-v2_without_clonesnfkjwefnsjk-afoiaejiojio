//Falcon-180B DATASET v1.0 Category: Sorting ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    int index;
} element;

void swap(element *a, element *b) {
    element temp = *a;
    *a = *b;
    *b = temp;
}

int partition(element *array, int low, int high) {
    element pivot = array[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (array[j].data < pivot.data) {
            i++;
            swap(&array[i], &array[j]);
        }
    }
    swap(&array[i + 1], &array[high]);
    return i + 1;
}

void quick_sort(element *array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quick_sort(array, low, pi - 1);
        quick_sort(array, pi + 1, high);
    }
}

void print_array(element *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    element array[MAX_SIZE];
    int size = 0;

    while (size < MAX_SIZE) {
        int data = rand() % 1000;
        int index = -1;
        for (int i = 0; i < size; i++) {
            if (array[i].data == data) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            array[size].data = data;
            array[size].index = size;
            size++;
        }
    }

    printf("Before sorting:\n");
    print_array(array, size);

    quick_sort(array, 0, size - 1);

    printf("After sorting:\n");
    print_array(array, size);

    return 0;
}