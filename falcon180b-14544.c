//Falcon-180B DATASET v1.0 Category: Memory management ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEAP_SIZE 1000 // size of the heap

char heap[HEAP_SIZE]; // the heap
int top = -1; // index of the top element in the heap

// function to initialize the heap
void init() {
    top = -1;
    for (int i = 0; i < HEAP_SIZE; i++) {
        heap[i] = 0; // initialize all elements to 0
    }
}

// function to check if the heap is empty
int is_empty() {
    return (top == -1);
}

// function to check if the heap is full
int is_full() {
    return (top == HEAP_SIZE - 1);
}

// function to push an element onto the heap
void push(int value) {
    if (is_full()) {
        printf("Heap is full. Cannot push element.\n");
        return;
    }
    heap[++top] = value;
}

// function to pop an element from the heap
int pop() {
    if (is_empty()) {
        printf("Heap is empty. Cannot pop element.\n");
        return -1;
    }
    return heap[top--];
}

// main function
int main() {
    init(); // initialize the heap

    // push some elements onto the heap
    push(10);
    push(20);
    push(30);

    // print the top element
    printf("Top element: %d\n", heap[top]);

    // pop an element from the heap
    int popped_element = pop();
    printf("Popped element: %d\n", popped_element);

    // print the top element again
    printf("Top element after pop: %d\n", heap[top]);

    return 0;
}