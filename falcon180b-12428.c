//Falcon-180B DATASET v1.0 Category: Recursive ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

int arr[MAX_SIZE];
int top = -1;

void push(int val) {
    if (top >= MAX_SIZE - 1) {
        printf("Stack overflow! Cannot push element.\n");
        exit(1);
    }
    top++;
    arr[top] = val;
}

int pop() {
    if (top < 0) {
        printf("Stack underflow! Cannot pop element.\n");
        exit(1);
    }
    int val = arr[top];
    top--;
    return val;
}

int peek() {
    if (top < 0) {
        printf("Stack is empty.\n");
        exit(1);
    }
    return arr[top];
}

int isEmpty() {
    return top == -1;
}

int main() {
    push(5);
    push(10);
    push(15);
    printf("Peek: %d\n", peek());
    printf("Pop: %d\n", pop());
    printf("Peek: %d\n", peek());
    printf("Pop: %d\n", pop());
    printf("Peek: %d\n", peek());
    printf("Pop: %d\n", pop());
    printf("Is empty? %s\n", isEmpty()? "Yes" : "No");
    return 0;
}