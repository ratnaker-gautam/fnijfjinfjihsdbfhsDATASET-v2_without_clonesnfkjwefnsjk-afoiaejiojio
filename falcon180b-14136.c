//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 1000 // size of the heap

int heap[HEAP_SIZE]; // the heap
int top = -1; // top of the heap

// function to initialize the heap
void init() {
    top = -1;
    for (int i = 0; i < HEAP_SIZE; i++)
        heap[i] = 0;
}

// function to push an integer onto the heap
void push(int x) {
    if (top == HEAP_SIZE - 1)
        printf("Heap is full\n");
    else {
        top++;
        heap[top] = x;
    }
}

// function to pop an integer from the heap
int pop() {
    if (top == -1)
        printf("Heap is empty\n");
    else {
        int x = heap[top];
        top--;
        return x;
    }
}

// function to display the current state of the heap
void display() {
    if (top == -1)
        printf("Heap is empty\n");
    else {
        printf("Current state of the heap:\n");
        for (int i = top; i >= 0; i--)
            printf("%d ", heap[i]);
        printf("\n");
    }
}

int main() {
    init(); // initialize the heap

    push(10); // push 10 onto the heap
    push(20); // push 20 onto the heap
    push(30); // push 30 onto the heap

    display(); // display the current state of the heap

    int x = pop(); // pop an integer from the heap
    printf("Popped element is: %d\n", x);

    display(); // display the current state of the heap

    return 0;
}