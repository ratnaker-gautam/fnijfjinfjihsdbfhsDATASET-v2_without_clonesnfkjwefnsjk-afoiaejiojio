//Falcon-180B DATASET v1.0 Category: Memory management ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 1000 // 1 KB heap

char heap[HEAP_SIZE]; // our heap
int top = -1; // initially empty heap

void init() {
    top = -1;
}

int is_empty() {
    return top == -1;
}

int is_full() {
    return top == HEAP_SIZE - 1;
}

void push(char c) {
    if (is_full()) {
        printf("Heap is full!\n");
        return;
    }

    heap[++top] = c;
}

char pop() {
    if (is_empty()) {
        printf("Heap is empty!\n");
        return '\0';
    }

    return heap[top--];
}

void print_heap() {
    if (is_empty()) {
        printf("Heap is empty.\n");
        return;
    }

    printf("Heap:\n");
    for (int i = top; i >= 0; i--) {
        printf("%c ", heap[i]);
    }
    printf("\n");
}

int main() {
    init();

    push('a');
    push('b');
    push('c');
    push('d');

    print_heap();

    char c = pop();
    printf("Popped %c\n", c);

    print_heap();

    push('e');
    push('f');

    print_heap();

    return 0;
}