//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    double price;
} Item;

typedef struct {
    int top;
    int size;
    Item items[MAX_SIZE];
} Stack;

void push(Stack* stack, Item item) {
    if (stack->top == stack->size) {
        printf("ERROR: Stack is full\n");
        return;
    }
    stack->items[++stack->top] = item;
}

Item pop(Stack* stack) {
    if (stack->top == -1) {
        printf("ERROR: Stack is empty\n");
        return (Item){0};
    }
    return stack->items[stack->top--];
}

int isEmpty(Stack* stack) {
    return stack->top == -1;
}

int isFull(Stack* stack) {
    return stack->top == stack->size - 1;
}

void printStack(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack:\n");
    for (int i = stack->top; i >= 0; i--) {
        printf("%s %d $%.2f\n", stack->items[i].name, stack->items[i].quantity, stack->items[i].price);
    }
}

int main() {
    Stack stack = {0};
    stack.size = 10;

    push(&stack, (Item){.name = "Apple",.quantity = 5,.price = 0.50});
    push(&stack, (Item){.name = "Banana",.quantity = 3,.price = 0.25});
    push(&stack, (Item){.name = "Cherry",.quantity = 7,.price = 0.75});

    printStack(&stack);

    Item poppedItem = pop(&stack);
    printf("Popped item: %s %d $%.2f\n", poppedItem.name, poppedItem.quantity, poppedItem.price);

    printStack(&stack);

    return 0;
}