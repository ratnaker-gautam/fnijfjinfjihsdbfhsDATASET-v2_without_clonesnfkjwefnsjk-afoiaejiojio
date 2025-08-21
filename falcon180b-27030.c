//Falcon-180B DATASET v1.0 Category: Recursive ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int arr[MAX_SIZE];
int size = 0;

void push(int value) {
    if (size == MAX_SIZE) {
        printf("Error: Stack overflow!\n");
        exit(1);
    }
    arr[size++] = value;
}

int pop() {
    if (size == 0) {
        printf("Error: Stack underflow!\n");
        exit(1);
    }
    return arr[--size];
}

void display() {
    for (int i = size - 1; i >= 0; i--) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        push(rand() % 10);
    }
    printf("Initial stack:\n");
    display();

    for (int i = 0; i < MAX_SIZE / 2; i++) {
        pop();
    }
    printf("After popping %d elements:\n", MAX_SIZE / 2);
    display();

    for (int i = 0; i < MAX_SIZE / 2; i++) {
        push(rand() % 10);
    }
    printf("After pushing %d elements:\n", MAX_SIZE / 2);
    display();

    return 0;
}