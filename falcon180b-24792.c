//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

typedef struct {
    int data;
    int index;
} element_t;

void swap(element_t* a, element_t* b) {
    element_t temp = *a;
    *a = *b;
    *b = temp;
}

int partition(element_t* array, int low, int high) {
    element_t pivot = array[high];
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

void quick_sort(element_t* array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);

        quick_sort(array, low, pi - 1);
        quick_sort(array, pi + 1, high);
    }
}

void shuffle(element_t* array, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        int j = rand() % size;
        swap(&array[i], &array[j]);
    }
}

void print_array(element_t* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i].data);
    }
    printf("\n");
}

int main() {
    element_t array[MAX_SIZE];

    for (int i = 0; i < MAX_SIZE; i++) {
        array[i].data = rand() % 10000;
        array[i].index = i;
    }

    shuffle(array, MAX_SIZE);

    quick_sort(array, 0, MAX_SIZE - 1);

    print_array(array, MAX_SIZE);

    return 0;
}