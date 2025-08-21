//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    int index;
} Node;

Node arr[MAX_SIZE];
int top = -1;

void push(int data) {
    if (top >= MAX_SIZE - 1) {
        printf("Stack Overflow\n");
        return;
    }
    top++;
    arr[top].data = data;
    arr[top].index = top;
}

int pop() {
    if (top < 0) {
        printf("Stack Underflow\n");
        return -1;
    }
    int data = arr[top].data;
    top--;
    return data;
}

int peek() {
    if (top < 0) {
        printf("Stack is Empty\n");
        return -1;
    }
    int data = arr[top].data;
    return data;
}

void display() {
    if (top < 0) {
        printf("Stack is Empty\n");
        return;
    }
    printf("Stack Elements are:\n");
    for (int i = top; i >= 0; i--) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

int search(int key) {
    if (top < 0) {
        printf("Stack is Empty\n");
        return -1;
    }
    for (int i = top; i >= 0; i--) {
        if (arr[i].data == key) {
            return arr[i].index;
        }
    }
    printf("Element not found in the Stack\n");
    return -1;
}

int main() {
    push(10);
    push(20);
    push(30);
    push(40);
    push(50);

    display();

    int index = search(30);
    if (index!= -1) {
        printf("Element found at index %d\n", index);
    }

    index = search(60);
    if (index == -1) {
        printf("Element not found in the Stack\n");
    }

    pop();
    pop();
    display();

    return 0;
}