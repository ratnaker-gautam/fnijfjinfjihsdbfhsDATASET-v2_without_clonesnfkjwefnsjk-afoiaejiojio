//Falcon-180B DATASET v1.0 Category: Recursive ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int arr[MAX_SIZE];
int top = -1;

void push(int val) {
    if (top == MAX_SIZE - 1) {
        printf("Stack Overflow\n");
        return;
    }
    top++;
    arr[top] = val;
}

int pop() {
    if (top == -1) {
        printf("Stack Underflow\n");
        return -1;
    }
    int val = arr[top];
    top--;
    return val;
}

void display() {
    if (top == -1) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack elements are:\n");
    for (int i = top; i >= 0; i--) {
        printf("%d\n", arr[i]);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int val = rand() % 100;
        push(val);
    }
    display();
    for (int i = 0; i < 5; i++) {
        pop();
    }
    display();
    return 0;
}