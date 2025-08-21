//Falcon-180B DATASET v1.0 Category: Memory management ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 1000

int heap[HEAP_SIZE];
int top = -1;

void push(int value) {
    if (top == HEAP_SIZE - 1) {
        printf("Heap is full!\n");
        return;
    }
    heap[++top] = value;
}

int pop() {
    if (top == -1) {
        printf("Heap is empty!\n");
        return 0;
    }
    int value = heap[top--];
    return value;
}

void printHeap() {
    if (top == -1) {
        printf("Heap is empty!\n");
        return;
    }
    printf("Heap: ");
    for (int i = 0; i <= top; i++) {
        printf("%d ", heap[i]);
    }
    printf("\n");
}

void main() {
    int choice;
    do {
        printf("\n1. Push\n2. Pop\n3. Print Heap\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter the value to push: ");
                int value;
                scanf("%d", &value);
                push(value);
                break;
            case 2:
                int poppedValue = pop();
                if (poppedValue!= 0) {
                    printf("Popped value: %d\n", poppedValue);
                }
                break;
            case 3:
                printHeap();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 4);
}