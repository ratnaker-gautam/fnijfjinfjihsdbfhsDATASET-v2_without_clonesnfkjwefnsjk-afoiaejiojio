//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEAP_SIZE 100
#define MAX_OBJECT_SIZE 100

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    int size;
    Node* heap[MAX_HEAP_SIZE];
} Heap;

void initHeap(Heap* h) {
    h->size = 0;
    for (int i = 0; i < MAX_HEAP_SIZE; i++) {
        h->heap[i] = NULL;
    }
}

void insert(Heap* h, int value) {
    Node* newNode = malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    if (h->size == MAX_HEAP_SIZE) {
        printf("Heap is full! :(\n");
        return;
    }
    h->heap[h->size++] = newNode;
    bubbleUp(h, h->size - 1);
}

void bubbleUp(Heap* h, int index) {
    Node* node = h->heap[index];
    int parentIndex = (index - 1) / 2;
    if (parentIndex >= 0 && node->value < h->heap[parentIndex]->value) {
        h->heap[index] = h->heap[parentIndex];
        h->heap[parentIndex] = node;
        bubbleUp(h, parentIndex);
    }
}

void printHeap(Heap* h) {
    for (int i = 0; i < h->size; i++) {
        Node* node = h->heap[i];
        printf("%d ", node->value);
    }
    printf("\n");
}

int main() {
    Heap* h = malloc(sizeof(Heap));
    initHeap(h);
    for (int i = 0; i < 10; i++) {
        insert(h, i * 2);
    }
    printHeap(h);
    return 0;
}