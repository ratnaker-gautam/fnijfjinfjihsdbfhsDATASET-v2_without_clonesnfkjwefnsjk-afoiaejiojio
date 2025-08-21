//Falcon-180B DATASET v1.0 Category: Memory management ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 1000000

typedef struct node {
    int data;
    struct node* next;
} Node;

Node* freeList = (void*)0;
char heap[HEAP_SIZE];

void* myMalloc(int size) {
    if (freeList == NULL) {
        freeList = (Node*)heap;
        freeList->data = HEAP_SIZE;
        freeList->next = (void*)0;
    }
    Node* current = freeList;
    while (current->data < size) {
        current = current->next;
    }
    if (current->data == size) {
        current->data = 0;
        return (void*)(++current);
    } else if (current->next == NULL) {
        current->data = 0;
        current->next = (Node*)((char*)current + size + sizeof(Node));
        return (void*)(++current);
    }
    return NULL;
}

void myFree(void* ptr) {
    if (ptr == NULL) {
        return;
    }
    Node* node = (Node*)ptr;
    --node;
    node->data = HEAP_SIZE;
    node->next = freeList;
    freeList = node;
}

int main() {
    int* p = (int*)myMalloc(sizeof(int));
    *p = 42;
    printf("%d\n", *p);
    myFree(p);
    return 0;
}