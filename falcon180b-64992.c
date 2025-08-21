//Falcon-180B DATASET v1.0 Category: Memory management ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 1000

int heap[HEAP_SIZE];
int top = -1;

void init() {
    top = -1;
}

int is_empty() {
    return top == -1;
}

int is_full() {
    return top == HEAP_SIZE - 1;
}

void push(int value) {
    if (is_full()) {
        printf("Heap is full\n");
        return;
    }
    heap[++top] = value;
}

int pop() {
    if (is_empty()) {
        printf("Heap is empty\n");
        return -1;
    }
    int value = heap[top--];
    heap[top + 1] = 0;
    return value;
}

int peek() {
    if (is_empty()) {
        printf("Heap is empty\n");
        return -1;
    }
    return heap[top];
}

void print_heap() {
    printf("Heap:\n");
    for (int i = 0; i <= top; i++) {
        printf("%d ", heap[i]);
    }
    printf("\n");
}

int main() {
    init();
    push(5);
    push(10);
    push(15);
    print_heap();
    printf("Popped: %d\n", pop());
    printf("Popped: %d\n", pop());
    printf("Peek: %d\n", peek());
    print_heap();
    return 0;
}