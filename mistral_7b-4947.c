//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUM_ELEMENTS 100000
#define MAX_STRING_LENGTH 50

typedef struct Element {
    int value;
    char name[MAX_STRING_LENGTH];
} Element;

Element elements[MAX_NUM_ELEMENTS];

void generate_elements() {
    int i;
    for (i = 0; i < MAX_NUM_ELEMENTS; ++i) {
        elements[i].value = rand() % 100;
        sprintf(elements[i].name, "Element_%d", i);
    }
}

int partition(int low, int high) {
    int pivot = elements[high].value;
    int i = low - 1;
    for (int j = low; j <= high - 1; ++j) {
        if (elements[j].value < pivot) {
            ++i;
            swap(&elements[i], &elements[j]);
        }
    }
    swap(&elements[i + 1], &elements[high]);
    return i + 1;
}

int quick_sort(int low, int high) {
    if (low < high) {
        int p = partition(low, high);
        quick_sort(low, p - 1);
        quick_sort(p + 1, high);
    }
}

void swap(Element* a, Element* b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    srand(time(NULL));

    generate_elements();

    clock_t start = clock();
    quick_sort(0, MAX_NUM_ELEMENTS - 1);
    clock_t end = clock();

    printf("Time elapsed: %f ms\n", (end - start) / (double) CLOCKS_PER_SEC * 1000);

    return 0;
}