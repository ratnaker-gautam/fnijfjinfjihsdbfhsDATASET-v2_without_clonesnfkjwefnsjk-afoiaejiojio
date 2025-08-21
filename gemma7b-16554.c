//Gemma-7B DATASET v1.0 Category: Data structures visualization ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Heap {
    struct Node** arr;
    int size;
    int capacity;
};

void insert(struct Heap* heap, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;

    if (heap->size == heap->capacity) {
        printf("Heap Overflow\n");
        return;
    }

    heap->arr[heap->size++] = newNode;
    bubbleSort(heap);
}

void bubbleSort(struct Heap* heap) {
    for (int i = 0; i < heap->size - 1; i++) {
        for (int j = i + 1; j < heap->size; j++) {
            if (heap->arr[i]->data > heap->arr[j]->data) {
                struct Node* temp = heap->arr[i];
                heap->arr[i] = heap->arr[j];
                heap->arr[j] = temp;
            }
        }
    }
}

int main() {
    struct Heap* heap = (struct Heap*)malloc(sizeof(struct Heap));
    heap->arr = NULL;
    heap->size = 0;
    heap->capacity = 10;

    insert(heap, 5);
    insert(heap, 3);
    insert(heap, 8);
    insert(heap, 2);
    insert(heap, 4);
    insert(heap, 9);

    for (int i = 0; i < heap->size; i++) {
        printf("%d ", heap->arr[i]->data);
    }

    printf("\n");

    return 0;
}