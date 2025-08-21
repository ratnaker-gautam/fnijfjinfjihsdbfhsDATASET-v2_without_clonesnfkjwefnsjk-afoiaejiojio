//Falcon-180B DATASET v1.0 Category: Educational ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char data[MAX_SIZE];
    int size;
} Stack;

Stack *create_stack() {
    Stack *stack = (Stack *)malloc(sizeof(Stack));
    stack->size = 0;
    return stack;
}

void push(Stack *stack, char data) {
    if (stack->size >= MAX_SIZE) {
        printf("Stack overflow\n");
        exit(1);
    }
    stack->data[stack->size++] = data;
}

char pop(Stack *stack) {
    if (stack->size == 0) {
        printf("Stack underflow\n");
        exit(1);
    }
    return stack->data[--stack->size];
}

void display(Stack *stack) {
    printf("Stack: ");
    for (int i = stack->size - 1; i >= 0; i--) {
        printf("%c", stack->data[i]);
    }
    printf("\n");
}

int main() {
    Stack *stack = create_stack();
    char choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        scanf("%c", &choice);
        switch (choice) {
            case '1':
                char data;
                printf("Enter the data to push:\n");
                scanf(" %c", &data);
                push(stack, data);
                break;
            case '2':
                data = pop(stack);
                printf("The popped data is: %c\n", data);
                break;
            case '3':
                display(stack);
                break;
            case '4':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= '4');
    return 0;
}