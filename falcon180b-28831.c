//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: complex
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

int arr[MAX_SIZE];
int top = -1;

void push(int value) {
    if (top == MAX_SIZE - 1) {
        printf("Stack overflow. Cannot push %d to the stack.\n", value);
        return;
    }
    top++;
    arr[top] = value;
    printf("Pushed %d to the stack.\n", value);
}

int pop() {
    if (top == -1) {
        printf("Stack underflow. Cannot pop from the stack.\n");
        return -1;
    }
    int value = arr[top];
    top--;
    printf("Popped %d from the stack.\n", value);
    return value;
}

int peek() {
    if (top == -1) {
        printf("Stack is empty. Cannot peek.\n");
        return -1;
    }
    int value = arr[top];
    printf("Peeked %d from the stack.\n", value);
    return value;
}

int isEmpty() {
    return top == -1;
}

int isFull() {
    return top == MAX_SIZE - 1;
}

int size() {
    return top + 1;
}

void printStack() {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack: ");
    for (int i = top; i >= 0; i--) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    push(10);
    push(20);
    push(30);
    push(40);
    printStack();
    printf("Peek: %d\n", peek());
    printf("Pop: %d\n", pop());
    printf("Pop: %d\n", pop());
    printStack();
    printf("Size: %d\n", size());
    printf("Is empty? %s\n", isEmpty()? "Yes" : "No");
    printf("Is full? %s\n", isFull()? "Yes" : "No");
    return 0;
}