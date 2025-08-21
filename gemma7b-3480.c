//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Heap {
    Node** nodes;
    int size;
    int capacity;
} Heap;

Heap* heap_create(int capacity) {
    Heap* heap = malloc(sizeof(Heap));
    heap->nodes = NULL;
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void heap_insert(Heap* heap, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (heap->nodes == NULL) {
        heap->nodes = newNode;
    } else {
        Node* lastNode = heap->nodes[heap->size - 1];
        lastNode->next = newNode;
    }

    heap->size++;

    // Bubble sort to maintain the heap property
    int i = heap->size - 1;
    while (i > 0) {
        int j = i - 1;
        if (newNode->data < heap->nodes[j]->data) {
            int temp = heap->nodes[j]->data;
            heap->nodes[j]->data = newNode->data;
            newNode->data = temp;
            i = j;
        } else {
            break;
        }
    }
}

void heap_print(Heap* heap) {
    for (int i = 0; i < heap->size; i++) {
        printf("%d ", heap->nodes[i]->data);
    }
    printf("\n");
}

int main() {
    Heap* heap = heap_create(10);
    heap_insert(heap, 5);
    heap_insert(heap, 3);
    heap_insert(heap, 8);
    heap_insert(heap, 2);
    heap_insert(heap, 4);
    heap_insert(heap, 9);

    heap_print(heap);

    return 0;
}