//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

int stack[MAX_SIZE];
int top = -1;

void push(int value) {
    if (top == MAX_SIZE - 1) {
        printf("Stack Overflow\n");
        exit(1);
    }
    top++;
    stack[top] = value;
}

int pop() {
    if (top == -1) {
        printf("Stack Underflow\n");
        exit(1);
    }
    int value = stack[top];
    top--;
    return value;
}

int peek() {
    if (top == -1) {
        printf("Stack is empty\n");
        exit(1);
    }
    return stack[top];
}

int isEmpty() {
    return (top == -1);
}

int isFull() {
    return (top == MAX_SIZE - 1);
}

int main() {
    push(1);
    push(2);
    push(3);
    push(4);
    push(5);

    printf("Stack is full? %s\n", isFull()? "Yes" : "No");

    printf("Top element is %d\n", peek());

    pop();
    pop();

    printf("Stack is full? %s\n", isFull()? "Yes" : "No");

    return 0;
}