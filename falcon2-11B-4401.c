//Falcon2-11B DATASET v1.0 Category: Data structures visualization ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
int isEmpty(int *arr, int size);
void push(int *arr, int size, int value);
int pop(int *arr, int size);
int peek(int *arr, int size);
void printStack(int *arr, int size);

// Function to check if the stack is empty
int isEmpty(int *arr, int size) {
    return (size == 0);
}

// Function to push a value onto the stack
void push(int *arr, int size, int value) {
    if (size == 0) {
        arr[size] = value;
    } else {
        for (int i = size - 1; i >= 0; i--) {
            arr[i + 1] = arr[i];
        }
        arr[0] = value;
    }
}

// Function to pop a value from the stack
int pop(int *arr, int size) {
    if (isEmpty(arr, size)) {
        return -1; // Stack is empty
    } else {
        int value = arr[size - 1];
        for (int i = size - 1; i >= 0; i--) {
            arr[i + 1] = arr[i];
        }
        return value;
    }
}

// Function to peek at the top value of the stack
int peek(int *arr, int size) {
    if (isEmpty(arr, size)) {
        return -1; // Stack is empty
    } else {
        return arr[size - 1];
    }
}

// Function to print the entire stack
void printStack(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[10]; // Create an array to store the stack
    int size = sizeof(arr) / sizeof(arr[0]); // Calculate the size of the array

    // Initialize the stack as empty
    push(arr, size, 0);
    printf("Stack is empty\n");
    printStack(arr, size);

    push(arr, size, 1);
    push(arr, size, 2);
    push(arr, size, 3);
    push(arr, size, 4);
    push(arr, size, 5);
    push(arr, size, 6);
    push(arr, size, 7);
    push(arr, size, 8);
    push(arr, size, 9);
    push(arr, size, 10);

    printf("Stack after pushing values:\n");
    printStack(arr, size);

    printf("Popped value: %d\n", pop(arr, size));
    printf("Peeked value: %d\n", peek(arr, size));

    printf("Stack after popping a value:\n");
    printStack(arr, size);

    printf("Stack is empty: %s\n", isEmpty(arr, size)? "Yes" : "No");

    return 0;
}//Falcon2-11B DATASET v1.0 Category: Data structures visualization ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
int isEmpty(int *arr, int size);
void push(int *arr, int size, int value);
int pop(int *arr, int size);
int peek(int *arr, int size);
void printStack(int *arr, int size);

// Function to check if the stack is empty
int isEmpty(int *arr, int size) {
    return (size == 0);
}

// Function to push a value onto the stack
void push(int *arr, int size, int value) {
    if (size == 0) {
        arr[size] = value;
    } else {
        for (int i = size - 1; i >= 0; i--) {
            arr[i + 1] = arr[i];
        }
        arr[0] = value;
    }
}

// Function to pop a value from the stack
int pop(int *arr, int size) {
    if (isEmpty(arr, size)) {
        return -1; // Stack is empty
    } else {
        int value = arr[size - 1];
        for (int i = size - 1; i >= 0; i--) {
            arr[i + 1] = arr[i];
        }
        return value;
    }
}

// Function to peek at the top value of the stack
int peek(int *arr, int size) {
    if (isEmpty(arr, size)) {
        return -1; // Stack is empty
    } else {
        return arr[size - 1];
    }
}

// Function to print the entire stack
void printStack(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[10]; // Create an array to store the stack
    int size = sizeof(arr) / sizeof(arr[0]); // Calculate the size of the array

    // Initialize the stack as empty
    push(arr, size, 0);
    printf("Stack is empty\n");
    printStack(arr, size);

    push(arr, size, 1);
    push(arr, size, 2);
    push(arr, size, 3);
    push(arr, size, 4);
    push(arr, size, 5);
    push(arr, size, 6);
    push(arr, size, 7);
    push(arr, size, 8);
    push(arr, size, 9);
    push(arr, size, 10);

    printf("Stack after pushing values:\n");
    printStack(arr, size);

    printf("Popped value: %d\n", pop(arr, size));
    printf("Peeked value: %d\n", peek(arr, size));

    printf("Stack after popping a value:\n");
    printStack(arr, size);

    printf("Stack is empty: %s\n", isEmpty(arr, size)? "Yes" : "No");

    return 0;
}