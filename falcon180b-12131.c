//Falcon-180B DATASET v1.0 Category: Memory management ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 1000 // size of heap

int heap[HEAP_SIZE]; // the heap
int top = -1; // index of top element in heap

void initialize() {
    top = -1;
    for (int i = 0; i < HEAP_SIZE; i++) {
        heap[i] = -1; // initialize all elements to -1 (indicates empty)
    }
}

void push(int value) {
    if (top >= HEAP_SIZE - 1) { // if heap is full
        printf("Heap is full. Cannot push %d.\n", value);
        return;
    }
    heap[++top] = value; // increment top and add value to heap
}

int pop() {
    if (top == -1) { // if heap is empty
        printf("Heap is empty. Cannot pop.\n");
        return -1;
    }
    return heap[top--]; // return top element and decrement top
}

void display() {
    if (top == -1) {
        printf("Heap is empty.\n");
        return;
    }
    printf("Heap: ");
    for (int i = top; i >= 0; i--) {
        printf("%d ", heap[i]);
    }
    printf("\n");
}

int main() {
    initialize();
    push(10);
    push(20);
    push(30);
    display(); // should print "Heap: 30 20 10"
    pop();
    pop();
    display(); // should print "Heap: 10"
    push(40);
    push(50); // this should print "Heap is full. Cannot push 50."
    return 0;
}