//Falcon-180B DATASET v1.0 Category: Recursive ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int arr[MAX];
int top = -1;

void push(int val) {
    if (top >= MAX - 1) {
        printf("Stack Overflow\n");
        return;
    }
    top++;
    arr[top] = val;
}

int pop() {
    if (top < 0) {
        printf("Stack Underflow\n");
        return -1;
    }
    int val = arr[top];
    top--;
    return val;
}

int peek() {
    if (top < 0) {
        printf("Stack is Empty\n");
        return -1;
    }
    return arr[top];
}

int is_empty() {
    return (top == -1);
}

int is_full() {
    return (top >= MAX - 1);
}

void display() {
    if (is_empty()) {
        printf("Stack is Empty\n");
        return;
    }
    printf("Elements in the Stack are:\n");
    for (int i = top; i >= 0; i--) {
        printf("%d\n", arr[i]);
    }
}

int main() {
    push(10);
    push(20);
    push(30);
    push(40);
    display();
    printf("Popped Element is: %d\n", pop());
    printf("Top Element is: %d\n", peek());
    display();
    return 0;
}