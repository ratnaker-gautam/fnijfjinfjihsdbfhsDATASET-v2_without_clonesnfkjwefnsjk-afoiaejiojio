//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_VALUE 1000

typedef struct {
    int value;
    int index;
} element;

void swap(element* a, element* b) {
    element temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(element* heap, int n, int i) {
    int largest = i;
    int l = 2*i + 1;
    int r = 2*i + 2;

    if (l < n && heap[l].value > heap[largest].value)
        largest = l;

    if (r < n && heap[r].value > heap[largest].value)
        largest = r;

    if (largest!= i) {
        swap(&heap[i], &heap[largest]);
        heapify(heap, n, largest);
    }
}

void build_heap(element* heap, int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(heap, n, i);
}

void heapsort(element* heap, int n) {
    int i = n - 1;
    while (i > 0) {
        swap(&heap[0], &heap[i]);
        heapify(heap, i, 0);
        i--;
    }
}

int main() {
    int n = 10;
    element heap[MAX_SIZE];

    srand(time(NULL));

    for (int i = 0; i < n; i++) {
        heap[i].value = rand() % MAX_VALUE;
        heap[i].index = i;
    }

    build_heap(heap, n);
    heapsort(heap, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", heap[i].value);

    return 0;
}